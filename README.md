# ICDE: Integrated Course Design Environment

Onderwijs ontwerpen gebeurt nu in losse Word- en Excel-bestanden, die uit de pas lopen.
ICDE bewaart leeruitkomsten, rubrics, toetsen en lessen als data, controleert ze op consistentie
en genereert er documenten uit.

Dit is de casus van ons team voor de HAN-module OOSE Deeltijd 2026/2027.

## Architectuur

ICDE bestaat uit vier containers, die op één server in twee omgevingen draaien.

![De containers van ICDE en de server eromheen](docs/design/diagrams/deploymentdiagram.svg)

| Onderdeel                 | Map               | Techniek                   |
| ------------------------- | ----------------- | -------------------------- |
| Webserver met de frontend | `web/`            | Caddy, React, TypeScript   |
| Applicatieserver          | `api/`            | C++, Drogon                |
| Documentserver            | `documentserver/` | C++, Drogon, Pandoc, Typst |
| Database                  | `db/`             | PostgreSQL                 |

De applicatieserver bestaat uit lagen.
[docs/layers.md](docs/layers.md) legt uit welke laag welke laag mag gebruiken, en hoe de build
dat controleert.

## Hosting

ICDE draait op <https://icde.nl>.
Een merge naar een van deze branches komt vanzelf op de server.

| Omgeving           | Adres                                        | Branch    |
| ------------------ | -------------------------------------------- | --------- |
| Productie (prd)    | <https://icde.nl>, ook <https://prd.icde.nl> | `main`    |
| Ontwikkeling (dev) | <https://dev.icde.nl>                        | `develop` |

Naast ICDE zelf gebruikt de hosting deze programma's:

| Programma      | Functie                                                                      |
| -------------- | ---------------------------------------------------------------------------- |
| Caddy          | Proxy: regelt HTTPS en stuurt elke naam naar de juiste container             |
| GitHub Actions | Bouwt de images, draait de unittests en controleert lint en opmaak           |
| doco-cd        | Rolt een nieuwe versie uit na een merge                                      |
| Beszel         | Monitoring van de server en de containers, op <https://monitor.icde.nl>      |
| Pocket ID      | Accounts en inloggen met een passkey, op <https://auth.icde.nl>              |
| OAuth2 Proxy   | Laat alleen ingelogde gebruikers op ICDE, zie [docs/login.md](docs/login.md) |
| Dependabot     | Opent elke week een pull request met nieuwe versies                          |

## Start development

Bouw en test de C++-programma's native, op je eigen systeem.
Na een wijziging duurt een native build enkele seconden.
`docker compose up --build` duurt minuten, want Docker bouwt de bibliotheken vaak opnieuw.

### Eenmalig installeren

Op macOS:

```sh
xcode-select --install
brew install cmake ninja
```

Op Linux: Clang, CMake, Ninja, en de bouwtools die [api/Dockerfile](api/Dockerfile) installeert.
Op Windows: werk in WSL, en volg de stappen voor Linux.

