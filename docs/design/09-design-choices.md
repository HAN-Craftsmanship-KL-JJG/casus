# Design choices

This chapter contains all design choices, the architecture decisions of arc42.
Each choice names the problem, the alternatives with their disadvantage, and the choice.
The code of a choice shows the subject: D for the domain model, A for the architecture, K for the
class diagram and S for the sequence diagrams.

## Choices for the domain model

### D1 Minimum 0 for the consistency rules

Problem: BR1 to BR4 say "at least one".
Which multiplicity do those associations get?

Alternative: 1..*, as the rules say.
Then ICDE cannot store a course unit with an inconsistency, and UC05 cannot report it.

Choice: 0..*.
A developer first records a lesson and links the criteria later.
UC04 then warns, but does save the lesson (flow 6A).

### D2 Generalisation CourseUnitPart

Problem: UC09 shares "a part, such as a learning outcome or a rubric".
LearningOutcome, Dimension, Lesson and Assessment can all be shared.
How does the model show that?

Alternative: a separate association reuses for each kind of part.
Those are four lines that say the same.

Choice: an abstract concept CourseUnitPart with four specialisations.
The generalisation shows that sharing (UC09) and reusing (UC07) work the same for all four.
A shared dimension takes its criteria and levels along.
A copy (UC07, flow 3A) is a new part of the own course unit, not reuse.

### D3 No concept Profile

Problem: the case mentions sharing "between programmes and profiles".

Alternative: a concept Profile, as a specialisation within a programme.
The HAN does not have such profiles, and Programme already covers this.

Choice: no concept Profile.
ICDE shares only within HBO-ICT, so a part is shared or not.
The attribute shared records that, and a shared part is visible to each other course unit.

### D4 Lesson and Assessment belong to the CourseUnit, not to an OutcomeUnit

