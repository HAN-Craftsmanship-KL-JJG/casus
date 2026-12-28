# Glossary

This chapter explains the terms and abbreviations that the design document uses.
The domain model in the chapter Concepts describes the terms from the case further.

## Terms

- A course unit is a module, such as OOSE-DT.
- A course unit consists of one or more units of learning outcomes, in short outcome units.
  OOSE-DT, for example, has the outcome units Software Analysis & Design and Distributed
  Application Development.
- An outcome unit groups learning outcomes and the assessments that assess them.
- An assessment is a test or assignment in the assessment plan.
  It runs from a start week up to and including a deadline week, and assesses assessment criteria.
- A system operation is an operation that an actor calls on ICDE, such as `check`.
- A handler performs the system operations of a use case.

## Dutch terms

The case, the rubric and the client use Dutch terms.
The design and the code use one English name for each of them.

| Dutch term | In the text | In the code |
| --- | --- | --- |
| Opleiding | Programme | `Programme` |
| Onderwijseenheid (OWE) | Course unit | `CourseUnit` |
| Eenheid van leeruitkomsten (EVL) | Outcome unit | `OutcomeUnit` |
| OWE-onderdeel | Course unit part | `CourseUnitPart` |
| Leeruitkomst | Learning outcome | `LearningOutcome` |
| Beoordelingsdimensie | Dimension | `Dimension` |
| Beoordelingscriterium | Assessment criterion, criterion | `Criterion` |
| Niveau | Level | `Level` |
| Les | Lesson | `Lesson` |
| Toetsmoment | Assessment | `Assessment` |
| Toets, opdracht | Test, assignment | `TEST`, `ASSIGNMENT` |
| Lesplanning | Lesson plan | `Planning` |
| Toetsplanning | Assessment plan | `Planning`, `ASSESSMENT_PLAN` |
| Beoordelingsformulier | Assessment form | `ASSESSMENT_FORM` |
| Documentsjabloon | Document template | `DocumentTemplate` |
| Consistentieregel | Consistency rule | `ConsistencyRule` |
| Overtreding | Violation | `Violation` |
| Dekking | Coverage | `Coverage` |
| Onderwijsontwikkelaar | Course developer | `COURSE_DEVELOPER` |
| Opleidingscoördinator | Programme coordinator | `PROGRAMME_COORDINATOR` |
| Functioneel beheerder | Functional administrator | `FUNCTIONAL_ADMINISTRATOR` |
| Gast | Guest | `GUEST` |

## Abbreviations

| Abbreviation | Meaning |
| --- | --- |
| BR | Business rule |
| CRUD | Create, read, update and delete |
| DCD | Design class diagram |
| GRASP | General Responsibility Assignment Software Patterns |
| MVCC | Multi-Version Concurrency Control |
| OER | Onderwijs- en examenregeling, the education and examination regulations |
| PoEAA | Patterns of Enterprise Application Architecture |
| SD | Sequence diagram |
| SSD | System sequence diagram |
| UC | Use case |
