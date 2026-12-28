# Layers of the API

The API in `api/` has four layers.
The chapter Bouwstenen in the design document gives these layers.
A layer can use only the layers below it.

Example: the domein does not know about the database.
Because of this, you can test the domein without a database.
You can also change the database and keep the domein as it is.

The build checks these rules.
If code breaks a rule, the build stops with an error.

## The layers

| Layer | Folder | Contents | Can use |
| --- | --- | --- | --- |
| `domein` | `api/src/domein/` | Domain classes, business rules, repository interfaces | Nothing |
| `applicatie` | `api/src/applicatie/` | Handlers, one for each use case | `domein` |
| `datalaag` | `api/src/datalaag/` | Repositories for PostgreSQL | `domein`, Drogon |
| `rest` | `api/src/rest/` | REST endpoints | `applicatie`, Drogon, JsonCpp |

An arrow in this graph means "uses":

```mermaid
flowchart TD
    main[main.cpp] --> rest
    main --> datalaag
    rest --> applicatie
    applicatie --> domein
    datalaag --> domein
    rest --> drogon[(Drogon)]
    datalaag --> drogon
```

The domein has the repository interfaces.
The datalaag has the classes that implement these interfaces.
Thus the arrow goes from the datalaag to the domein, not from the domein to the datalaag.
This is the Dependency Inversion Principle.

`api/src/main.cpp` is the only file that knows `rest` and `datalaag`.
It starts the server and registers the routes.
It also gives the repositories to the handlers.
Put no business rules in this file.

## Where to put a new class

Put domain classes and interfaces from the chapter Klassendiagram in `api/src/domein/`.
Put its nine use case handlers in `api/src/applicatie/`.
Name each header and source after the class, such as `OWE.hpp` and `OWE.cpp`.
Interfaces and enumerations need only a header.
Add the files to the matching library in `api/CMakeLists.txt`.

### Class diagram skeletons

The skeletons declare all 38 types in the six class diagrams.
`OngeldigeInvoerException` comes from the validation flows described in the same chapter.
UC01, UC05, UC06, UC07 and UC09 are implemented, from REST endpoint to PostgreSQL.
The other concrete operations have empty bodies or return an empty value until their use case
implements them.
An empty pointer, list or string, and a `false` result, are placeholders for unfinished behavior.
The build checks the declarations and bodies without testing those placeholder results.
Copy `BeheerOWEHandler` and its controller when you build a use case.

These files have the steps that every use case needs, so do not write them again:

| File | Step |
| --- | --- |
| `applicatie/findOWE` | Finds an OWE, or gives status 404 |
| `domein/validation` | Checks that a text is not empty and that a number is positive |
| `datalaag/transaction` | Runs queries together, and waits until PostgreSQL has stored them |
| `datalaag/OWELoader` | Turns the rows of an OWE into objects |
| `rest/answer` | Reads the JSON, and gives each exception its status code |
| `rest/courseUnitJson` | Turns an OWE into the JSON of the contract |
| `rest/routes` | Connects each path to a controller |

Describe the endpoints of the use case in `api/openapi.yaml` first, so the frontend gets its types.
Unfinished instance methods may have a local
`readability-convert-member-functions-to-static` exception.
Their instance form comes from the class diagram.
Remove the exception when the use case implements the method.

The C++ types preserve the operations and associations from the diagram:

| Diagram type                           | C++ type                                                |
| -------------------------------------- | ------------------------------------------------------- |
| `String`, `UUID`                       | `std::string`                                           |
| `boolean`, `Integer`                   | `bool`, `int`                                           |
| An entity result or stored association | `std::shared_ptr<T>`                                    |
| `List<T>` with entities                | `std::vector<std::shared_ptr<T>>`                       |
| `List<Dekking>`, `List<Overtreding>`   | `std::vector<T>` with value results                     |
| A list of strings or integers          | `std::vector<std::string>`, `std::vector<int>`          |
| `Map<Integer, String>`                 | `std::map<int, std::string>`                            |
| `byte[]`                               | `std::vector<std::byte>`                                |
| An enumeration                         | `enum class` with `std::uint8_t` as its underlying type |

Shared pointers keep the identity of reused entities across OWEs.
Read-only entity parameters use `const T&`.
The `hergebruik` operations accept a shared pointer, because they store that same entity.
`hergebruikIn` and `kopieerNaar` take a mutable destination by reference.
Queries are `const` and have `[[nodiscard]]`.
The existing `OpleidingRepository.zoek` keeps its `std::optional<Opleiding>` result for the mock.

Handler constructors receive their repository and service dependencies by reference.
The caller owns these dependencies and must keep them alive while the handler uses them.
The consistency handler holds pointers to rules owned by its caller.
The planning handler takes the two concrete rule types so callers cannot swap their roles.
The diagram's `id` parameters use the descriptive name `onderdeelId` in C++.

## Tests

`icde_tests` needs no database: the handlers get repositories in memory, such as
`FakeOWERepository`.
`icde_integration_tests` uses the real repositories with PostgreSQL.
It skips its tests when the variable `PGHOST` is not set.
Run `dbmate up` first, and set `PGHOST`, `PGUSER`, `PGPASSWORD` and `PGDATABASE`.

## How the build checks the rules

`api/CMakeLists.txt` has all the checks.

### Each layer is a library

Each layer is a library in CMake.
`target_link_libraries` gives the layers and packages that a library can use.

### A layer sees only the headers that it can use

Each library shows only its own folder to the compiler.
A library also sees the folders of the libraries that it links.
Example: `applicatie` links `domein`.
`applicatie` therefore sees `src/applicatie` and `src/domein`, but not `src/datalaag`.

If you include a header from `datalaag` in `applicatie`, the compiler does not find it:

```text
src/applicatie/OpvragenDekkingHandler.cpp:2:10: fatal error: 'PostgresOpleidingRepository.hpp' file not found
```

### No include with ../

For an include in quotes, the compiler looks first in the folder of the current file.
Thus `#include "../datalaag/PostgresOpleidingRepository.hpp"` finds the header of a different layer.
To stop this, CMake reads all files in `src/` and `tests/`.
If a file has an include with `../`, CMake stops:

```text
CMake Error at CMakeLists.txt:70 (message):
  /src/src/applicatie/OpvragenDekkingHandler.cpp: include a header by its name,
  without ../
```

### domein and applicatie link no packages

vcpkg puts the headers of all packages in one folder.
If `domein` links one package, it also sees the Drogon headers in that folder.
Thus CMake stops if `domein` links a package.
CMake also stops if `applicatie` links something other than `domein`:

```text
CMake Error at CMakeLists.txt:60 (message):
  applicatie may link only domein, but links: domein;JsonCpp::JsonCpp
```

Because `domein` links no package, a Drogon header in `domein` gives an error:

```text
src/domein/Opleiding.cpp:2:10: fatal error: 'drogon/drogon.h' file not found
```

## What the build does not check

The build cannot find these two errors.
Look for them when you review code.

- `rest` sees the headers of `domein`, because the handlers return domain objects.
  An endpoint must call a handler.
  It must not call a repository.
- `rest` links Drogon, and Drogon can send SQL to the database.
  An endpoint must not send SQL.
  Only the `datalaag` reads and writes the database.