Problem: the [terms](12-glossary.md#terms) say that an outcome unit groups learning outcomes and
the assessments that assess them.
The lesson plan of OOSE-DT also gives an outcome unit for each lesson.

Alternative: a direct association from Lesson and Assessment to OutcomeUnit.
That outcome unit already follows from the criteria: criterion, learning outcome, outcome unit.
So a direct association is double and can contradict.

Choice: Lesson and Assessment belong to the CourseUnit, without a redundant association.

## Choices for the architecture

### A1 Where does the domain logic run?

Problem: the consistency rules, the validation rules and the generation of documents must run
somewhere.
Several users work on the same course unit at the same time.

Alternatives:

- In the user interface, with a server that only stores data.
  Then each rule runs on each client.
  A later connection with Brightspace or Osiris must build the rules again.
- In the database, as stored procedures and constraints.
  A rule such as BR5 (assessments per week) is then hard to write and to test.
  The rules then depend on one database product, and OO patterns such as Strategy cannot be used.

Choice: a separate application and domain layer on the application server.
Each rule is in one place, for all users and later connections.
User interface and database can be replaced without changing the domain (Low Coupling).

### A2 Where is the file made?

Problem: UC06 makes a PDF or Word file from the content of a course unit.
That is heavy work, and it runs the layout that the functional administrator adapts (UC10).

Alternatives:

- In the domain: DocumentTemplate makes the file itself.
  Then the domain depends on the programs that make the file, and is hard to test.
- On the application server, outside the domain.
  A slow or hanging conversion then slows down all other use cases.
  A mistake in a template then runs on the server that can reach all data.

Choice: a separate document server, behind the interface DocumentConverter.

- The application server directs: it knows the rules and the data.
  The document server computes: it gets content and layout, and returns a file.
- The document server stores nothing and cannot reach the database.
  So a mistake in a template affects no data.
- The interface belongs to the domain, the implementation does not, as with the repositories
  (Dependency Inversion Principle).
- The document server can be replaced without changing the domain (Low Coupling).

Consequence: making a file is a call over the network.
If the document server cannot be reached, no document has been made, as the postcondition on failure
of UC06 says.
That is a technical error, not a flow of the use case.

### A3 How does a handler wait for the database?

Problem: Drogon runs a query on its own thread.
A handler asks a repository for data and needs the answer to continue.
The application and the domain may not use Drogon types, so they can be tested without a database.

Alternatives:

- A callback: the repository calls a function as soon as the answer is there.
  Then each handler and each test consists of nested functions, and the code is hard to read.
- Coroutines of Drogon: the code reads like normal code, but each repository and handler returns
  `drogon::Task`.
  Then domain and application depend on Drogon, and the build can no longer check the layers.
- A promise type in standard C++: the layers stay free of Drogon.
  But each repository and handler returns that type, and each student must learn it before writing a
  handler.

Choice: the repository waits for the answer, with `execSqlSync` of Drogon.
A repository returns normal C++ types, such as `std::vector<Programme>`.
A unit test replaces the repository with a version in memory.

Consequence: a request keeps a thread of the web server busy until the database answers.
With the number of users of ICDE that is no problem.
If it becomes one, the rest layer runs the handler on its own thread.
Handlers and repositories then stay the same.

### A4 Modules per layer or per function?

Problem: the code of the application server must go into modules.
The build must be able to check the communication rules.

Alternatives:

- A module per function, with the endpoint, the handler and the repository of one use case.
  All use cases use CourseUnit and its parts.
  Each module then depends on a shared module with the domain, and inside a module an endpoint can
  still send SQL.
- One module, with a folder per layer as an agreement.
  The build then sees no forbidden include, and only a review finds a mistake.

Choice: a module per layer, as its own CMake library.
Each library may use only the layers of the
[communication rules](05-building-blocks.md#communication-rules).
A forbidden include stops the build.

Consequence: a new use case touches four folders: `rest`, `application`, `domain` and `data`.

### A5 What does a handler return to the rest layer?

Problem: an endpoint needs the data of the handler to make JSON.

Alternatives:

- A Data Transfer Object per result, in the application layer.
  Then `rest` knows only the application layer.
  But each system operation gets an extra class with the same fields as a domain class, and a
  change in the domain touches two classes.
- JSON in the handler.
  Then the application layer depends on JsonCpp, and each test of a handler reads JSON.

Choice: the handler returns domain objects, and `rest` turns them into JSON.
`rest` only reads the domain objects.

Consequence: `rest` sees the headers of the domain.
So the build cannot prevent an endpoint from calling a repository.
A review checks that.

### A6 What are the names of the endpoints of the API?

Problem: the paths and JSON fields of the REST API need names.
The case uses Dutch terms.
The domain model, the class diagram and the code use English names.

Alternatives:

- Dutch names, such as `/api/onderwijseenheden`.
  Then `rest` translates each name, and the same thing has another name in the API than in the
  design.
- A path per system operation, such as `POST /api/course-units/{code}/check`.
  Then the handler is easy to find, but the API is RPC and not REST.
  The HTTP method then has no meaning any more.

Choice: English names from the class diagram, and paths that name a thing, according to the
[API conventions](08-concepts.md#api-conventions).
One name holds in the domain model, the code and the API.
The [Glossary](12-glossary.md#dutch-terms) links each name to the Dutch term of the case.
The OpenAPI contract links each path to its system operation, so the handler is still easy to find.

### A7 Who handles the login?

Problem: each use case needs a logged-in user, and ICDE is open on the internet.
The application server must know who makes a request, without a client being able to forge that.

Alternatives:

- Own accounts with passwords in the database.
  Then ICDE stores passwords, and the team builds hashing, recovery and blocking itself.
- The user interface logs in at Pocket ID and sends a token with each call.
  Then the token is in the browser, where a script can read it.
  RFC 10017 advises against this for a business application.
- The application server itself logs in at Pocket ID and keeps a session.
  Then the team writes its own security code in C++.

Choice: Pocket ID and OAuth2 Proxy handle the login, in front of the web server.

- Pocket ID stores the accounts, and users log in with a passkey.
- The proxy asks OAuth2 Proxy at each request if the user is logged in.
  Then the proxy passes on the user and their groups in headers.
- The rest layer reads the user from those headers, and checks the role per system operation (C1).
  Application and domain get a normal value, without Drogon (A1).
- ICDE contains no login code, and the token does not reach the browser.

Consequence: the application server trusts the headers.
That is safe, because only the web server can reach it and the proxy removes the headers of the
browser.
A later connection with SURFconext replaces only Pocket ID in the settings of OAuth2 Proxy.

### A8 How does the database store the four kinds of part?

Problem: LearningOutcome, Dimension, Lesson and Assessment are all a CourseUnitPart (D2).
A relational database has no generalisation.
A course unit can reuse each kind, so one reference must be able to point to all four.

Alternatives:

- One table for all kinds (Single Table Inheritance).
  Then most columns are empty in each row, and the database cannot require a value for the week of
  a lesson.
- A table per kind, without a common table (Concrete Table Inheritance).
  Then `reused_part` needs four foreign keys, of which three are empty.

Choice: a table `part` with the common columns, and a table per kind with the same key (Class Table
Inheritance).

- `reused_part` has one foreign key, to `part`.
- Each kind has only its own columns, and those can be required.
- A new kind of part is a new table, without a change to the existing tables.

Consequence: a part is in two tables.
The repository stores both rows in one statement, and reading a part needs a join.
The [Database design](08-concepts.md#database-design) shows the tables.

### A9 Where are the generated documents stored?

Problem: UC06 makes a PDF or Word file.
Must ICDE keep that file?

Alternatives:

- In the database, in a column of the type `bytea`.
  Then the file and the data are in one backup and one transaction.
  But the database grows with each document, and a stored file is out of date after the next change.
- On the file system, with the path in the database.
  Then the database stays small.
  But the files need their own backup, and a file and its row can contradict each other.

Choice: ICDE does not store generated documents.
It makes the file again for each request and sends it to the user.

- A document always shows the current data of the course unit.
- All data is in PostgreSQL, so there is one backup and nothing to clean up.
- The layout of a template is text, so it fits in a normal column of `document_template`.

Consequences:

- ICDE cannot show an earlier version of a document.
  A user who needs one keeps the file.
- No document refers to its template, so a functional administrator can remove a template (UC10).

## Choices for the class diagram

### K1 A handler per use case

Problem: ICDE has 11 use cases with more than 30 system operations together.
Which class receives them (GRASP Controller)?

Alternatives:

- One facade controller ICDE.
  All operations are then in one class, with low cohesion (bloated controller).
- A separate handler for each of the 11 use cases.
  Four handlers then do the same: get a course unit, add a part and save the course unit.

Choice: a use case controller per use case, with the suffix Handler.
CRUD use cases of the same actor on the same data share a handler, up to about 10 system
operations.

- UC01 and UC02 share ManageCourseUnitHandler.
- UC04 and UC11 share ManagePlanningHandler.
- UC03 has enough operations for its own handler, with dimensions, criteria and levels.

Use cases of different actors change for different reasons, so they share no handler
(Single Responsibility Principle).
The guest is the exception: it has no use case of its own, and shares UC05, UC06 and UC08 with
another actor.
So the check of the role is per system operation and not per handler (C1).

### K2 Repositories find the objects

Problem: a handler gets a code or name and must find the object.
The database runs on its own server.

Alternatives:

- A root object Catalogue, like Store in Larman.
  That loads all programmes for each question.
- Static find operations, such as CourseUnit.find(code).
  Then each domain class knows the database, and is hard to test.

Choice: a repository interface per entry: CourseUnitRepository, ProgrammeRepository and
DocumentTemplateRepository.
The interface belongs to the domain, the implementation to the data layer.
So the domain does not depend on the database (Dependency Inversion Principle).

### K3 The parts of CourseUnit give all data

Problem: the consistency rules, the coverage and the documents need all learning outcomes,
criteria, lessons and assessments of a course unit.
That includes the reused parts.

Alternative: each rule searches the outcome units, dimensions and reuse itself.
Then each rule knows the structure of CourseUnit.

Choice: the class with the list gives the data (Information Expert).
CourseUnit has getLearningOutcomes, Rubric getCriteria, and Planning getLessons and getAssessments.
They return own and reused parts together, so the rest of the system does not see the difference
(information hiding).

### K4 A class per consistency rule

Problem: UC05 applies BR1 to BR5.
The client can add or change rules.

Alternatives:

- An operation per rule in CourseUnit.
  CourseUnit then gets more tasks, and each new rule changes CourseUnit.
- All rules in CheckConsistencyHandler.
  Then domain logic is in the handler, and UC04 and UC11 cannot reuse the rules.

Choice: an interface ConsistencyRule, with a class per rule.

- CheckConsistencyHandler goes through the list of rules and does not know which rules there are.
- A new rule is a new class, without a change to existing code (Open/Closed Principle).
- ManagePlanningHandler reuses LessonContributesRule (BR2) and AssessmentLoadRule (BR5) in step 6
  of UC04 and UC11.
- AssessmentLoadRule has the maximum as an attribute, so another limit needs no new class.

This is the Strategy pattern, with one difference:
the handler runs all rules instead of choosing one.

### K5 DocumentTemplate makes the content of the document

Problem: ICDE separates content and form (UC06).
The functional administrator wants to adapt templates without a programmer (UC10).
The document server makes the file itself (A2).

Alternatives:

- CourseUnit.generate(documentTemplate).
  CourseUnit then knows the layout, and that is not its task (High Cohesion).
- A generator class per kind of document.
  A new kind of document then needs a programmer.
- DocumentTemplate also makes the file.
  Then a domain class calls the document server, and cannot be tested without that server.

Choice: DocumentTemplate makes the content, because it knows its parts (Information Expert).
The interface DocumentConverter makes a file from the content.

- findMissingData performs step 4.
  createContent and DocumentConverter.convert perform step 5 together.
- findMissingData and createContent get the parts that the developer chose in step 3.
  An empty list means all parts of the template (flow 3A).
- createContent returns the content as text, without layout.
- GenerateDocumentHandler gives the content, the layout of the template and the file type to
  convert.
- convert returns the content of a PDF or Word file, so the type is byte[].
- DocumentTemplate knows CourseUnit only as a parameter: a dependency, not an association.

### K6 Reuse: reference or copy

Problem: UC07 includes a shared part in a course unit, as a reference or as a copy.
A reference always shows the current version (BR6).
A copy no longer depends on the original (flow 3A), and is possible only for a lesson or
assessment.
How does a copy get into the course unit?

Alternatives:

- The user interface fills the add screen with the original.
  Flow 3A does not have that step: the system includes the copy itself, without input of the
  developer.
- An abstract operation copyTo on CourseUnitPart.
  It gives an error for LearningOutcome and Dimension, and that breaks the Liskov Substitution
  Principle.
  A copied learning outcome needs an outcome unit and a new number (BR9).
  A copied criterion loses its learning outcomes, while it tests at least one.

Choice: an interface Copyable with the operation copyTo(planning), which Lesson and Assessment each
implement in their own way (Polymorphism).

- Step 2: ReusePartHandler.getSharedParts gets the shared parts that the course unit does not
  contain yet (CourseUnit.contains).
- Step 4: the polymorphic operation CourseUnitPart.reuseIn(courseUnit) adds the original object to
  the list of reused parts of its kind, so the course unit sees each change immediately.
  A learning outcome goes to CourseUnit, a dimension to Rubric, a lesson or assessment to Planning.
  So the handler does not test the kind (Polymorphism).
- Flow 3A: ReusePartHandler.copyPart checks that the part is Copyable, and calls copyTo (S3).
- The copy has no criteria, because those belong to the other course unit.
  UC05 reports that (BR2, BR4), and the developer then links their own criteria.
- Flow 4A: CourseUnitRepository.findSharedPart does not find a removed original, and the handler
  reports that.

### K7 The owner makes a part

Problem: which class makes a new part (GRASP Creator)?

Alternative: the handler makes the part and gives it to the owner.
Then the handler knows the constructors of the domain, and the owner checks its rules only
afterwards.

Choice: the class that contains the part.

| Class | Makes |
| --- | --- |
| Programme | CourseUnit, with the first OutcomeUnit |
| CourseUnit | OutcomeUnit, Rubric and Planning |
| Rubric | Dimension with the first criterion |
| Planning | Lesson and Assessment |
| OutcomeUnit | LearningOutcome |
| Dimension | Criterion |

Consequences:

- Programme.createCourseUnit also gets the data of the first outcome unit, because BR8 requires at
  least one outcome unit.
  So no course unit exists without an outcome unit.
- Rubric.addDimension also gets the data of the first criterion, because a dimension consists of at
  least one criterion (BR10).
- Removing refuses the last one.
  CourseUnit.removeOutcomeUnit refuses the last outcome unit (BR8) and an outcome unit with learning
  outcomes (BR9).
  Dimension.removeCriterion refuses the last criterion (BR10).
- For a lesson or assessment, the handler gets the codes of the criteria, not the criteria
  themselves.
  Rubric.findCriteria finds them in the own and reused dimensions of the course unit.
  Rubric does not find a code of another course unit, and that gives an error.
  So the design enforces BR11 and BR14.
- The private operation Planning.checkWeek checks week, startWeek and deadlineWeek (BR11, BR14).

### K8 Refuse conflicting field changes

Problem: two developers change the same field of the same course unit.
Without a check, the second change can overwrite the first.
Changes to different fields must stay possible.

Alternatives:

- A lock per field.
  It needs a release or an expiry time when someone leaves the application.
- A version number on the whole course unit.
  This also refuses changes to different fields.

Choice: the data layer saves a change only when the field still has the original value.

- The application sends the field, the original value and the new value
  (CourseUnitRepository.changeField).
- The data layer checks and changes in one UPDATE statement.
  The WHERE condition compares with IS NOT DISTINCT FROM, so the comparison also works with NULL.
- PostgreSQL runs each UPDATE statement on the newest version of the row (MVCC).
  So of two changes to the same field at the same time, only the first succeeds.
- If the value differs, changeField returns false.
  The user gets the newest data, and keeps their own input to compare.

Consequence: the check does not see a change that was later turned back to the original value.

### K9 Split CourseUnit into Rubric and Planning

Problem: CourseUnit had 19 operations.
Outcome units, rubric, lesson plan, assessment plan, reuse and coverage were in one class.
Each change in one of those tasks touches CourseUnit (low cohesion).

Alternatives:

- Leave everything in CourseUnit.
  That follows Information Expert, but CourseUnit becomes a god class.
- Separate data and behaviour: CourseUnit keeps the lists, a service class makes and checks the
  parts.
  Then CourseUnit no longer guards its own data (anemic domain model), and the service knows the
  lists of CourseUnit.

Choice: split CourseUnit by task, with the behaviour next to the data.

- Rubric manages the dimensions and finds criteria (BR10).
- Planning manages the lessons and assessments and checks the weeks (BR11, BR14).
- CourseUnit keeps the outcome units and learning outcomes (BR8, BR9) and the coverage.
- Rubric and Planning each have their own remove, contains and findPart, for the own and reused
  parts in their lists (Information Expert).
- CourseUnit.remove, contains and findPart search the learning outcomes of CourseUnit, and then ask
  Rubric and Planning.
  So CourseUnit does not know the lists of Rubric and Planning.
  remove and contains return a boolean in Rubric and Planning.
  So CourseUnit knows if the part was found, without testing the kind.
- CourseUnit makes Rubric and Planning and has exactly one of each (Creator).

Rubric and Planning are Pure Fabrication: the domain model does not have them.
Their names do come from the case: the rubric of a course unit and the assessment plan.
CourseUnit now has 10 operations, Rubric 10 and Planning 10.

Consequence: the domain model has one association reuses to CourseUnitPart.
The design splits it into a list per kind, in the class that manages that kind.
CourseUnitPart.reuseIn chooses the list, so the handler does not test the kind (K6).

### K10 A reference follows the rules of the course unit

Problem: a reused part comes from another course unit.
Its number, weeks or criteria can break a rule of the course unit that reuses it.

Alternatives:

- Allow the reference, and report the problem in UC05.
  Then UC05 needs new consistency rules for something that ICDE can prevent.
- Allow the reference without a message.
  Then the number of a learning outcome no longer points to one learning outcome.

Choice: refuse the reference, with a message that names the problem (UC07, 4B).
The class with the data checks it, when `reuseIn` adds the part (S1).

| Part | Check | Class |
| --- | --- | --- |
| LearningOutcome | The number is free (BR9) | CourseUnit |
| Dimension | The codes of its criteria are free, because a lesson finds a criterion by its code | Rubric |
| Lesson, Assessment | The weeks are within the duration (BR11, BR14) | Planning |
| Lesson, Assessment | The course unit has all its criteria, own or reused (BR11, BR14) | Rubric |

Rubric.requireCriteria compares the criteria themselves and not their codes, because two course
units can use the same code.

Consequences:

- A developer first reuses the dimension, and then the lesson or assessment that uses its criteria.
  A copy has no criteria, so it does not need the dimension (K6).
- ICDE checks at the moment of reuse.
  A reference shows each later change of the original (BR6), and such a change can still break a
  rule.

### K11 Remove a reference

Problem: a developer reuses a part by mistake, or does not need it any more.
The reference also stops the owner from removing the part (BR13).

Alternative: a reference is permanent.
Then one mistake blocks two course units.

Choice: ReusePartHandler.removeReusedPart removes the reference (UC07, 1A).
The part stays in its own course unit.

- The path is the same as for reusing:
  `DELETE /api/course-units/{code}/reused-parts/{partId}`.
- CourseUnit.remove already searches the reused parts, and checks the same rules as for an own part.
  It refuses to remove the only learning outcome of a criterion.
- CourseUnitRepository.removeReusedPart removes the reference, and the links from own parts of the
  course unit to the reused part.
  Those links also go when a developer removes an own part, and UC05 reports what is missing.
- CourseUnit.remove refuses a dimension when a reused lesson or assessment uses its criteria.
  Those links belong to the other course unit (BR7).
  The developer first removes the reference to that lesson or assessment.
  Rubric.getCriteriaOf gives the criteria of the dimension (Information Expert).

### K12 Link criteria one at a time

Problem: the criteria of an existing lesson or assessment can change (UC04, UC11).
A copy even starts without criteria (K6).
changeField changes one value, not a list (K8).

Alternative: one operation replaces the whole list.
Then two developers who each link another criterion get a conflict, and K8 needs a second form for
lists.

Choice: an operation to add one criterion, and an operation to remove one.

- ManagePlanningHandler has addLessonCriterion and removeLessonCriterion, and the same two for an
  assessment.
- The paths are `PUT` and `DELETE` on
  `/api/course-units/{code}/lessons/{partId}/criteria/{criterionCode}`, and the same below
  `/assessments`.
  Repeating a call gives the same result, so two developers do not get in each other's way.
- Rubric.findCriteria finds the criterion, so only an own or reused criterion of the course unit can
  be linked (BR11, BR14).
- Only an own lesson or assessment can change (BR7).
- The handler returns the violations of the part, as when adding.
  Removing the last criterion of a lesson is possible, and gives a violation of BR2.

### K13 The domain checks the maximum of a text and a number

Problem: the database allows at most 50 characters for a code and 255 for a name.
A longer text gives status 500, without a message that helps the user.

Alternative: columns of the type `text`, without a maximum.
Then no check is needed, but a name of any length breaks the screens and the documents.

Choice: the domain checks the length in `domain/validation`, next to `requireNotEmpty`.
A text that is too long gives an InvalidInputException, so status 422 with a message.

The check counts characters and not bytes, as PostgreSQL does.
In UTF-8, a letter such as é takes two bytes.

The largest number is 999999, because the columns for a weight and a score hold no more.
This maximum also applies to other numbers.
Without it, a document per week for a course unit of a billion weeks keeps the server busy.

Consequence: the maximum is in the domain and in the database.
A change of one needs a change of the other.

## Choices for the sequence diagrams

### S1 Check next to the data

Problem: where are the checks for exceptional flows, such as 4A in UC04?

Alternative: the handler checks all input.
Then the handler knows the rules of the domain and becomes a bloated controller.

Choice: the object with the data checks it (Information Expert).
Planning checks the week, Rubric the criteria, Assessment the order of start and deadline week.
The handler checks only if there is something to do, such as 2A in UC05 and UC08.

### S2 Violation knows its parts

Problem: UC04 and UC11 report only violations of the new part (6A).
A rule checks the whole course unit.

Alternatives:

- A second operation `check(courseUnit, part)` on each rule.
  Then each rule has two operations that are almost the same.
- The handler checks BR2 itself.
  Then BR2 is in two places, and it does not work for BR5.

Choice: Violation knows its parts and answers `concerns(part)`.
The handler filters with it, and each rule stays in one place.
A criterion is not a CourseUnitPart, so for BR3 and BR4 Violation also knows `0..1 criterion`.

### S3 Copy through adding

Problem: a copy (UC07, 3A) must go into the list of its kind, and Planning checks the week (BR11,
BR14).

Alternative: Planning or the handler asks for the copy and tests the kind.
Then a switch on the kind replaces the Polymorphism.

Choice: `Copyable.copyTo(planning)`.
A Lesson calls `planning.addLesson`, an Assessment `planning.addAssessment`, without criteria.
So Planning checks the week, as it does when adding.
