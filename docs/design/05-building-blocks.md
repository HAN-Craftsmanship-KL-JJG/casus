# Building blocks

This chapter describes the module structure of ICDE in three levels.
Level 1 divides ICDE into programs, each on its own server.
Level 2 divides the application server into layers.
Level 3 works out the layers application and domain as a class diagram.
The choices A1 to A5 in the chapter [Design choices](09-design-choices.md#design-choices) give the
reasons for the structure.

## Level 1: programs

The component diagram shows the programs and the interfaces between them.

![Component diagram of ICDE](diagrams/component-diagram.svg)

Motivation: ICDE is divided by task.
Each program has one task from the table, and talks to the others only through the drawn
interfaces.
Two borders are a choice: the rules on their own application server (A1), and making files on
their own document server (A2).
Those choices give the alternatives.

| Program | Task | Interface that it offers |
| --- | --- | --- |
| User interface | Shows the screens and sends the system operations | None |
| Application server | Performs the use cases and the business rules | REST API, with JSON |
| Document server | Makes a PDF or Word file from content and layout | Convert: `POST /convert/{format}` |
| Database | Stores the data | SQL |

A web server with Caddy serves the user interface to the browser.
It passes each request for `/api` on to the application server, and adds no logic of its own.

Communication rules:

- The user interface talks only to the REST API (A1).
- Only the application server talks to the database and the document server.
- The document server stores nothing and calls no one (A2).
- Each call goes from left to right in the diagram.
  No program calls a program on its left.

## Level 2: layers of the application server

The package diagram shows the layers of the application server.
A layer is a folder in `api/src/` and a library in the build.

![Package diagram of the application server](diagrams/package-diagram.svg)

| Layer | Task | May use |
| --- | --- | --- |
| `rest` | Turns HTTP and JSON into a call of a handler | `application`, `domain`, Drogon, JsonCpp |
| `application` | A handler per use case, with the system operations | `domain` |
| `domain` | Domain classes, rules, interfaces of repositories and DocumentConverter | Nothing |
| `data` | Implements the interfaces with PostgreSQL and the document server | `domain`, Drogon |
| `main` | Makes the objects and connects them at the start | All layers |

### Communication rules

- A layer uses only the layers in the table.
  There is no cycle between the layers.
- The domain knows no other layer and no library.
  So it can be tested without a database and without a network.
- The domain contains the interfaces of the repositories and of DocumentConverter.
  The data layer implements them (Dependency Inversion Principle).
  That is why the arrow points from the data layer to the domain, and not the other way round.
- An endpoint in `rest` calls a handler, never a repository.
  It reads the domain objects that the handler returns, and turns them into JSON (A5).
  A controller holds the endpoints of a use case and is named after its handler:
  ReusePartController calls ReusePartHandler.
- Only the data layer sends SQL to the database and calls the document server.
- Only `main` knows both `rest` and `data`.
  It makes the repositories and gives them to the handlers (Dependency Injection).

### What crosses a border

| Border | Form |
| --- | --- |
| User interface and `rest` | JSON over HTTP |
| `rest` and `application` | Strings, numbers and lists as parameters, domain objects as result |
| `application` and `domain` | Domain objects |
| `data` and database | SQL with parameters, rows back |
| `data` and document server | Content and layout over HTTP, the file back |

JSON exists only in `rest`.
So another data format changes only `rest`.
SQL exists only in the data layer.
So another database changes only the data layer.

### How the build checks the rules

Each layer is its own CMake library.
A library sees only the headers of the layers that it may use.
So a forbidden include stops the build, such as this include in the application layer:

```text
src/application/ViewCoverageHandler.cpp:2:10: fatal error: 'PostgresProgrammeRepository.hpp' file not found
```

The build also stops when the domain or the application layer links a library.
The build cannot check two rules, because `rest` sees the headers of the domain:
an endpoint calls no repository, and sends no SQL.
A review checks those two.

### Patterns per layer

The layers follow the Layers pattern with the three layers of Fowler.
`rest` is the presentation layer of the server, `application` and `domain` form the domain layer,
and `data` is the data source layer.
The table gives the patterns of each layer, with the
[requirement](10-quality-requirements.md#quality-requirements) that each pattern serves.
Strategy and Adapter come from Design Patterns (Gang of Four).
The other patterns come from Patterns of Enterprise Application Architecture (PoEAA).

| Layer | Pattern | Where | Why | Requirement |
| --- | --- | --- | --- | --- |
| `rest` | Remote Facade | The controllers, with an endpoint per system operation | One network call per step of the user, not one per domain object | A later connection |
| `rest` | Data Transfer Object | The JSON message of an endpoint | The user interface gets only the data, not the domain objects | Replaceability |
| `application` | Service Layer | The handlers | One entry per use case, which directs the domain objects and repositories | A later connection |
| `domain` | Domain Model | The domain classes | Rules such as BR5 and reuse (K6) need objects with behaviour and polymorphism | Correctness |
| `domain` | Strategy | ConsistencyRule, with a class per rule | A new rule changes no existing class (K4) | Extensible |
| `domain` | Separated Interface | The interfaces of the repositories and DocumentConverter | The domain does not know the implementation | Replaceability |
| `domain` | Identity Field | The id of CourseUnit, OutcomeUnit, CourseUnitPart and Criterion | It connects an object to its row, and shows that two objects are the same part | Share parts |
| `data` | Repository | The Postgres repositories | The domain asks for objects without knowing SQL (K2) | Correctness |
| `data` | Data Mapper | The Postgres repositories and CourseUnitLoader | They turn rows into domain objects, and those stay free of SQL | Replaceability |
| `data` | Identity Map | CourseUnitLoader, for one request | A part that two course units use is one object in memory (BR6) | Share parts |
| `data` | Foreign Key Mapping | A column such as `course_unit_id` | It stores a reference to one object | Correctness |
| `data` | Association Table Mapping | Tables such as `lesson_criterion` and `reused_part` | They store a relation between many objects on both sides | Share parts |
| `data` | Class Table Inheritance | The table `part`, with a table per kind of part | Reuse needs one foreign key for all kinds | Share parts |
| `data` | Adapter | HttpDocumentConverter | It gives the document server the interface that the domain expects | Replaceability |
| `data` | Gateway | HttpDocumentConverter | One class knows the HTTP request to the document server | Replaceability |
| `data` | Optimistic Offline Lock | changeField of CourseUnitRepository | Two users can work at the same time without locking (K8) | Working together |
| tests | Service Stub | The fake repositories and FakeDocumentserver | A test needs no database, or no Pandoc and Typst | Correctness |

According to Larman, a handler also belongs to the GRASP pattern Controller (K1).
The [Principles](08-concepts.md#principles) give the other GRASP patterns.

Each C++, TypeScript and SQL file has a comment `Pattern:` at the top.
It names the pattern that the file belongs to or uses, with the names of this chapter.

Not used:

- Transaction Script and Active Record.
  Both put the rules or the SQL together, and then the domain cannot be tested without a database
  (A1).
- Unit of Work and Lazy Load.
  A request loads one course unit, changes it and saves it.
  With the number of users of ICDE, delayed loading is not needed.
- The web presentation patterns, such as Page Controller and Template View.
  They make HTML on the server, and ICDE makes the screens in the browser with React.

### User interface and document server

The user interface and the document server have no layers.
The user interface shows data and has no rules of its own.
A screen that manages items has the name of the class, such as DocumentTemplatesPage.
Each other screen has the name of its use case, such as ReusePartTab for UC07.
The document server is one endpoint that starts Pandoc or Typst.
For these two programs, a division into layers only adds files.

They do use patterns:

| Program | Pattern | Where | Why |
| --- | --- | --- | --- |
| User interface | Gateway | `api/client.ts` and `api/call.ts` | One place for every call to the server and for its failures |
| User interface | Data Transfer Object | `api/types.ts` | The types come from the contract of the API, without rules |
| User interface | Optimistic Offline Lock | `useDraft.ts` | It sends the original value with each change, and shows a conflict (K8) |
| Document server | Remote Facade | `main.cpp` | One request makes one file |
| Document server | Gateway | `convert.cpp` | One file knows the commands of Pandoc and Typst |

## Level 3: classes of application and domain

Level 3 works out the layers application and domain as a design class diagram (DCD).

### Approach of the class diagram

An association has no name.
Multiplicity and role name are only at the target side (Larman 7.4).
The system operations come from the
[system sequence diagrams](06-runtime.md#system-sequence-diagrams).
The GRASP patterns divide the responsibilities, and the sequence diagrams check the design.

### Class diagrams

The design is in six diagrams, so each diagram stays readable.
Each class is complete in one diagram, with attributes and operations.
In another diagram it has only its name.
Each parameter of an operation is on its own line.

The colour of a class shows in which diagram it is complete.
A class has the same colour in each diagram.

| Colour | Diagram in which the class is complete |
| --- | --- |
| Blue | CourseUnit and DocumentTemplate |
| Green | Rubric |
| Yellow | Planning |
| Orange | CourseUnitPart and reuse |
| Purple | Consistency rules and coverage |
| Grey | Handlers and repositories |

Sometimes two arrows go from the same class to the same class, such as from Planning to Lesson.
Those are two associations, each with its own role name.
One arrow points to the own parts of the course unit, such as `lessons`.
The other arrow points to the parts that the course unit reuses from another course unit, such as
`reusedLessons` (K6).
A reused part is the same object as in the course unit of origin, not a copy (BR6).
Only the course unit of origin changes it (BR7), so the design keeps the two lists apart.
This holds for CourseUnit and LearningOutcome, Rubric and Dimension, and Planning with Lesson and
Assessment.

#### CourseUnit and DocumentTemplate

CourseUnit has the outcome units and learning outcomes, and one Rubric and one Planning (K9).

![CourseUnit and DocumentTemplate of ICDE](diagrams/class-diagram-course-unit.svg)

#### Rubric

![Rubric of ICDE](diagrams/class-diagram-rubric.svg)

#### Planning

![Planning of ICDE](diagrams/class-diagram-planning.svg)

#### CourseUnitPart and reuse

LearningOutcome, Dimension, Lesson and Assessment are a CourseUnitPart.
Only Lesson and Assessment are Copyable (K6).

![CourseUnitPart and reuse of ICDE](diagrams/class-diagram-part.svg)

#### Consistency rules and coverage

![Consistency rules and coverage of ICDE](diagrams/class-diagram-consistency.svg)

#### Handlers and repositories

![Handlers and repositories of ICDE](diagrams/class-diagram-handlers.svg)

### From domain model to design

The eleven concepts are eleven classes with the same name.
Like the domain model, the class diagram uses no composition.
CourseUnitPart gets an id (UUID), which UC07 and UC09 use to point to a part.
Rubric and Planning are design classes without a concept in the domain model (K9).
The attribute numberOfWeeks of CourseUnit is in Planning, because only the planning uses the
duration.

Each association can be navigated in one direction, from owner to part and from lesson or
assessment to criterion, without a cycle (Low Coupling).
A question in the other direction goes to a class with the overview, such as Planning for the
lessons of a criterion and CourseUnitRepository.isReused for BR13.

### Traceability

#### Per use case

| Use case | Handler | Classes and operations |
| --- | --- | --- |
| UC01 | ManageCourseUnitHandler | Programme.createCourseUnit, CourseUnit.addOutcomeUnit, CourseUnit.removeOutcomeUnit |
| UC02 | ManageCourseUnitHandler | CourseUnit.addLearningOutcome, OutcomeUnit.addLearningOutcome |
| UC03 | ManageRubricHandler | CourseUnit.findLearningOutcomes, Rubric.addDimension, Dimension.addCriterion |
| UC04 | ManagePlanningHandler | Rubric.findCriteria, Planning.addLesson, Lesson.addCriterion, LessonContributesRule |
| UC05 | CheckConsistencyHandler | ConsistencyRule with five rules, Violation |
| UC06 | GenerateDocumentHandler | DocumentTemplate.createContent, DocumentConverter.convert |
| UC07 | ReusePartHandler | CourseUnit.contains, CourseUnitPart.reuseIn, copyTo, CourseUnit.remove |
| UC08 | ViewCoverageHandler | Programme.determineCoverage, CourseUnit.determineCoverage, Coverage.merge |
| UC09 | SharePartHandler | CourseUnitPart.share |
| UC10 | ManageDocumentTemplateHandler | DocumentTemplate |
| UC11 | ManagePlanningHandler | Planning.addAssessment, Assessment.addCriterion, AssessmentLoadRule |

The names of the use cases are in the
[overview of the use cases](01-introduction-and-goals.md#overview-of-the-use-cases).

Removing works like this:

- A learning outcome, dimension, lesson or assessment: ManageCourseUnitHandler.removePart,
  CourseUnit.remove and CourseUnitRepository.removePart.
  One operation is enough, because each of them is a CourseUnitPart.
  CourseUnit passes the question on to OutcomeUnit, Rubric and Planning (K9).
  It refuses to remove the only learning outcome of a criterion, because a criterion tests at least
  one ([Associations](08-concepts.md#associations)).
- The reference to a reused part: ReusePartHandler.removeReusedPart, CourseUnit.remove and
  CourseUnitRepository.removeReusedPart (K11).
- A criterion is not a CourseUnitPart: ManageRubricHandler.removeCriterion,
  Dimension.removeCriterion and CourseUnitRepository.removeCriterion.
- An outcome unit is not a CourseUnitPart: ManageCourseUnitHandler.removeOutcomeUnit,
  CourseUnit.removeOutcomeUnit and CourseUnitRepository.removeOutcomeUnit.
- A course unit: ManageCourseUnitHandler.removeCourseUnit and CourseUnitRepository.remove.
- A document template: ManageDocumentTemplateHandler.removeTemplate and
  DocumentTemplateRepository.remove.
  No other object refers to a template, so there is nothing to check (A9).

#### Per business rule

For each rule, the class that checks it, and the sequence diagram (SD) that shows it.
The rules without an SD belong to CRUD use cases, see the
[approach of the sequence diagrams](06-runtime.md#approach-of-the-sequence-diagrams).

| Rule | Class and operation | SD |
| --- | --- | --- |
| BR1 | LearningOutcomeTestedRule, with Criterion.tests | BR1 |
| BR2 | LessonContributesRule, with Lesson.hasCriteria | check, addLesson |
| BR3 | CriterionHasLessonRule, with Lesson.covers | check |
| BR4 | CriterionAssessedRule, with Assessment.assesses | check |
| BR5 | AssessmentLoadRule, with Assessment.includes | BR5, addAssessment |
| BR6 | CourseUnitPart.reuseIn keeps a reference, not a copy | reusePart |
| BR7 | Only the CourseUnit that has the part in its own lists changes it | - |
| BR8 | Programme.createCourseUnit with the first outcome unit, CourseUnit.removeOutcomeUnit, CourseUnitRepository.find | - |
| BR9 | OutcomeUnit.addLearningOutcome, with CourseUnit for a unique number, also in CourseUnit.reuse (K10) | - |
| BR10 | Rubric.addDimension, Dimension.addCriterion, removeCriterion | - |
| BR11 | Planning.addLesson, checkWeek, Rubric.findCriteria, Rubric.requireCriteria (K10) | addLesson, copyPart, reusePart |
| BR12 | ManageDocumentTemplateHandler, with DocumentTemplateRepository.find | - |
| BR13 | removePart, removeCriterion, removeCourseUnit, CourseUnitRepository.isReused | - |
| BR14 | Planning.addAssessment, checkWeek, Rubric.findCriteria, Rubric.requireCriteria (K10) | addAssessment |

### What the diagrams leave out

- Getters and setters, because they add little information (Larman 7.6).
- Constructors, because the create and add operations already show who makes what (K7).
- Changing and viewing in the CRUD use cases.
  A handler checks a new value with the same rules as when adding.
  Then it changes one field with CourseUnitRepository.changeField (K8).
  The objectId is the UUID under which the data layer stores the object.
  The diagrams do show the change of the criteria of a lesson or assessment, because that is a list
  (K12).
- Error messages: a validation rule or exceptional flow throws an InvalidInputException, such as
  flow 2A of UC05 and flow 4A of UC04, UC06, UC07 and UC11.
- The user interface and the implementation of the repositories and of DocumentConverter.
  They are in [level 2](05-building-blocks.md#level-2-layers-of-the-application-server).
