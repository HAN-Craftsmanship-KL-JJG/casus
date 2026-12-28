# Quality requirements

This chapter links the requirements from the case to the design, and works out the
[quality goals](01-introduction-and-goals.md#quality-goals) in scenarios.

## Requirements from the case

The [traceability](05-building-blocks.md#traceability) links the use cases and business rules to
the design.
This table does the same for the requirements from the case and the wishes of the client.

| Requirement | Design | Status |
| --- | --- | --- |
| Working together without version conflicts | Field value check in PostgreSQL (K8) | Designed |
| Separation of content and form | DocumentTemplate, DocumentConverter (K5), UC10 | Designed |
| Document as PDF or Word, whole or in parts | FileType, parts (UC06), A2 | Designed |
| Outcome unit description and assessment plan | DocumentKind, see below | Designed |
| Data validation of a course unit | Validation in the domain classes (S1), UC05 | Designed |
| Detect inconsistencies | ConsistencyRule and five rules (K4) | Designed |
| Lessons match assessments | CriterionHasLessonRule, CriterionAssessedRule | Designed |
| More than 3 assessments in one week | AssessmentLoadRule (BR5), also in UC11 | Designed |
| Share parts within HBO-ICT | CourseUnitPart.share, CourseUnitPart.reuseIn (K6) | Designed |
| Overview of the coverage | Programme.determineCoverage, Coverage.merge | Designed |
| Extensible | A new rule is a new class, a new template is data | Designed |
| Login by ICDE itself | Pocket ID and OAuth2 Proxy (A7), a role per system operation (C1) | Built |
| Iterative Grading | None, ICDE records no grades | Outside the prototype |
| Connection with Brightspace, Osiris | None, the prototype has no connection | Outside the prototype |

The assessment plan as a table and as an overview per week are two document templates of the kind
ASSESSMENT_PLAN.
A later connection calls the same system operations as the user interface.

## Quality scenarios

The requirements in the table above cover extensibility and working together.
These scenarios cover the other qualities.

| Quality | Scenario | How the design achieves it |
| --- | --- | --- |
| Correctness | A developer has a course unit checked | Each rule is its own class, tested separately without a database (K4, A1) |
| Replaceability | The team replaces PostgreSQL or the data format | Only the data layer or `rest` changes (A4) |
| Availability | A document template hangs | Only the document server hangs, the other use cases keep working (A2) |
