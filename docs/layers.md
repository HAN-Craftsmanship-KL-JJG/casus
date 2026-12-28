# Layers of the API

The API in `api/` has four layers.
The chapter Building blocks in the design document gives these layers.
A layer can use only the layers below it.

Example: the domain does not know about the database.
Because of this, you can test the domain without a database.
You can also change the database and keep the domain as it is.

The build checks these rules.
If code breaks a rule, the build stops with an error.

## The layers

| Layer | Folder | Contents | Can use |
| --- | --- | --- | --- |
| `domain` | `api/src/domain/` | Domain classes, business rules, repository interfaces | Nothing |
| `application` | `api/src/application/` | Handlers, one for each use case | `domain` |
| `data` | `api/src/data/` | Repositories for PostgreSQL | `domain`, Drogon |
| `rest` | `api/src/rest/` | REST endpoints | `application`, `domain`, Drogon, JsonCpp |

An arrow in this graph means "uses":

```mermaid
flowchart TD
    main[main.cpp] --> rest
    main --> data
    rest --> application
    rest --> domain
    application --> domain
    data --> domain
    rest --> drogon[(Drogon)]
    data --> drogon
```

The domain has the repository interfaces.
The data layer has the classes that implement these interfaces.
Thus the arrow goes from the data layer to the domain, not from the domain to the data layer.
This is the Dependency Inversion Principle.

`api/src/main.cpp` is the only file that knows `rest` and `data`.
It starts the server and registers the routes.
It also gives the repositories to the handlers.
Put no business rules in this file.

## Where to put a new class

Put domain classes and interfaces from the chapter Building blocks in `api/src/domain/`.
Put its nine use case handlers in `api/src/application/`.
Name each header and source after the class, such as `CourseUnit.hpp` and `CourseUnit.cpp`.
Interfaces and enumerations need only a header.
Add the files to the matching library in `api/CMakeLists.txt`.

### Class diagram skeletons

The skeletons declare all 38 types in the six class diagrams.
`InvalidInputException` comes from the validation flows described in the same chapter.
Concrete operations have empty bodies or return an empty value until a use case implements them.
An empty pointer, list or string, and a `false` result, are placeholders for unfinished behavior.
The build checks the declarations and bodies without testing those placeholder results.
Copy `ManageCourseUnitHandler` and its controller when you build a use case.

These files have the steps that every use case needs, so do not write them again:

| File | Step |
| --- | --- |
| `application/findCourseUnit` | Finds a course unit, or gives status 404 |
| `application/refuseWhenReused` | Refuses to remove a part that another course unit reuses (BR13) |
| `application/fieldChange` | Turns the new value of a field into a number, and refuses an unknown field |
| `domain/validation` | Checks that a text is not empty or too long, and that a number is positive |
| `data/connectDatabase` | Connects to PostgreSQL, for the program and the integration tests |
| `data/transaction` | Runs queries together, and waits until PostgreSQL has stored them |
| `data/CourseUnitLoader` | Turns the rows of a course unit into objects |
| `rest/answer` | Reads the fields of the JSON, and gives each exception its status code |
| `rest/access` | Checks the role of the user, and gives status 401 or 403 |
| `rest/documentKindJson` | Turns a kind of document into its name in the contract, and back |
| `rest/courseUnitJson` | Turns a course unit into the JSON of the contract |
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
| An entity result or stored association | `std::shared_ptr<T>`, with a short name: `CourseUnitPtr` |
| `List<T>` with entities                | `std::vector<std::shared_ptr<T>>`                       |
| `List<Coverage>`, `List<Violation>`    | `std::vector<T>` with value results                     |
| A list of strings or integers          | `std::vector<std::string>`, `std::vector<int>`          |
| `Map<Integer, String>`                 | `std::map<int, std::string>`                            |
| `byte[]`                               | `std::vector<std::byte>`                                |
| An enumeration                         | `enum class` with `std::uint8_t` as its underlying type |

