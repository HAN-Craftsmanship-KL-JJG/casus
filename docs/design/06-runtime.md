# Runtime

This chapter shows how the classes work together during a use case, and in this way checks the
class diagram of [level 3](05-building-blocks.md#level-3-classes-of-application-and-domain).

## Approach of the sequence diagrams

The diagrams cover the use cases with logic: UC05 to UC08, and adding for UC04 and UC11.
A system sequence diagram (SSD) per use case gives the system operations.
A sequence diagram (SD) per system operation shows how the handler divides the work.
A system operation that only gets data has no SD.

The actor calls the handler directly, without a user interface.
An exception is a dotted line `InvalidInputException` with the flow from the use case, such as
(2A).
The SDs use getters and constructors (`create`) that the class diagram leaves out.

## System sequence diagrams

UC04 and UC11 have no SSD: step 2 is `getCriteria`, steps 3 to 6 are the add operation.

![SSD UC05 Check consistency of course unit](diagrams/ssd-uc05-check-consistency.svg)

![SSD UC06 Generate document](diagrams/ssd-uc06-generate-document.svg)

![SSD UC07 Reuse shared part](diagrams/ssd-uc07-reuse-part.svg)

![SSD UC08 View coverage overview](diagrams/ssd-uc08-view-coverage.svg)

`getCriteria` gives `rubric.getCriteria()`: the own and reused criteria (BR11, BR14).
`getSharedParts` leaves out the parts for which `courseUnit.contains` gives true.
`getProgrammes` gives `programmes.findAll()`: the programmes that the coordinator chooses from
(step 1).

## Diagrams per use case

### UC04 Adding a lesson

Rubric finds the criteria, and Planning makes the lesson and checks the week (BR11, 4A).
Then LessonContributesRule checks BR2.
The handler returns only the violations of the new lesson (6A, S2).

![SD addLesson](diagrams/sd-uc04-add-lesson.svg)

### UC05 Checking a course unit

The handler knows only the interface ConsistencyRule.
`check(courseUnit)` is a polymorphic message: each rule implements its own check.

![SD check](diagrams/sd-uc05-check.svg)

A polymorphic message gets an SD per implementation (Larman 8.21).
BR1 and BR5 each have their own form.

![SD BR1](diagrams/sd-br1-learning-outcome-tested.svg)

![SD BR5](diagrams/sd-br5-assessment-load.svg)

BR2, BR3 and BR4 have the form of BR1, with another loop and question:

| Rule | Loop over | Question per element |
| --- | --- | --- |
| BR2 LessonContributesRule | `planning.getLessons()` | `lesson.hasCriteria()` |
| BR3 CriterionHasLessonRule | `rubric.getCriteria()` | `lesson.covers(c)`, for each lesson |
| BR4 CriterionAssessedRule | `rubric.getCriteria()` | `a.assesses(c)`, for each assessment |

### UC06 Generating a document

DocumentTemplate first checks that the course unit has the data (4A) and then makes the content.
DocumentConverter makes the file from the content and the layout (K5).

![SD generate](diagrams/sd-uc06-generate.svg)

### UC07 Reusing a shared part

CourseUnitRepository finds only shared parts.
If the original has been removed, 4A follows.
The part itself chooses the list it goes into (`reuseIn`), and that list holds a reference, not a
copy (BR6).
Before that, the course unit checks that the part follows its rules (4B, K10).
The diagram shows a lesson.

![SD reusePart](diagrams/sd-uc07-reuse-part.svg)

A copy (3A) goes through the add operation of Planning (S3).

![SD copyPart](diagrams/sd-uc07-copy-part.svg)

Removing a reference (1A) has no SD, because it goes through CourseUnit.remove, as with an own part
(K11).

### UC08 Viewing the coverage overview

Programme asks each CourseUnit for its coverage.
A reused learning outcome is in more than one course unit, so Programme merges those coverages with
`Coverage.merge`.
The user interface marks each coverage for which `isComplete()` gives false.

![SD getCoverage](diagrams/sd-uc08-get-coverage.svg)

Through Rubric and Planning, CourseUnit knows all learning outcomes, criteria, assessments and
lessons.
That is why CourseUnit determines the coverage and makes the Coverage objects (Information Expert,
Creator).

![SD CourseUnit.determineCoverage](diagrams/sd-course-unit-determine-coverage.svg)

### UC11 Adding an assessment

This follows the pattern of UC04, with BR14 and AssessmentLoadRule (BR5).

![SD addAssessment](diagrams/sd-uc11-add-assessment.svg)
