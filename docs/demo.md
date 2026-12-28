# Demo script

The steps of the live demo: first the working features, then the module structure, then the
communication between the servers.
The features come first, so each later question can point to something that everyone has seen.
Each step gives the action, the result, and the code to open when someone asks for it.

## Before the demo

1. Open <https://dev.icde.nl> and log in with an account that has the roles `course-developer`,
   `programme-coordinator` and `functional-administrator`, see [Accounts](server.md#accounts).
2. Check that the course units of the programme ICT are there, with their example data.
3. Remove the course unit `DEMO`, if an earlier practice left one.
4. Open the repository in an editor, and the design document next to it.
5. Practise once without the script: everyone in the team must be able to do every step.

If the site is down, run the same version on a laptop with `docker compose up --build`.

## Working features

The steps tell one story: a developer designs a new course unit.
They follow the priority of the client, with the consistency check as the centre.

| Step | Action | What to point out |
| --- | --- | --- |
| UC01 | Add the course unit `DEMO`: 15 credits, 8 weeks, with its first outcome unit | The code is unique (BR8) |
| UC02 | Add learning outcomes 1 and 2 | A second number 1 is refused (BR9) |
| UC03 | Add a dimension with criterion `C1` that tests learning outcome 1 | The dialog adds the dimension and its first criterion together |
| UC11 | Add an assessment from week 2 to 6, without a criterion | Week 9 is refused (BR14) |
| UC04 | Add a lesson in week 2, without a criterion | It is saved, with a warning (BR2) |
| UC05 | Open Consistency | The highest priority: each warning names the rule and the part |
| UC04, UC11 | Click Edit, and tick `C1` for the lesson and the assessment | Warnings disappear while you solve them |
| UC05 | Open Consistency again | Only learning outcome 2 is left (BR1) |
| UC06 | Generate the course unit description, as PDF and as Word | Content and form are apart: one content, two files |
| UC09 | Share the lesson | Now other course units can find it |
| UC07 | Open `OOSE-DT`, and copy the lesson from Reuse | A copy starts without criteria |
| UC07 | Open `DEMO`, and add a reference to the shared lesson `Refactoring` | It is refused, because the lesson needs a criterion that `DEMO` does not have (BR11) |
| UC07 | Add a reference to the dimension `Code quality`, and then to `Refactoring` | A reference follows the original (BR6), a copy does not |
| UC08 | Open Coverage for ICT | A learning outcome without a criterion is visible at once |
| UC10 | Open Document templates and change a layout, then make the PDF again | The form changes without a new version of ICDE |

One more step shows that two users can work at the same time (K8):

1. Open `DEMO` in two windows, and click Edit in both.
2. Change the name in the first window.
3. Change the name in the second window: ICDE refuses it and shows the new name.

Clean up after a practice: remove the copied lesson from `OOSE-DT`, undo the layout, and remove
`DEMO`.

## Module structure

Show the three levels in the chapter
[Building blocks](design/05-building-blocks.md#building-blocks) of the design document, and then
the same names in the code.

| Level | In the design | In the code |
| --- | --- | --- |
| Programs | Component diagram | `web/`, `api/`, `documentserver/` and `db/` |
| Layers | Package diagram | The folders in `api/src/`, each a library in `api/CMakeLists.txt` |
| Classes | Class diagrams | A `.hpp` and a `.cpp` file with the name of the class |

Then follow one call through the layers, `POST /api/course-units/{code}/lessons`:

1. `web/src/tabs/LessonsTab.tsx` sends the call.
2. `api/src/rest/routes.cpp` checks the role and passes the call on.
3. `api/src/rest/ManagePlanningController.cpp` turns JSON into parameters (Remote Facade).
4. `api/src/application/ManagePlanningHandler.cpp` directs the steps (Service Layer).
5. `api/src/domain/Planning.cpp` checks the week and makes the lesson (Domain Model, Creator).
6. `api/src/data/PostgresCourseUnitRepository.cpp` stores the row (Repository, Data Mapper).

Show that the build keeps the layers apart:

1. Add `#include "PostgresProgrammeRepository.hpp"` to
   `api/src/application/ViewCoverageHandler.cpp`.
2. Build: the compiler does not find the file, because `application` may not use `data`.
3. Undo the change.

### Find the code of a feature

The handler, the controller, the screen and the test have the name of the use case.

| Use case | Handler and controller | Screen |
| --- | --- | --- |
| UC01, UC02 | `ManageCourseUnit` | `CourseUnitsPage`, `CourseUnitPage`, `LearningOutcomesTab` |
| UC03 | `ManageRubric` | `RubricTab` |
| UC04, UC11 | `ManagePlanning` | `LessonsTab`, `AssessmentsTab` |
| UC05 | `CheckConsistency` | `CheckConsistencyTab` |
| UC06 | `GenerateDocument` | `GenerateDocumentTab` |
| UC07 | `ReusePart` | `ReusePartTab` |
| UC08 | `ViewCoverage` | `ViewCoveragePage` |
| UC09 | `SharePart` | `PartActions` |
| UC10 | `ManageDocumentTemplate` | `DocumentTemplatesPage` |

Business rules BR1 to BR5 have a class each in `api/src/domain/`, such as `AssessmentLoadRule`.
The table [Per business rule](design/05-building-blocks.md#per-business-rule) gives the others.

### Questions about the structure

| Question | Answer |
| --- | --- |
| Why does the domain not know the database? | Then the rules can be tested without one. The domain has the interface `CourseUnitRepository`, and the data layer implements it (Dependency Inversion Principle) |
| What does it take to add a consistency rule? | A new class that implements `ConsistencyRule`, and one line in `api/src/main.cpp` (Strategy, Open/Closed Principle) |
| Why a handler per use case? | High Cohesion: a use case changes for its own reason (K1) |
| Why a separate document server? | Pandoc and Typst are heavy and need no rules of ICDE. A slow document does not stop the application server (A2) |
| Which rule does the build not check? | An endpoint could call a repository, because `rest` sees the headers of the domain (A5). A review checks this |

## Remote communication

A remote procedure call (RPC) calls an operation on another computer as if it were local.
ICDE uses REST instead: a path names a thing, and the HTTP method is the action (A6).
The ideas behind RPC are still there:

| Concept | In ICDE |
| --- | --- |
| Interface definition | `api/openapi.yaml`, the contract between the user interface and the application server |
| Client stub | `web/src/api/client.ts`, with types that are made from the contract |
| Server side of the call | `api/src/rest/routes.cpp` and the controllers |
| Marshalling: data to text and back | `courseUnitJson.cpp` writes JSON, `answer.cpp` reads its fields |
| Coarse-grained interface | One call gives a whole course unit, because each call over a network costs time (Remote Facade) |
| Data Transfer Object | The JSON message, which differs from the domain object |
| Synchronous call | The caller waits for the answer (A3) |
| Partial failure | The other server can be down: `HttpDocumentConverter` stops waiting after 30 seconds, and the user gets a message |
| Idempotent call | Repeating a PUT or DELETE changes nothing more, such as sharing a part twice |

Show it live: open the network tab of the browser, add a lesson, and point out the method, the
path, the JSON and the status code.
[Swagger UI](https://dev.icde.nl/swagger/) shows the contract.

### Questions about the communication

| Question | Answer |
| --- | --- |
| How does the application talk to the database? | With SQL over a TCP connection, through the database client of Drogon. Only `api/src/data/` does this. Each value is a parameter, and the repository turns rows into objects (Data Mapper) |
| Where do I change the code to use a different data format? | Only in `api/src/rest/`, for example `courseUnitJson.cpp` and `answer.cpp`, and in `web/src/api/`. The handlers and the domain do not know JSON |
| Where do I change the code to use a different database? | Only in `api/src/data/`, and in the migrations in `db/`. The interfaces in the domain stay the same |
| Where do I add another file type for a document? | `FileType` in the domain, `HttpDocumentConverter` and `documentserver/src/convert.cpp` |
| How does the application talk to the document server? | `POST /convert/pdf` or `/convert/docx` over HTTP, with Markdown in the body and the file as answer |
| What if two users change the same field? | The update also compares the old value, and the second user gets status 409 (Optimistic Offline Lock, K8) |
| Why REST and not RPC? | The meaning of GET, PUT and DELETE is known, and any program can call it. RPC needs a stub for each language (A6) |

## Version control and dependencies

Show these in GitHub, and name them exactly.

| Feature of Git and GitHub | How the team uses it |
| --- | --- |
| Branches | Git flow: `main`, `develop`, and a branch per change |
| Commits | One logical change each, with Conventional Commits |
| Pull requests | One approval and a passing build before a merge |
| Issues | Each pull request closes an issue |
| Tags and releases | A tag such as `v0.4.0` publishes a release with the design document |
| GitHub Actions | Builds, tests and checks every pull request, and deploys `develop` and `main` |

| Tool | What it manages | File |
| --- | --- | --- |
| CMake | The build, with a library per layer | `api/CMakeLists.txt` |
| vcpkg | The C++ libraries, all at the versions of one `builtin-baseline` | `api/vcpkg.json` |
| npm | The TypeScript libraries, with exact versions in the lock file | `web/package.json`, `web/package-lock.json` |
| Docker | The images, with a fixed version per base image | The Dockerfiles and Compose files |
| dbmate | The versions of the tables | `db/migrations/` |
| Dependabot | A pull request with new versions every week | `.github/dependabot.yml` |

## Tests

Open the latest run of the workflow `CI` and its job `tests`.
The summary shows the coverage per file, for the unit tests and the integration tests together.
[Layers of the API](layers.md#tests) explains the two kinds of tests.