Installeer daarna [vcpkg](https://vcpkg.io), dat de bibliotheken zoals Drogon bouwt:

```sh
git clone https://github.com/microsoft/vcpkg ~/vcpkg
~/vcpkg/bootstrap-vcpkg.sh -disableMetrics
```

Zet deze regel in je shellprofiel, zoals `~/.zshrc`, en open een nieuwe terminal:

```sh
export VCPKG_ROOT="$HOME/vcpkg"
```

### Bouwen en testen

Draai in `api/` of `documentserver/`:

```sh
cmake --preset release -DCMAKE_CXX_CLANG_TIDY=
cmake --build --preset release
ctest --preset release
```

De eerste keer bouwt vcpkg alle bibliotheken, en dat duurt lang.
Daarna haalt vcpkg ze uit zijn cache in `~/.cache/vcpkg`.
Na een wijziging is alleen `cmake --build` en `ctest` nodig.
`-DCMAKE_CXX_CLANG_TIDY=` zet clang-tidy uit, want dat maakt de build ongeveer 10 keer trager.
CI draait clang-tidy op elke pull request, zie [Lint en opmaak](#lint-en-opmaak).

### Alles samen draaien

Wil je de hele applicatie in de browser proberen?
Installeer Docker Desktop, draai dit commando en open <http://localhost:8080>:

```sh
docker compose up -d --build
```

Voor alleen de frontend is `npm run dev` in `web/` sneller, zie
[API-contract en Swagger UI](#api-contract-en-swagger-ui).

## API-contract en Swagger UI

Het contract van de REST API staat in [api/openapi.yaml](api/openapi.yaml).
Swagger UI toont het contract, en kan met "Try it out" de API aanroepen.

| Waar                                | Adres                            |
| ----------------------------------- | -------------------------------- |
| Productie                           | <https://icde.nl/swagger/>       |
| Ontwikkeling                        | <https://dev.icde.nl/swagger/>   |
| Lokaal, met `docker compose up`     | <http://localhost:8080/swagger/> |
| Lokaal, met `npm run dev` in `web/` | <http://localhost:5173/swagger/> |

`npm run dev` stuurt de aanroepen naar `/api` door naar poort 8080.
Daar moet de API dus draaien.
Een laptop heeft geen login: `npm run dev` stuurt een vaste ontwikkelaar mee.
Met `docker compose up` gebeurt dat niet: `/api/gebruiker` geeft dan `401`, en de pagina meldt
dat je niet bent ingelogd.
In Swagger UI is de knop Authorize niet nodig, want de browser stuurt de login zelf mee.
[docs/login.md](docs/login.md) legt de login uit.

De frontend maakt van het contract zijn TypeScript-client.
`npm run generate` in `web/` maakt de types van die client.
`npm run dev`, `lint`, `build` en `format` doen dat vanzelf bij de start.
Start `npm run dev` opnieuw na een wijziging in het contract.

## Lint en opmaak

Elke pull request draait de workflow CI.
Die controleert eerst de opmaak van C++ met clang-format, en de Compose-bestanden.
Daarna bouwt die de images.
Elke Dockerfile draait de unittests van zijn programma.
De frontend draait ook ESLint en Prettier voor TypeScript, en Redocly en Prettier voor het
API-contract.
De job lint draait clang-tidy op de C++-bestanden die de pull request wijzigt.
Een wijziging aan een header of `.clang-tidy` controleert alle bestanden.
Een melding laat de build falen.
VS Code met de aanbevolen extensies formatteert een bestand bij het opslaan.

Controleer de frontend zelf, of herstel de opmaak met `npm run format`:

```sh
cd web && npm run lint
```

Herstel de opmaak van een C++-bestand met dezelfde clang-format als CI,
via [uv](https://docs.astral.sh/uv/):

```sh
uvx clang-format@21.1.2 -i api/src/main.cpp
```

De preset `release` draait clang-tidy op elk bestand, in `api/` of `documentserver/`.
Lokaal heb je daarvoor clang-tidy nodig.
Op macOS installeer je die met `brew install llvm`.
Homebrew zet clang-tidy niet in je `PATH`, dus voeg `$(brew --prefix llvm)/bin` daaraan toe.

```sh
cmake --preset release && cmake --build --preset release
```

Een andere versie van clang-tidy dan in CI kan andere meldingen geven.
CI beslist.

## Documentatie

| Document                               | Inhoud                                      |
| -------------------------------------- | ------------------------------------------- |
| [Ontwerpdocument](docs/design/)        | Requirements en ontwerp, ook als [PDF][pdf] |
| [Techstack](docs/techstack.md)         | De gekozen tools, met de reden              |
| [Deployment](docs/deployment.md)       | Hoe een wijziging op de server komt         |
| [Werkafspraken](docs/werkafspraken.md) | Commits, branches, issues en pull requests  |
| [Server](docs/server.md)               | De server en wat erop is ingesteld          |

[pdf]: https://github.com/HAN-Craftsmanship-KL-JJG/casus/releases/tag/preview