Shared pointers keep the identity of reused entities across course units.
Read-only entity parameters use `const T&`.
The `reuse` operations accept a shared pointer, because they store that same entity.
`reuseIn` and `copyTo` take a mutable destination by reference.
Queries are `const` and have `[[nodiscard]]`.
The existing `ProgrammeRepository.find` keeps its `std::optional<Programme>` result for the mock.

Handler constructors receive their repository and service dependencies by reference.
The caller owns these dependencies and must keep them alive while the handler uses them.
The consistency handler holds pointers to rules owned by its caller.
The planning handler takes the two concrete rule types so callers cannot swap their roles.
The diagram's `id` parameters use the descriptive name `partId` in C++.

## Tests

`icde_tests` needs no database: the handlers get repositories in memory, such as
`FakeCourseUnitRepository`.
`icde_integration_tests` has two groups of tests with a real PostgreSQL.
CI runs them for each pull request, in the job `tests`.

| Folder | What it tests | Skipped without |
| --- | --- | --- |
| `tests/data` | The repositories | `PGHOST` |
| `tests/api` | Each use case through the REST endpoints of a running API | `API_URL` |

`FakeDocumentserver` answers for the document server, so the tests need no Pandoc or Typst.
It runs inside the test program, on port 8081.

Run them on a laptop, in `api/`.
[db/README.md](../db/README.md) explains how to make the database.

```sh
export PGHOST=localhost PGUSER=icde_api PGPASSWORD=icde_api PGDATABASE=icde
DOCUMENTSERVER_URL=http://127.0.0.1:8081 ./build/icde-api &
API_URL=http://127.0.0.1:8080 ctest --preset release
kill %1
```

### Test report

The job `tests` in CI runs all C++ tests, and measures with llvm-cov which lines of `src/` they run.
The summary of the workflow run shows the coverage per file.
The artifact `test-report` on the same page contains:

| File | Content |
| --- | --- |
| `unit-tests.txt`, `integration-tests.txt` | The result of each test |
| `coverage.txt` | The coverage per file |
| `html/index.html` | The source, with how often each line ran |

The preset `coverage` compiles the program with this measurement.
The stage `tests` of each Dockerfile has the commands that make the report.

## How the build checks the rules

`api/CMakeLists.txt` has all the checks.

### Each layer is a library

Each layer is a library in CMake.
`target_link_libraries` gives the layers and packages that a library can use.

### A layer sees only the headers that it can use

Each library shows only its own folder to the compiler.
A library also sees the folders of the libraries that it links.
Example: `application` links `domain`.
`application` therefore sees `src/application` and `src/domain`, but not `src/data`.

If you include a header from `data` in `application`, the compiler does not find it:

```text
src/application/ViewCoverageHandler.cpp:2:10: fatal error: 'PostgresProgrammeRepository.hpp' file not found
```

### No include with ../

For an include in quotes, the compiler looks first in the folder of the current file.
Thus `#include "../data/PostgresProgrammeRepository.hpp"` finds the header of a different layer.
To stop this, CMake reads all files in `src/` and `tests/`.
If a file has an include with `../`, CMake stops:

```text
CMake Error at CMakeLists.txt:70 (message):
  /src/src/application/ViewCoverageHandler.cpp: include a header by its name,
  without ../
```

### domain and application link no packages

vcpkg puts the headers of all packages in one folder.
If `domain` links one package, it also sees the Drogon headers in that folder.
Thus CMake stops if `domain` links a package.
CMake also stops if `application` links something other than `domain`:

```text
CMake Error at CMakeLists.txt:60 (message):
  application may link only domain, but links: domain;JsonCpp::JsonCpp
```

Because `domain` links no package, a Drogon header in `domain` gives an error:

```text
src/domain/Programme.cpp:2:10: fatal error: 'drogon/drogon.h' file not found
```

## What the build does not check

The build cannot find these two errors.
Look for them when you review code.

- `rest` sees the headers of `domain`, because the handlers return domain objects.
  An endpoint must call a handler.
  It must not call a repository.
- `rest` links Drogon, and Drogon can send SQL to the database.
  An endpoint must not send SQL.
  Only the `data` layer reads and writes the database.
