# Risks and technical debt

This chapter checks if the design is consistent with the requirements, and lists the risks that the
design takes on purpose.

## Consistency with the requirements

The check goes in two directions, like the
[validation of the domain model](08-concepts.md#validation).
Each use case, business rule and requirement has a class and an operation.
Each class and operation serves a use case, rule or requirement.

### What is correct

- Each use case has a handler, see the [traceability](05-building-blocks.md#traceability).
- Each business rule has a class that checks it.
  Eight rules are also in a sequence diagram.
- Each system operation from the SSDs is an operation of a handler, with the same name and
  parameters.
- Each sequence diagram uses only operations and associations from the class diagram, with getters
  and constructors as the exception.
- Handlers and repositories serve the system operations.
  Violation and Coverage serve UC05 and UC08.
  The data layer refuses conflicting field changes through PostgreSQL (K8).
- Each exceptional flow of the use cases that are worked out gives an InvalidInputException.

### Inconsistencies

C2 is solved in this version.
Of C1, the login is built (A7), and the check of the role follows with the use cases.

#### C1 The design has no user or role

Problem: each use case needs a logged-in user, and ICDE handles the login itself.
Course developer and programme coordinator are separate roles.
UC08 and UC09 are only for the programme coordinator, UC10 only for the functional administrator.
The design has no user or role.

Alternative: each system operation gets the user as a parameter.
Then a client can pretend to be another user.

Improvement: Pocket ID and OAuth2 Proxy handle the login, in front of the web server (A7).
The proxy passes on the user and their groups in headers, which a client cannot forge.
The remote facade reads the user from those headers and checks the role.
A group in Pocket ID is a role.
Use cases of different actors share no handler (K1), so that is one check per handler.

#### C2 A copy can fall outside the duration

Problem: UC07 flow 3A includes a copy, but the use case had no flow for a copy that breaks BR11 or
BR14.
A lesson in week 8 does not fit in a course unit of 7 weeks.
The design then throws an InvalidInputException (SD copyPart).

Alternative: the copy gets the last week of the own course unit.
Then the system changes data without the developer knowing.

Improvement: UC07 gets flow 3A2A, which reports the invalid week.

## Risks

| Risk | Consequence | Measure |
| --- | --- | --- |
| An endpoint calls a repository after all, or sends SQL | The layers get mixed up | A review checks the two rules that the build does not see (A5) |
| Production and development share one server and one doco-cd | A mistake on `develop` can affect production | Accepted for a prototype |
