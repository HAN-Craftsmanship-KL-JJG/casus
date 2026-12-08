# Architectuur

Met de requirements uit de vorige hoofdstukken begint het ontwerp.
Dit hoofdstuk beschrijft de modulestructuur van ICDE in twee niveaus.
Niveau 1 verdeelt ICDE in programma's, elk op een eigen server.
Niveau 2 verdeelt de applicatieserver in lagen.
Het hoofdstuk [Klassendiagram](07-klassendiagram.md#klassendiagram) werkt de lagen applicatie en
domein uit als niveau 3.
De keuzes A1 tot en met A5 in het hoofdstuk [Ontwerpkeuzes](09-ontwerpkeuzes.md#ontwerpkeuzes)
onderbouwen de structuur.

## Niveau 1: programma's

Het component diagram toont de programma's en de interfaces ertussen.

![Component diagram van ICDE](diagrams/componentdiagram.svg)

Motivatie: ICDE is verdeeld naar taak.
Elk programma heeft één taak uit de tabel, en praat met de andere alleen via de getekende
interfaces.
Twee grenzen zijn een keuze: de regels op een eigen applicatieserver (A1), en het maken van
bestanden op een eigen documentserver (A2).
Die keuzes geven de alternatieven.

| Programma | Taak | Interface die het aanbiedt |
| --- | --- | --- |
| Gebruikersinterface | Toont de schermen en stuurt de systeemoperaties | Geen |
| Applicatieserver | Voert de use cases en de bedrijfsregels uit | REST API, met JSON |
| Documentserver | Maakt van inhoud en opmaak een PDF- of Word-bestand | Omzetten: `POST /convert/{format}` |
| Database | Bewaart de gegevens | SQL |

Een webserver met Caddy levert de gebruikersinterface aan de browser.
Hij stuurt elk verzoek naar `/api` door naar de applicatieserver, en voegt zelf geen logica toe.

Communicatieregels:

- De gebruikersinterface praat alleen met de REST API.
  Zo staat elke regel op de applicatieserver, voor alle gebruikers (A1).
- Alleen de applicatieserver praat met de database en de documentserver.
- De documentserver bewaart niets en roept niemand aan.
  Een fout in een sjabloon raakt dus geen gegevens (A2).
- Elke aanroep gaat van links naar rechts in het diagram.
  Geen programma roept een programma links van zich aan.

## Niveau 2: lagen van de applicatieserver

Het package diagram toont de lagen van de applicatieserver.
Een laag is een map in `api/src/` en een library in de build.

![Package diagram van de applicatieserver](diagrams/pakketdiagram.svg)

| Laag | Taak | Mag gebruiken |
| --- | --- | --- |
| `rest` | Zet HTTP en JSON om in een aanroep van een handler | `applicatie`, `domein`, Drogon, JsonCpp |
| `applicatie` | Een handler per use case, met de systeemoperaties | `domein` |
| `domein` | Domeinklassen, regels, interfaces van repositories en Documentomzetter | Niets |
| `datalaag` | Implementeert de interfaces met PostgreSQL en de documentserver | `domein`, Drogon |
| `main` | Maakt de objecten en verbindt ze bij de start | Alle lagen |

### Communicatieregels

- Een laag gebruikt alleen de lagen in de tabel.
  Er is geen cyclus tussen de lagen.
- Het domein kent geen andere laag en geen library.
  Het is dus zonder database en zonder netwerk te testen.
- Het domein bevat de interfaces van de repositories en van Documentomzetter.
  De datalaag implementeert ze (Dependency Inversion Principle).
  Daarom wijst de pijl van de datalaag naar het domein, en niet andersom.
- Een endpoint in `rest` roept een handler aan, nooit een repository.
  Het leest de domeinobjecten die de handler teruggeeft, en zet ze om in JSON (A5).
- Alleen de datalaag stuurt SQL naar de database en roept de documentserver aan.
- Alleen `main` kent zowel `rest` als `datalaag`.
  Het maakt de repositories en geeft ze aan de handlers (Dependency Injection).

### Wat over een grens gaat

| Grens | Vorm |
| --- | --- |
| Gebruikersinterface en `rest` | JSON over HTTP |
| `rest` en `applicatie` | Strings, getallen en lijsten als parameters, domeinobjecten als resultaat |
| `applicatie` en `domein` | Domeinobjecten |
| `datalaag` en database | SQL met parameters, rijen terug |
| `datalaag` en documentserver | Inhoud en opmaak over HTTP, het bestand terug |

JSON komt alleen in `rest` voor.
Een ander dataformaat wijzigt dus alleen `rest`.
SQL komt alleen in de datalaag voor.
Een andere database wijzigt dus alleen de datalaag.

### Fouten

Elke laag geeft fouten op haar eigen niveau.
Een fout uit een lagere laag lekt niet door naar boven.

- Het domein gooit een OngeldigeInvoerException als invoer een validatieregel overtreedt.
- De datalaag zet een fout van Drogon om in een `std::runtime_error`.
  Zo komt geen Drogon-type boven de datalaag.
- `rest` zet de fouten om in een HTTP-statuscode:

| Fout | Statuscode |
| --- | --- |
| Het JSON-bericht is ongeldig | 400 |
| De OWE of het onderdeel bestaat niet | 404 |
| OWERepository.wijzigVeld geeft false terug (K8) | 409 |
| Een OngeldigeInvoerException, met de melding in het antwoord | 422 |
| Elke andere fout | 500 |

### Hoe de build de regels controleert

Elke laag is een eigen CMake-library.
Een library ziet alleen de headers van de lagen die ze mag gebruiken.
Een verboden include stopt de build dus, zoals deze include in de applicatielaag:

```text
src/applicatie/OpvragenDekkingHandler.cpp:2:10: fatal error: 'PostgresOpleidingRepository.hpp' file not found
```

De build stopt ook als het domein of de applicatielaag een library linkt.
Twee regels kan de build niet controleren, omdat `rest` de headers van het domein ziet:
een endpoint roept geen repository aan, en stuurt geen SQL.
Een review controleert die twee.

## Patterns per laag

De lagen volgen het Layers pattern met de drie lagen van Fowler.
`rest` is de presentatielaag van de server, `applicatie` en `domein` vormen de domeinlaag, en
`datalaag` is de data source layer.
Per laag gebruikt ICDE deze patterns uit Patterns of Enterprise Application Architecture (PoEAA):

| Laag | Pattern | Waar | Waarom |
| --- | --- | --- | --- |
| `rest` | Remote Facade | Een endpoint per systeemoperatie | Eén netwerkaanroep per stap van de gebruiker, niet één per domeinobject |
| `rest` | Data Transfer Object | Het JSON-bericht van een endpoint | De gebruikersinterface krijgt alleen de gegevens, niet de domeinobjecten |
| `applicatie` | Service Layer | De handlers | Eén ingang per use case, die de domeinobjecten en repositories aanstuurt |
| `domein` | Domain Model | De domeinklassen | Regels zoals BR5 en hergebruik (K6) vragen om objecten met gedrag en polymorfie |
| `domein` | Separated Interface | De interfaces van de repositories en Documentomzetter | Het domein kent de implementatie niet |
| `datalaag` | Repository | De Postgres-repositories | Het domein vraagt objecten op zonder SQL te kennen (K2) |
| `datalaag` | Data Mapper | De Postgres-repositories | Ze zetten rijen om in domeinobjecten, en die blijven vrij van SQL |
| `datalaag` | Gateway | HttpDocumentomzetter | Eén klasse kent het HTTP-verzoek aan de documentserver |
| `datalaag` | Optimistic Offline Lock | OWERepository.wijzigVeld | Twee gebruikers kunnen tegelijk werken zonder vergrendeling (K8) |

Een handler hoort volgens Larman ook bij het GRASP-pattern Controller (K1).

Niet gebruikt:

- Transaction Script en Active Record.
  Beide zetten de regels of de SQL bij elkaar, en dan is het domein niet zonder database te
  testen (A1).
- Identity Map, Unit of Work en Lazy Load.
  Een verzoek laadt één OWE, wijzigt die en bewaart haar.
  Bij het aantal gebruikers van ICDE is een cache of uitgesteld laden niet nodig.
- De web presentation patterns, zoals Page Controller en Template View.
  Die maken HTML op de server, en ICDE maakt de schermen in de browser met React.

## Gebruikersinterface en documentserver

De gebruikersinterface en de documentserver hebben geen lagen.
De gebruikersinterface toont gegevens en heeft geen eigen regels.
De documentserver is één endpoint dat Pandoc of Typst start.
Een indeling in lagen voegt bij deze twee programma's alleen bestanden toe.
