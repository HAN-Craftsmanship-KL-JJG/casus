# Concepts

This chapter describes the concepts that return in several parts of ICDE.

## Domain model

The domain model records the terms from the use cases and their relations, and checks the model
against the use cases.

### Diagram

![Domain model of ICDE](diagrams/domain-model.svg)

### Concepts of the domain

The concepts come from Noun Phrase Identification: the nouns in the case, the module description
and the use case descriptions.
Synonyms, roles and things outside the system drop out.
The model has 11 concepts: only the concepts that a use case needs.
The [Glossary](12-glossary.md#dutch-terms) gives the Dutch nouns of the case.

| Noun | Decision | Meaning or reason |
| --- | --- | --- |
| programme | concept Programme | A bachelor programme, such as HBO-ICT. UC08 chooses a programme. |
| course unit, module | concept CourseUnit | A unit of education, such as OOSE-DT. |
| unit of learning outcomes | concept OutcomeUnit | A section of a course unit. ICDE generates the outcome unit description. |
| learning outcome, learning goal | concept LearningOutcome | What a student can do after the course unit. |
| dimension | concept Dimension | A group of criteria in the rubric. |
| assessment criterion | concept Criterion | A requirement in the rubric, the core of the consistency check. |
| level | concept Level | A score on a criterion, with a description. |
| lesson, lesson plan | concept Lesson | A lesson. The lesson plan is the collection of lessons. |
| test, assignment, assessment | concept Assessment | A test or assignment in the assessment plan. |
| part, part of the education | concept CourseUnitPart | Abstract: a learning outcome, dimension, lesson or assessment that can be shared (D2). |
| document template, document format, template | concept DocumentTemplate | The form of a kind of document, separate from the content. |
| profile, programme profile | no concept | The HAN has no profiles, see D3. |
| rubric | no concept | A dimension with criteria and levels. |
| assessment plan | no concept | The collection of assessments. |
| teaching week | attribute | A week number without properties of its own. |
| developer, coordinator, administrator, guest | no concept | Roles of actors, not domain knowledge. |
| course unit description, assessment form | no concept | Output of UC06, not stored (A9). |
| PDF, Word | no concept | File type that the user chooses in UC06. |
| student, grade | no concept | ICDE records no grades. |
| inconsistency, coverage overview | no concept | Output of UC05 and UC08. |
| version, version control | no concept | A non-functional requirement for working together. |
| Brightspace, Osiris | no concept | External systems without a connection in the prototype. |
| didactics | no concept | A way of working, not a thing with data. |

Explanation of some attributes:

- numberOfWeeks of CourseUnit is the duration in teaching weeks, see BR8.
- week of Lesson is a teaching week.
- weight and minimumScore come from the rubric.
- kind of Assessment is test or assignment.
- documentKind is course unit description, outcome unit description, assessment plan or assessment
  form.
- shared says if other course units can reuse the part (UC09).
- parts, order and layout of DocumentTemplate set which data the document shows, in which order and
  how.
  The file type (PDF or Word) is not an attribute, because the user chooses it for each document in
  UC06.

### Associations

A multiplicity is next to the concept that it counts.
The question per association: how many Bs does an A have to do with, during the whole life of A?

| Association | Multiplicity | Reason |
| --- | --- | --- |
| Programme offers CourseUnit | 1 : 0..* | A course unit belongs to one programme, the owner. |
| CourseUnit consists of OutcomeUnit | 1 : 1..* | The case: a course unit consists of one or more outcome units. |
| OutcomeUnit groups LearningOutcome | 1 : 0..* | UC05 reports a course unit without learning outcomes (2A). |
| CourseUnit assesses with Dimension | 1 : 0..* | A new course unit has no rubric yet. |
| Dimension consists of Criterion | 1 : 1..* | BR10, group of criteria. |
| Criterion distinguishes Level | 1 : 1..* | Without a level there is nothing to score. |
| CourseUnit plans Lesson | 1 : 0..* | A new course unit has no lessons yet. |
| CourseUnit plans Assessment | 1 : 0..* | A new course unit has no assessments yet. |
| Criterion tests LearningOutcome | 0..* : 1..* | BR1 checks the side 0..*. |
| Lesson contributes to Criterion | 0..* : 0..* | BR2 and BR3. |
| Assessment assesses Criterion | 0..* : 0..* | BR4. |
| CourseUnit reuses CourseUnitPart | 0..* : 0..* | UC07, BR6, BR7, BR13. |

Read 0..* : 1..* at tests like this: a criterion tests at least one learning outcome, and a
learning outcome is tested by zero or more criteria.

The model uses no composition: almost no concept exists without its course unit, so composition
would be everywhere without adding anything.

DocumentTemplate has no association, because a template holds for all course units.
UC06 combines template and course unit only when it generates the document.

### Constraints that the diagram does not show

These rules also hold, but a multiplicity cannot show them.
The codes refer to the [business rules](01-introduction-and-goals.md#business-rules).
A part of the course unit is an own or a reused part.

- A criterion tests only learning outcomes of the course unit of its dimension.
- A lesson and an assessment link only criteria of their course unit (BR11, BR14).
- week, startWeek and deadlineWeek are within numberOfWeeks of the course unit (BR11, BR14).
- A course unit reuses only parts of another course unit with shared = yes.

### Validation

The table shows that the domain model contains the data of each use case.

| Use case | Rules | Data | In the model |
| --- | --- | --- | --- |
| UC01 Manage course unit | BR8, BR13 | Course unit with programme and outcome units | CourseUnit, offers, consists of |
| UC02 Manage learning outcomes | BR9, BR13 | Learning outcome with outcome unit | LearningOutcome, groups |
| UC03 Manage assessment criteria | BR10, BR13 | Rubric, tested learning outcomes | Dimension, Criterion, Level, tests |
| UC04 Manage lesson plan | BR2, BR11, BR13 | Lesson with criteria | Lesson, plans, contributes to |
| UC05 Check consistency of course unit | BR1 to BR5 | Links and weeks | tests, contributes to, assesses, startWeek, deadlineWeek |
| UC06 Generate document | BR12 | Template and content of the course unit | DocumentTemplate, CourseUnit with its parts |
| UC07 Reuse shared part | BR6, BR7, BR13 | Shared part | CourseUnitPart, shared, reuses |
| UC08 View coverage overview | BR1, BR3, BR4 | The criteria, assessments and lessons per learning outcome | offers, consists of, groups, tests, contributes to, assesses |
| UC09 Share course unit part | | Learning outcome or rubric | CourseUnitPart, shared |
| UC10 Manage document template | BR12 | Template | DocumentTemplate |
| UC11 Manage assessment plan | BR5, BR13, BR14 | Assessment with criteria | Assessment, plans, assesses |

Each flow fits the multiplicities:

- UC04 flow 6A saves a lesson without criteria, which is possible because of contributes to 0..*.
- UC05 and UC08 flow 2A report a course unit without learning outcomes, which is possible because
  of groups 0..*.
- A rubric is a Dimension with its criteria and levels.

## Database design

PostgreSQL stores the objects of the domain in 15 tables.
The data layer turns rows into objects and objects into rows (Data Mapper), so the domain does not
know the tables.

### Tables

A line without a circle at its end means exactly one, a circle means zero, and a fork means many.
A dot marks a column that always has a value.

![Database design of ICDE](diagrams/database.svg)

| Table | Class | One row is |
| --- | --- | --- |
| `programme` | Programme | A programme |
| `course_unit` | CourseUnit, Planning | A course unit, with the number of weeks of its planning |
| `outcome_unit` | OutcomeUnit | An outcome unit of a course unit |
| `part` | CourseUnitPart | What all kinds of part have: the id, and if the part is shared |
| `learning_outcome` | LearningOutcome | A learning outcome of an outcome unit |
| `dimension` | Dimension | A dimension of a course unit |
| `lesson` | Lesson | A lesson of a course unit |
| `assessment` | Assessment | An assessment of a course unit |
| `criterion` | Criterion | A criterion of a dimension |
| `level` | Level | A score of a criterion, with its description |
| `criterion_learning_outcome` | - | A criterion tests a learning outcome |
| `lesson_criterion` | - | A lesson contributes to a criterion |
| `assessment_criterion` | - | An assessment assesses a criterion |
| `reused_part` | - | A course unit reuses a part of another course unit (BR6) |
| `document_template` | DocumentTemplate | A document template |

These classes have no table:

- Rubric and Planning, because a course unit has exactly one of each (K9).
  The dimensions, lessons and assessments point to the course unit itself.
- Violation and Coverage, because ICDE determines them again for each question.

A generated document has no table either, because ICDE makes it again for each request (A9).

### From class to table

Each rule is a pattern of the data layer, see
[Patterns per layer](05-building-blocks.md#patterns-per-layer).

| In the class diagram | In the database | Pattern |
| --- | --- | --- |
| A class | A table with the same name in lowercase, with an underscore between two words | Data Mapper |
| The identity of an object | A UUID as primary key, such as `criterion_id` | Identity Field |
| An association to one object, or a list of parts | A foreign key in the table at the side of many, such as `dimension_id` in `criterion` | Foreign Key Mapping |
| An association with many objects on both sides | A table with two foreign keys, which together are the primary key | Association Table Mapping |
| The generalisation CourseUnitPart | The table `part`, and a table per kind with the same key `part_id` (A8) | Class Table Inheritance |

### Keys and types

- PostgreSQL makes the UUID when it stores a new row.
  An object without an id is therefore new.
- The code of a course unit is unique (BR8), and so are the number of a learning outcome within its
  outcome unit and the code of a criterion within its dimension.
- A foreign key in the table of a class has an index, and so has `part_id` in `reused_part`.
- A code has at most 50 characters and a name at most 255.
  The domain checks the same maximum, so the user gets a message (K13).
- `weight`, `minimum_score` and `score` have two decimals.
  The domain uses whole numbers, from 1 to 999999.
- `parts` of `document_template` is a JSON list, because the order counts and nothing refers to
  one part of a template.

### Deleting rows

| Delete | Then the database |
| --- | --- |
| A row of `part` | Deletes the row of the kind, its links and its rows in `reused_part` |
| A row of `criterion` | Deletes its links to learning outcomes, lessons and assessments |
| A row of `course_unit` | Deletes its rows in `reused_part` |
| A row that still has other rows, such as a dimension with criteria or a course unit with lessons | Refuses |

The repository therefore deletes from the bottom up, in one transaction: levels, criteria, parts,
outcome units, and then the course unit.
A mistake in the code then gives an error, and does not silently delete a whole rubric.

### Tables per endpoint

An endpoint does not read or write a table itself.
It calls a handler, the handler works with objects, and the repository turns those into rows.
The table below shows which rows change.
Each path starts with `/api/course-units/{code}`, except the last row.

| Path | POST or PUT adds rows to | PATCH changes one column of | DELETE removes rows from |
| --- | --- | --- | --- |
| The course unit itself | `course_unit`, `outcome_unit` | `course_unit` | All tables with its own rows |
| `/outcome-units` | `outcome_unit` | - | `outcome_unit` |
| `/learning-outcomes` | `part`, `learning_outcome` | `learning_outcome` | See `/parts` |
| `/dimensions` | `part`, `dimension`, and the tables of `/criteria` | - | See `/parts` |
| `/dimensions/{dimensionName}/criteria` | `criterion`, `level`, `criterion_learning_outcome` | `criterion` | `level`, `criterion` |
| `/lessons` | `part`, `lesson`, `lesson_criterion` | `lesson` | See `/parts` |
| `/assessments` | `part`, `assessment`, `assessment_criterion` | `assessment` | See `/parts` |
| `/lessons/{partId}/criteria` | `lesson_criterion` | - | `lesson_criterion` |
| `/assessments/{partId}/criteria` | `assessment_criterion` | - | `assessment_criterion` |
| `/parts/{partId}` | - | - | `level`, `criterion`, `part` |
| `/parts/{partId}/shared` | Sets the column `shared` of `part` | - | - |
| `/reused-parts` | `reused_part` | - | `reused_part`, and links to criteria of the part |
| `/copies` | `part`, and `lesson` or `assessment` | - | - |
| `/api/document-templates` | `document_template` | `document_template` | `document_template` |

A path in the first column also covers the paths of one row, such as `/lessons/{partId}`.

GET changes nothing.
A GET of a course unit, its criteria or its violations reads all tables except
`document_template`, also for the parts that the course unit reuses.
The other endpoints of a course unit read the same before they change a row, because the domain
checks the rules on the objects.

An example, `POST /api/course-units/OOSE-DT/lessons`:

1. The repository reads the course unit with its rubric and planning.
2. Planning checks the week (BR11) and Rubric finds the criteria.
   A mistake gives status 422, and no row changes.
3. The repository adds a row to `part`, a row to `lesson` with the same id, and a row to
   `lesson_criterion` per criterion, in one transaction.
4. The answer has status 201, with the violations of BR2.

### Rules that the database does not check

The domain checks the business rules (A1).
The database checks only the keys and the empty columns, so it accepts rows that break these rules:

- The number of a learning outcome is unique within the whole course unit (BR9), and the code of a
  criterion too.
- A week is within the duration of the course unit (BR11, BR14).
- A dimension has at least one criterion, and a criterion at least one level and one learning
  outcome.
- A part that another course unit reuses cannot be removed (BR13).
  The database would delete the row in `reused_part` as well, so the handler checks this first.

Only the application server and the management program pgAdmin write to the tables.
A change in pgAdmin skips these rules, so change data in ICDE itself.

## API conventions

The REST API of the application server is a Remote Facade on the handlers.
Each endpoint calls one system operation.
The OpenAPI contract of the application server lists all endpoints, with their system operation.
This section gives the rules that each endpoint follows (A6).

Rules for the path:

- Each path starts with `/api`, because the web server sends only those paths to the application
  server.
- A path names a thing, never an action.
  The HTTP method is the action: `/lessons`, not `/addLesson`.
- The words come from the class diagram, in lowercase and in the plural, with a hyphen between two
  words: `/course-units`, `/shared-parts`.
- A path uses the key that the system operation gets: the code of a course unit, the name of a
  programme or the id (UUID) of a part.

| Method | Meaning | Example |
| --- | --- | --- |
| GET | Read, changes nothing | `getCriteria`: `GET /api/course-units/{code}/criteria` |
| POST | Add, or another change | `addLesson`: `POST /api/course-units/{code}/lessons` |
| PATCH | Change one field (K8) | `PATCH /api/course-units/{code}/lessons/{partId}` |
| PUT | Set a state that stays the same when repeated | `share`: `PUT /api/course-units/{code}/parts/{partId}/shared` |
| DELETE | Remove | `removePart`: `DELETE /api/course-units/{code}/parts/{partId}` |

A system operation that adds nothing gets a path that names its result.
`check` is `GET /api/course-units/{code}/violations`, and `generate` is
`POST /api/course-units/{code}/documents`.

Rules for JSON:

- The fields have the names of the parameters and attributes in the class diagram, such as
  `startWeek` and `criterionCodes`.
- A value of an enumeration is the name from the class diagram, such as `ASSESSMENT_PLAN`.
- A UUID is in lowercase, without braces.
- With GET, the other parameters are in the query string, with POST and PATCH in the body.
- PATCH sends `field`, `oldValue` and `newValue` (K8).
- `generate` returns the file, not JSON.
  The header `Accept` chooses PDF or Word, so another file type needs no new path.

A successful call gives 200.
A POST that makes something gives 201, also when the answer contains warnings (Violation).
A DELETE gives 204, or 200 when the answer contains warnings (K12).
The error codes are in [Errors](08-concepts.md#errors).
An error gives an object with the field `message`.

The API has no version number in the path.
The user interface and the application server come from the same commit, so they always match.
A version number is only needed when another system uses the API, such as Brightspace.

## Errors

Each layer gives errors at its own level.
An error from a lower layer does not leak to the layers above.

- The domain throws an InvalidInputException when input breaks a validation rule.
- The data layer turns an error of Drogon into a `std::runtime_error`.
  So no Drogon type comes above the data layer.
- `rest` turns the errors into an HTTP status code:

| Error | Status code |
| --- | --- |
| The JSON message is invalid | 400 |
| The request has no login | 401 |
| The user does not have a role for the operation (C1) | 403 |
| The course unit or the part does not exist | 404 |
| CourseUnitRepository.changeField returns false (K8) | 409 |
| An InvalidInputException, with the message in the answer | 422 |
| Any other error | 500 |

## Working at the same time

Several developers change the same course unit at the same time.
A change is about one field, and the data layer refuses it when someone else has already changed
that field (K8).

## Principles

The [patterns](05-building-blocks.md#patterns-per-layer) give the structure.
These principles decide which class gets a task.
The first six are GRASP patterns of Larman, the next five are the SOLID principles.

| Principle | Where | Why | Requirement |
| --- | --- | --- | --- |
| Information Expert | Assessment checks its own weeks, DocumentTemplate makes the content (S1, K5) | The rule is next to the data, so it is in one place | Correctness |
| Creator | Programme makes a course unit, Planning a lesson or assessment (K7) | The owner checks the rules before the new part exists | Correctness |
| Controller | A handler per use case (K1) | The user interface and a later connection call the same operations | A later connection |
| Polymorphism | `CourseUnitPart.reuseIn` and `Copyable.copyTo` (K6) | The handler has no choice per kind of part | Extensible |
| Pure Fabrication | Rubric and Planning (K9) | CourseUnit keeps one task | Correctness |
| Low Coupling, High Cohesion | DocumentTemplate makes the content, DocumentConverter the file (K5) | Each of the two can change without the other | Separation of content and form |
| Single Responsibility Principle | SharePartHandler, apart from the other handlers (K1) | Another actor uses it, so it changes for another reason | Share parts |
| Open/Closed Principle | ConsistencyRule (K4) | A new rule is a new class and one line in `main` | Extensible |
| Liskov Substitution Principle | Only Lesson and Assessment are Copyable (K6) | No kind of part has an operation that always fails | Correctness |
| Interface Segregation Principle | Copyable, apart from CourseUnitPart (K6) | A class has only the operations that it can perform | Correctness |
| Dependency Inversion Principle | The interfaces of the repositories are in the domain (K2) | The domain does not depend on the database | Replaceability |
| Don't Repeat Yourself | `validation.hpp` and `findCourseUnit.hpp` | A check that several classes need is in one place | Correctness |
