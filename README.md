# ICDE: Integrated Course Design Environment

People now design education in separate Word and Excel files, which get out of step.
ICDE stores learning outcomes, rubrics, assessments and lessons as data, checks them for
consistency and generates documents from them.

This is the case of our team for the HAN module OOSE Deeltijd 2026/2027.

## Architecture

ICDE consists of four containers, which run in two environments on one server.

![The containers of ICDE and the server around them](docs/design/diagrams/deployment-diagram.svg)

| Part                         | Folder            | Technology                 |
| ---------------------------- | ----------------- | -------------------------- |
| Web server with the frontend | `web/`            | Caddy, React, TypeScript   |
| Application server           | `api/`            | C++, Drogon                |
| Document server              | `documentserver/` | C++, Drogon, Pandoc, Typst |
| Database                     | `db/`             | PostgreSQL                 |

The application server consists of layers.
[docs/layers.md](docs/layers.md) explains which layer may use which layer, and how the build checks
that.

## Hosting

ICDE runs at <https://icde.nl>.
A merge to one of these branches reaches the server automatically.

| Environment       | Address                                       | Branch    |
| ----------------- | --------------------------------------------- | --------- |
| Production (prd)  | <https://icde.nl>, also <https://prd.icde.nl> | `main`    |
| Development (dev) | <https://dev.icde.nl>                         | `develop` |

Besides ICDE itself, the hosting uses these programs:

| Program        | Function                                                                  |
| -------------- | ------------------------------------------------------------------------- |
| Caddy          | Proxy: handles HTTPS and sends each name to the right container           |
| GitHub Actions | Builds the images, runs the tests and checks lint and format              |
| doco-cd        | Deploys a new version after a merge                                       |
| Beszel         | Monitoring of the server and the containers, at <https://monitor.icde.nl> |
| Pocket ID      | Accounts and login with a passkey, at <https://auth.icde.nl>              |
| OAuth2 Proxy   | Lets only logged-in users into ICDE, see [docs/login.md](docs/login.md)   |
| Dependabot     | Opens a pull request with new versions every week                         |

## Start development

Build and test natively.
You need Clang, CMake, Ninja and [vcpkg](https://vcpkg.io).
Set `VCPKG_ROOT` to the folder of vcpkg.
Run this in `api/` or `documentserver/`:

```sh
cmake --preset release -DCMAKE_CXX_CLANG_TIDY=
cmake --build --preset release
ctest --preset release
```

The first build is slow, because vcpkg then builds the libraries.
After that, a build takes a few seconds.
Clang-tidy is off here, because CI runs it on each pull request.

## API contract and Swagger UI

The contract of the REST API is in [api/openapi.yaml](api/openapi.yaml).
Swagger UI shows the contract, and can call the API with "Try it out".

| Where                           | Address                          |
| ------------------------------- | -------------------------------- |
| Production                      | <https://icde.nl/swagger/>       |
| Development                     | <https://dev.icde.nl/swagger/>   |
| On a laptop, with `npm run dev` | <http://localhost:5173/swagger/> |

Run `npm run dev` in `web/`.
It passes the calls to `/api` on to port 8080, so the API must run there.
A laptop has no login: `npm run dev` sends a fixed developer along.
You do not need the button Authorize in Swagger UI, because the browser sends the login itself.
[docs/login.md](docs/login.md) explains the login.

The frontend makes its TypeScript client from the contract.
`npm run generate` in `web/` makes the types of that client.
`npm run dev`, `lint`, `build` and `format` do that automatically at the start.
Start `npm run dev` again after a change in the contract.

### Frontend with the API on a laptop

The frontend needs the API, and the API needs PostgreSQL.
[db/README.md](db/README.md) explains how to make the tables, with example data.
Build the API as above, and start it in `api/`:

```sh
PGHOST=localhost PGUSER=icde_api PGPASSWORD=icde_api PGDATABASE=icde ./build/icde-api
```

Then start the frontend in another terminal, and open <http://localhost:5173>:

```sh
cd web && npm install && npm run dev
```

## Lint and format

Each pull request runs the workflow CI.
It first checks the format of C++ with clang-format, and the Compose files.
Then it builds the images.
Each Dockerfile runs the unit tests of its program.
The frontend also runs ESLint and Prettier for TypeScript, and Redocly and Prettier for the API
contract.
The image of a C++ program also runs clang-tidy on the files that the pull request changes.
A change to a header or `.clang-tidy` checks all files.
A finding fails the build.
Last, the integration tests call the endpoints of the API with a real database, see
[docs/layers.md](docs/layers.md#tests).
VS Code with the recommended extensions formats a file when you save it.

Check the frontend yourself, or fix the format with `npm run format`:

```sh
cd web && npm run lint
```

Fix the format of a C++ file with the same clang-format as CI, through
[uv](https://docs.astral.sh/uv/):

```sh
uvx clang-format@21.1.2 -i api/src/main.cpp
```

The preset `release` runs clang-tidy on each file, in `api/` or `documentserver/`.
You need clang-tidy on your laptop for that, on macOS through `brew install llvm`.

```sh
cmake --preset release && cmake --build --preset release
```

## Documentation

| Document                                         | Contents                                    |
| ------------------------------------------------ | ------------------------------------------- |
| [Design document](docs/design/)                  | Requirements and design, also as [PDF][pdf] |
| [Tech stack](docs/techstack.md)                  | The chosen tools, with the reason           |
| [Deployment](docs/deployment.md)                 | How a change reaches the server             |
| [Working agreements](docs/working-agreements.md) | Commits, branches, issues and pull requests |
| [Demo script](docs/demo.md)                      | The steps of the live demo                  |
| [Server](docs/server.md)                         | The server and its settings                 |
| [Database](db/README.md)                         | How to change the tables with migrations    |

[pdf]: https://github.com/HAN-Craftsmanship-KL-JJG/casus/releases/tag/preview
