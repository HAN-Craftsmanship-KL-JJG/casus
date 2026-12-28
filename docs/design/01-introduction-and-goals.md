# Introduction and goals

This design document describes the requirements and the design of ICDE (Integrated Course Design
Environment).
ICDE stores the data of a course unit, checks it for consistency and generates documents from it.
It is the basis for building the prototype in block 2, and is meant for reviewers and teachers.

## Structure

The document follows the twelve sections of arc42: chapter 1 is section 1, and so on.
The last column names the criterion of the rubric that the chapter belongs to.

| Chapter | Contents | Criterion |
| --- | --- | --- |
| [Introduction and goals](01-introduction-and-goals.md#introduction-and-goals) | Quality goals, 11 use cases, BR1-BR14 | B_Casus1-1 |
| [Constraints](02-constraints.md#constraints) | What is fixed before the design starts | |
| [Context and scope](03-context-and-scope.md#context-and-scope) | What ICDE does, context diagram, actors | B_Casus1-1 |
| [Solution strategy](04-solution-strategy.md#solution-strategy) | The most important choices in short | B_Casus1-3.2 |
| [Building blocks](05-building-blocks.md#building-blocks) | Module structure, class diagram, traceability | B_Casus1-3.1, B_Casus2-1 |
| [Runtime](06-runtime.md#runtime) | System sequence diagrams and sequence diagrams | B_Casus1-3.1 |
| [Deployment](07-deployment.md#deployment) | Servers and containers | B_Casus2-1 |
| [Concepts](08-concepts.md#concepts) | Domain model, API, errors, working at the same time | B_Casus1-2 |
| [Design choices](09-design-choices.md#design-choices) | Choices with alternatives | B_Casus1-3.2 |
| [Quality requirements](10-quality-requirements.md#quality-requirements) | Requirements from the case, quality scenarios | B_Casus1-3.1 |
| [Risks and technical debt](11-risks.md#risks-and-technical-debt) | Consistency with the requirements, risks | B_Casus1-4 |
| [Glossary](12-glossary.md#glossary) | Terms, their Dutch names and abbreviations | |

The source of each diagram is a PlantUML file in `docs/design/diagrams/`, with the same name as the
image.

## Quality goals

| Priority | Goal | Reason |
| --- | --- | --- |
| 1 | Correct consistency check | The client gives this function the highest priority |
| 2 | Extensible with rules and document formats | ICDE must be usable in the whole HAN |
| 3 | Working together without version conflicts | Several developers work on the same course unit |

The chapter [Quality requirements](10-quality-requirements.md#quality-requirements) works these
goals out.

## Stakeholders

The stakeholders and their goals are in [Actors](03-context-and-scope.md#actors).

## Use cases

This section derives the use cases from the actors and the scope in
[Context and scope](03-context-and-scope.md#context-and-scope), and explains the choices.

### Use case diagram

![Use case diagram of ICDE](diagrams/use-case-diagram.svg)

### Overview of the use cases

We found the use cases from the goals of each primary actor.
Each use case is an elementary business process: one person does it in one place at one time, and
the data is consistent afterwards.

| ID | Use case | Primary actor | CRUD | Priority |
| --- | --- | --- | --- | --- |
| UC01 | Manage course unit | Course developer | yes | high |
| UC02 | Manage learning outcomes | Course developer | yes | high |
| UC03 | Manage assessment criteria | Course developer | yes | high |
| UC04 | Manage lesson plan | Course developer | yes | high |
| UC05 | Check consistency of course unit | Course developer, guest | no | highest |
| UC06 | Generate document | Course developer, guest | no | high |
| UC07 | Reuse shared part | Course developer | no | medium |
| UC08 | View coverage overview | Programme coordinator, guest | no | high |
| UC09 | Share course unit part | Programme coordinator | no | medium |
| UC10 | Manage document template | Functional administrator | yes | medium |
| UC11 | Manage assessment plan | Course developer | yes | high |

The goal of each use case:

- UC01: create, view, change and remove a course unit.
- UC02: record the learning outcomes of a course unit, per outcome unit.
- UC03: record the rubric of a course unit: dimensions, criteria and levels.
- UC04: record lessons, with the assessment criteria that each lesson contributes to.
- UC05: the system reports inconsistencies, such as a criterion without a lesson.
- UC06: the system uses a template to make a document from the data of a course unit.
- UC07: a developer includes a shared part in their own course unit.
- UC08: the system shows for each learning outcome of a programme how many criteria, assessments
  and lessons contribute to it.
- UC09: make a part of a course unit available to other course units within HBO-ICT.
- UC10: record templates, separate from the content.
  A template sets which parts a document shows, in which order and with which layout.
- UC11: record assessments, with their start week, deadline week and the criteria they assess.
  The system warns about more than 3 assessments in one week.

### Choices

#### Stereotype «CRUD»

Managing an item is one use case with «CRUD»: add, view, change and remove.
See [CRUD use cases](01-introduction-and-goals.md#crud-use-cases).

#### No «include» or «extend»

They add no value in this diagram.

#### No use case Log in

Logging in has no value of its own for the user, so it is not an elementary business process.
A logged-in user with the role of the primary actor is a precondition of each use case.

#### No use case for working together

Working together without version conflicts is a property of each use case that changes data, not a
goal of an actor.
It is a non-functional requirement, see
[What ICDE does](03-context-and-scope.md#what-icde-does).

#### Priority

UC05 is highest, because the client puts data validation first.
The rest of the core of the case is high: recording data and generating documents.
Sharing, reuse and managing templates are medium.

## Use case descriptions

This section works out the use cases that contain logic, and defines the business rules BR1 to
BR14.

### Approach of the descriptions

The use cases follow the fully dressed template.
The main success scenario has two columns, with continuous step numbers.
An extension has the name of the step where it starts (3A), with the condition in square brackets.
Without "Go to step N" or "End of use case", the main success scenario continues.

UC05, UC06, UC07 and UC08 are fully dressed.
Of the CRUD use cases, only adding is worked out, for UC04 and UC11, because the system checks a
consistency rule there.

### Business rules

The consistency rules check the relations between the parts of a course unit.

![Relations that the consistency rules check](diagrams/business-rules.svg)

Consistency rules:

- BR1: Each learning outcome of a course unit is tested by at least one assessment criterion.
- BR2: Each lesson contributes to at least one assessment criterion.
- BR3: Each assessment criterion has at least one lesson that contributes to it.
- BR4: Each assessment criterion is assessed in at least one assessment.
- BR5: No teaching week has more than 3 assessments of the course unit running at the same time.
  An assessment runs from its start week up to and including its deadline week.

BR3 and BR4 together check that lessons and assessments match for 100%.

Rules for shared parts:

- BR6: A course unit that reuses a shared part always shows its current version.
- BR7: Only developers of the course unit of origin can change a shared part.

Validation rules:

- BR8: A course unit has a unique code, a name and a duration of at least one teaching week.
  It belongs to one programme and has at least one outcome unit, each with a name and credits.
- BR9: A learning outcome has a description and a number that is unique within the course unit.
  It belongs to one outcome unit of the course unit.
- BR10: An assessment criterion belongs to one dimension of the same course unit.
- BR11: A lesson has a name and a teaching week within the duration of the course unit.
  It contributes only to assessment criteria of the same course unit, own or reused.
- BR12: A document template has a unique name and is for one kind of document.
- BR13: A part that another course unit reuses cannot be removed.
- BR14: An assessment has a name, and a start week and deadline week within the duration of the
  course unit.
  The start week is not after the deadline week.
  It assesses only assessment criteria of the same course unit, own or reused.

### UC05 Check consistency of course unit

- Primary actor: Course developer or guest.
- Stakeholders and interests:
  - Course developer: wants to see mistakes in the design early, without counting by hand.
  - Guest: wants to judge the quality of a course unit without changing it.
  - Student: wants the lessons to prepare for each assessment criterion.
- Cross references: BR1 to BR5.
- Brief description: The system checks a course unit against the consistency rules and shows each
  violation.
- Preconditions: The course unit exists.
- Postconditions on success: The system has shown each violation of BR1 to BR5.
  The data of the course unit has not changed.
- Postconditions on failure: The data of the course unit has not changed.

Main success scenario:

| Actor action | System responsibility |
| --- | --- |
| 1. The developer chooses a course unit and asks for a consistency check. | |
| | 2. The system applies BR1 to BR5 to the data of the course unit. |
| | 3. The system shows for each rule the parts that break the rule. |

Alternate flows:

- 3A. [The course unit breaks no rule]
  - 3A1. The system reports that the course unit is consistent.

Exceptional flows:

- 2A. [The course unit has no learning outcomes]
  - 2A1. The system reports that the course unit has no learning outcomes.
  - 2A2. End of use case.

### UC06 Generate document

- Primary actor: Course developer or guest.
- Stakeholders and interests:
  - Course developer: wants a document without typing the data again.
  - Guest: wants to read the course unit outside ICDE.
  - Functional administrator: wants to change the template without touching the content.
- Cross references: BR12, UC10 provides the templates.
- Brief description: The system uses a template to make a PDF or Word document from the chosen data
  of a course unit.
  The kinds of documents are the course unit description, the outcome unit description, the
  assessment plan and the assessment form.
- Preconditions: The course unit exists.
  There is at least one document template.
- Postconditions on success: There is a PDF or Word document that shows the chosen parts of the
  course unit according to the chosen template.
- Postconditions on failure: No document has been made.

Main success scenario:

| Actor action | System responsibility |
| --- | --- |
| 1. The developer chooses a course unit and indicates that they want to make a document. | |
| | 2. The system shows the document templates, per kind of document. |
| 3. The developer chooses a template, the parts (all or a selection) and PDF or Word. | |
| | 4. The system checks that the course unit has the data of the chosen parts. |
| | 5. The system makes the document and gives it to the developer. |

Alternate flows:

- 3A. [The developer chooses no parts]
  - 3A1. The system takes all parts of the template.

Exceptional flows:

- 4A. [The course unit misses data of the chosen parts]
  - 4A1. The system shows which data is missing.
  - 4A2. End of use case.

### UC07 Reuse shared part

- Primary actor: Course developer.
- Stakeholders and interests:
  - Course developer: wants to use an existing part instead of writing it again.
  - Programme coordinator: wants improvements to a shared part to reach each course unit that
    reuses it.
- Cross references: BR6, BR7, BR9, BR11, BR13, BR14, UC09 makes a part shared.
- Brief description: The developer includes a shared part in their own course unit, as a reference
  or as a copy.
  Only a lesson or assessment can be copied.
  A learning outcome or rubric stays a reference, so each course unit uses the same version.
- Preconditions: There is at least one shared part.
- Postconditions on success: The course unit contains the chosen part, as a reference or as a copy.
  After flow 1A, the course unit no longer contains the reused part.
- Postconditions on failure: The course unit has not changed.

Main success scenario:

| Actor action | System responsibility |
| --- | --- |
| 1. The developer chooses a course unit and indicates that they want to include a shared part. | |
| | 2. The system shows the shared parts that the course unit does not contain yet. |
| 3. The developer chooses a part and confirms. | |
| | 4. The system includes a reference to the part in the course unit [BR6]. |

Alternate flows:

- 1A. [The developer wants to remove a reused part from the course unit]
  - 1A1. The developer chooses the reused part and confirms.
  - 1A2. The system removes the reference.
    The part stays in its own course unit.
  - 1A3. End of use case.
- 3A. [The developer wants to adapt a lesson or assessment to their own course unit]
  - 3A1. The developer chooses a copy.
  - 3A2. The system includes a copy, which no longer depends on the original.
    The copy has no links to criteria, because those belong to the other course unit [BR11, BR14].
  - 3A3. End of use case.

Exceptional flows:

- 1A2A. [Another part of the course unit needs the reused part]
  - 1A2A1. The system reports which part needs it, and keeps the reference.
  - 1A2A2. End of use case.
- 3A2A. [The week of the copy is outside the duration of the own course unit]
  - 3A2A1. The system reports which week is invalid and includes no copy [BR11, BR14].
  - 3A2A2. Go to step 2.
- 4A. [The original has been removed since step 2]
  - 4A1. The system reports that the part no longer exists.
  - 4A2. Go to step 2.
- 4B. [The part breaks a validation rule of the own course unit]
  - 4B1. The system reports the problem and includes no reference [BR9, BR11, BR14].
  - 4B2. Go to step 2.

### UC08 View coverage overview

- Primary actor: Programme coordinator or guest.
- Stakeholders and interests:
  - Programme coordinator: wants to see if the programme covers each learning outcome well enough.
  - Guest: wants to see the gaps in the programme without changing it.
  - Course developer: wants to know which learning outcomes need more teaching.
- Cross references: BR1, BR3, BR4.
- Brief description: The system shows for each learning outcome of a programme how many criteria,
  assessments and lessons contribute to it, and marks the gaps.
- Preconditions: The programme has at least one course unit.
- Postconditions on success: The system has shown the number of criteria, assessments and lessons
  for each learning outcome.
  Each learning outcome for which one of these numbers is 0 has a mark.
- Postconditions on failure: The system has shown no overview.

Main success scenario:

| Actor action | System responsibility |
| --- | --- |
| 1. The coordinator chooses a programme and asks for the coverage overview. | |
| | 2. The system collects the learning outcomes of all course units of the programme. |
| | 3. The system counts the criteria, assessments and lessons for each learning outcome. |
| | 4. The system shows the numbers and marks each learning outcome that has a 0. |

Alternate flows:

- 4A. [No number is 0]
  - 4A1. The system reports that the programme covers all learning outcomes.

Exceptional flows:

- 2A. [No course unit of the programme has learning outcomes]
  - 2A1. The system reports that there are no learning outcomes to show.
  - 2A2. End of use case.

### CRUD use cases

Each «CRUD» use case consists of add, view, change and remove.
The step "The system checks that the data is valid" uses these rules:

| Use case | Item | Validation rules |
| --- | --- | --- |
| UC01 Manage course unit | Course unit with outcome units | BR8, BR13 when removing |
| UC02 Manage learning outcomes | Learning outcome | BR9, BR13 when removing |
| UC03 Manage assessment criteria | Assessment criterion | BR10, BR13 when removing |
| UC04 Manage lesson plan | Lesson | BR11, then check BR2, BR13 when removing |
| UC10 Manage document template | Document template | BR12 |
| UC11 Manage assessment plan | Assessment | BR14, then check BR5, BR13 when removing |

For UC04 and UC11 the system checks a consistency rule after saving.
Changing does the same check as adding.

#### UC04 Add lesson

- Primary actor: Course developer.
- Cross references: BR2, BR11, UC03 provides the assessment criteria.
- Preconditions: The course unit exists.
- Postconditions on success: The course unit has a new lesson that meets BR11.
- Postconditions on failure: The lesson plan of the course unit has not changed.

Main success scenario:

| Actor action | System responsibility |
| --- | --- |
| 1. The developer indicates that they want to add a lesson to a course unit. | |
| | 2. The system shows the input fields and the criteria of the course unit. |
| 3. The developer enters name, teaching week and description, chooses criteria and confirms. | |
| | 4. The system checks that the data is valid [BR11]. |
| | 5. The system saves the lesson. |
| | 6. The system checks that the lesson contributes to a criterion [BR2]. |

Alternate flows:

- 6A. [The lesson contributes to no criterion]
  - 6A1. The system warns that the lesson breaks BR2.

Exceptional flows:

- 4A. [The data is not valid]
  - 4A1. The system reports which data is wrong.
  - 4A2. Go to step 2.

#### UC11 Add assessment

- Primary actor: Course developer.
- Cross references: BR5, BR14, UC03 provides the assessment criteria.
- Preconditions: The course unit exists.
- Postconditions on success: The course unit has a new assessment that meets BR14.
  If the assessment plan breaks BR5, the system has given a warning.
- Postconditions on failure: The assessment plan of the course unit has not changed.

Main success scenario:

| Actor action | System responsibility |
| --- | --- |
| 1. The developer indicates that they want to add an assessment to a course unit. | |
| | 2. The system shows the input fields and the criteria of the course unit. |
| 3. The developer enters name, kind, start and deadline week, chooses criteria and confirms. | |
| | 4. The system checks that the data is valid [BR14]. |
| | 5. The system saves the assessment. |
| | 6. The system counts the running assessments in each week of the assessment [BR5]. |

Alternate flows:

- 6A. [One week has more than 3 running assessments]
  - 6A1. The system warns and shows those weeks with their assessments.

Exceptional flows:

- 4A. [The data is not valid]
  - 4A1. The system reports which data is wrong.
  - 4A2. Go to step 2.

### UC09 Share course unit part (brief format)

The programme coordinator chooses a part of a course unit, such as a learning outcome or a rubric.
The system makes the part visible to the other course units within HBO-ICT.
A developer can then reuse it with UC07.
