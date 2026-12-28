// Pattern: Service Stub, its example data.
// The example data of the stub. A reload of the page resets it.
// Learning outcome 2 has no criteria on purpose: the coverage screen needs a gap to show.
import type { CourseUnit, DocumentTemplate } from "../api/types";

export const programmes = [{ name: "HBO-ICT" }];

const own = { shared: false, reused: false };
const levels = [
  { score: 10, description: "Complete, with a reason for every choice." },
  { score: 6, description: "Complete, with small mistakes." },
  { score: 1, description: "Incomplete." },
];

export const courseUnits: CourseUnit[] = [
  {
    code: "OOSE-DT",
    name: "Object Oriented Software Engineering",
    credits: 30,
    numberOfWeeks: 18,
    outcomeUnits: [
      { name: "Software Analysis & Design", credits: 15 },
      { name: "Distributed Application Development", credits: 15 },
    ],
    learningOutcomes: [
      {
        ...own,
        id: "0b6c1c0e-6a53-4a3c-9d8e-1f0a5b7c2d01",
        number: 1,
        description: "The student designs an application with UML.",
        outcomeUnitName: "Software Analysis & Design",
      },
      {
        ...own,
        id: "0b6c1c0e-6a53-4a3c-9d8e-1f0a5b7c2d02",
        number: 2,
        description: "The student builds a distributed application.",
        outcomeUnitName: "Distributed Application Development",
      },
    ],
    dimensions: [
      {
        ...own,
        id: "0b6c1c0e-6a53-4a3c-9d8e-1f0a5b7c2d03",
        name: "Design",
        criteria: [
          {
            code: "SAD-1",
            name: "Class diagram",
            weight: 60,
            minimumScore: 4,
            explanation: "The diagram follows the UML notation.",
            levels,
            learningOutcomeNumbers: [1],
          },
          {
            code: "SAD-2",
            name: "Design choices",
            weight: 40,
            minimumScore: 4,
            explanation: "Every choice names the alternatives.",
            levels,
            learningOutcomeNumbers: [1],
          },
        ],
      },
    ],
    lessons: [
      {
        ...own,
        id: "0b6c1c0e-6a53-4a3c-9d8e-1f0a5b7c2d04",
        name: "Class diagrams",
        week: 2,
        description: "From domain model to design.",
        criterionCodes: ["SAD-1"],
      },
      {
        ...own,
        id: "0b6c1c0e-6a53-4a3c-9d8e-1f0a5b7c2d05",
        name: "Refactoring",
        week: 5,
        description: "Improve code without a change in behaviour.",
        criterionCodes: [],
      },
    ],
    assessments: [
      {
        ...own,
        id: "0b6c1c0e-6a53-4a3c-9d8e-1f0a5b7c2d06",
        name: "Case",
        kind: "ASSIGNMENT",
        startWeek: 2,
        deadlineWeek: 9,
        criterionCodes: ["SAD-1", "SAD-2"],
      },
    ],
  },
  {
    code: "DB-1",
    name: "Databases",
    credits: 5,
    numberOfWeeks: 8,
    outcomeUnits: [{ name: "Databases", credits: 5 }],
    learningOutcomes: [
      {
        shared: true,
        reused: false,
        id: "0b6c1c0e-6a53-4a3c-9d8e-1f0a5b7c2d07",
        number: 10,
        description: "The student designs a relational database.",
        outcomeUnitName: "Databases",
      },
    ],
    dimensions: [],
    lessons: [
      {
        shared: true,
        reused: false,
        id: "0b6c1c0e-6a53-4a3c-9d8e-1f0a5b7c2d08",
        name: "Normalisation",
        week: 3,
        description: "From loose data to the third normal form.",
        criterionCodes: [],
      },
    ],
    assessments: [],
  },
];

export const templates: DocumentTemplate[] = [
  {
    name: "Course unit description",
    documentKind: "COURSE_UNIT_DESCRIPTION",
    parts: ["learning outcomes", "rubric", "assessments", "lessons"],
    layout: "#set text(size: 11pt)",
  },
  {
    name: "Assessments per week",
    documentKind: "ASSESSMENT_PLAN",
    parts: ["assessments"],
    layout: "#set page(flipped: true)",
  },
];
