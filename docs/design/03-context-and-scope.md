# Context and scope

This chapter sets what ICDE does and does not do, who uses it and what goes into the prototype.
The terms are in the [Glossary](12-glossary.md#glossary).

## What ICDE does

ICDE supports the administrative part of developing education.
The prototype does the following:

- It stores the data of a course unit as data, separate from the form.
  This data is learning outcomes, assessment criteria (rubrics), the assessment plan and the lesson
  plan.
  There is no standard format yet: the data is now in the OER and in ISAS.
- It checks the data of a course unit for consistency.
  This has the highest priority.
  Examples: an assessment criterion without a lesson, or a lesson that does not contribute to an
  assessment.
  ICDE checks that the lessons match the assessments for 100%.
- It warns when more than 3 tests or assignments run at the same time in one week.
- It generates documents from the data, such as the course unit description, the outcome unit
  description, the assessment plan (as a table and per week) and the assessment form.
  The user chooses all data or a selection, and PDF or Word.
  A template sets the form, and can be changed without changing the content.
- It lets several developers work on the same course unit at the same time.
  Input goes to the backend in real time.
  If someone changes a field that another user has changed in the meantime, ICDE refuses that
  change and shows the newest value.
  The rest of the course unit stays editable.
- It makes parts of a course unit shareable with other course units within HBO-ICT.
- It handles the login itself, with its own login service (Pocket ID) and a passkey.
  All users see the same data.
  The role of a user decides what they may change.

Later, outside the prototype:

- A connection with SURFconext for the login.
- A connection with Brightspace and Osiris.

Outside ICDE:

- The learning environment: students follow their courses in Brightspace.
- The grade administration: final grades are in Osiris.
- Grading: ICDE records no grades, so also no data for Iterative Grading.
- The content of education: ICDE signals inconsistencies, and the developer decides what changes.

## Context diagram

Primary actors are on the left, supporting actors on the right.
A dotted line is a connection for later, outside the prototype.
In a label with a slash, the first part is what the actor gives, the second part is what ICDE
returns.

![Context diagram of ICDE](diagrams/context-diagram.svg)

## Actors

### Primary actors

A primary actor uses ICDE to reach a goal of their own.
Each primary actor is a role, and one person can have several roles.

- Course developer
  - Goal: design and record a consistent course unit.
  - Records learning outcomes, assessment criteria, the assessment plan and lessons.
  - Receives generated documents and messages about inconsistencies.
- Programme coordinator
  - Goal: make sure that the programme covers all learning outcomes, and reuse parts.
  - Asks for overviews of the coverage of learning outcomes.
  - Shares course unit parts with other course units within HBO-ICT.
- Functional administrator
  - Goal: adapt document formats to the wishes of a programme.
  - Manages templates for course unit descriptions and assessment forms.
- Guest
  - Goal: judge a course unit or the programme, without changing it.
  - Reads all data, checks the consistency, generates documents and views the coverage.
  - Changes no data.

### Supporting actors

A supporting actor gives a service to ICDE or receives data from ICDE.
The prototype has no connection with any of them.

- Brightspace: later receives generated course unit descriptions and publishes them.
- Osiris: the grade administration, which ICDE connects with later.
- HAN login service (SURFconext): later checks the identity of users.

### Offstage stakeholders

An offstage stakeholder does not use ICDE, but has an interest in the result.

- Teacher: grades students with the assessment form that ICDE generates, but records the grades
  somewhere else.
- Student: wants to see clearly how their own grade is made.

## Technical context

The users work in a browser, which talks to ICDE over HTTPS.
[Level 1](05-building-blocks.md#level-1-programs) of the building blocks shows the programs inside
ICDE, and [Deployment](07-deployment.md#deployment) the servers they run on.
