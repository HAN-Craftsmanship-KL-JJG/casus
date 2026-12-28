// Answers the calls to the API inside the browser, until the API can (`npm run dev:stub`).
//
// This is a Service Stub. It keeps example data in memory and skips the business rules, because a
// copy of those would drift from the server. Three inputs show what a refusal looks like:
//   - A lesson without criteria gives a warning on BR2 (UC04, flow 6A).
//   - The text "conflict" in a field gives status 409 (K8).
//   - An empty field gives status 422.
import type { Middleware } from "openapi-fetch";

import type { components, paths } from "../api/schema";
import type { Change, CourseUnit, CourseUnitPart, SharedPart } from "../api/types";
import { courseUnits, programmes, templates } from "./data";

type Schemas = components["schemas"];
type Path = Record<string, string>;

// Gets the parameters in the path and the JSON body, and gives the data of the answer.
type Operation = (path: Path, body: unknown) => unknown;

type Method = "GET" | "POST" | "PUT" | "PATCH" | "DELETE";

// The type of the keys comes from the contract. A path that is not in there stops the build.
const operations: Partial<Record<`${Method} ${keyof paths}`, Operation>> = {
  "GET /api/status": () => ({ name: "Example data", version: "without API" }),
  "GET /api/user": () => ({ id: newId(), email: "jan@icde.nl", name: "jan", groups: [] }),

  "GET /api/programmes": () => programmes,
  "GET /api/programmes/{programmeName}/course-units": () => courseUnits,
  "GET /api/programmes/{programmeName}/coverage": () => courseUnits.flatMap(findCoverage),

  // UC01 and UC02
  "POST /api/course-units": (_, body) => {
    const { code, name, credits, numberOfWeeks, outcomeUnitName, outcomeUnitCredits } =
      body as Schemas["NewCourseUnit"];
    courseUnits.push({
      code,
      name,
      credits,
      numberOfWeeks,
      outcomeUnits: [{ name: outcomeUnitName, credits: outcomeUnitCredits }],
      learningOutcomes: [],
      dimensions: [],
      lessons: [],
      assessments: [],
    });
  },
  "GET /api/course-units/{code}": ({ code }) => findCourseUnit(code),
  "PATCH /api/course-units/{code}": ({ code }, body) => {
    change(findCourseUnit(code), body);
  },
  "DELETE /api/course-units/{code}": ({ code }) => {
    remove(courseUnits, findCourseUnit(code));
  },
  "POST /api/course-units/{code}/outcome-units": ({ code }, body) => {
    findCourseUnit(code).outcomeUnits.push(body as Schemas["OutcomeUnit"]);
  },
  "DELETE /api/course-units/{code}/outcome-units/{outcomeUnitName}": ({
    code,
    outcomeUnitName,
  }) => {
    const { outcomeUnits } = findCourseUnit(code);
    remove(
      outcomeUnits,
      find(outcomeUnits, ({ name }) => name === outcomeUnitName),
    );
  },
  "POST /api/course-units/{code}/learning-outcomes": ({ code }, body) => {
    findCourseUnit(code).learningOutcomes.push({
      ...newPart(),
      ...(body as Schemas["NewLearningOutcome"]),
    });
  },
  "PATCH /api/course-units/{code}/learning-outcomes/{partId}": changePart,

  // UC03
  "POST /api/course-units/{code}/dimensions": ({ code }, body) => {
    const { name, criterion } = body as Schemas["NewDimension"];
    findCourseUnit(code).dimensions.push({ ...newPart(), name, criteria: [criterion] });
  },
  "POST /api/course-units/{code}/dimensions/{dimensionName}/criteria": (path, body) => {
    findDimension(path).criteria.push(body as Schemas["Criterion"]);
  },
  "PATCH /api/course-units/{code}/dimensions/{dimensionName}/criteria/{criterionCode}": (
    path,
    body,
  ) => {
    change(findCriterion(path), body);
  },
  "DELETE /api/course-units/{code}/dimensions/{dimensionName}/criteria/{criterionCode}": (path) => {
    remove(findDimension(path).criteria, findCriterion(path));
  },

  // UC04 and UC11
  "GET /api/course-units/{code}/criteria": ({ code }) => findCriteria(findCourseUnit(code)),
  "POST /api/course-units/{code}/lessons": ({ code }, body) => {
    const lesson = body as Schemas["NewLesson"];
    findCourseUnit(code).lessons.push({ ...newPart(), ...lesson });
    return lesson.criterionCodes.length === 0
      ? [{ rule: "BR2", message: `The lesson ${lesson.name} does not contribute to a criterion.` }]
      : [];
  },
  "PATCH /api/course-units/{code}/lessons/{partId}": changePart,
  "POST /api/course-units/{code}/assessments": ({ code }, body) => {
    findCourseUnit(code).assessments.push({
      ...newPart(),
      ...(body as Schemas["NewAssessment"]),
    });
    return [];
  },
  "PATCH /api/course-units/{code}/assessments/{partId}": changePart,

  // UC05. The answer is fixed, and does not follow your changes.
  "GET /api/course-units/{code}/violations": () => [
    { rule: "BR1", message: "No criterion assesses learning outcome 2." },
    { rule: "BR2", message: "The lesson Refactoring does not contribute to a criterion." },
    { rule: "BR3", message: "No lesson contributes to criterion SAD-2." },
  ],

  // UC06. The file is plain text and does not open in a PDF reader or Word.
  "POST /api/course-units/{code}/documents": () => "Example file",
  "GET /api/document-templates": () => templates,

  // UC07 and UC09
  "PUT /api/course-units/{code}/parts/{partId}/shared": (path) => {
    findPart(path).shared = true;
  },
  "DELETE /api/course-units/{code}/parts/{partId}": (path) => {
    const part = findPart(path);
    for (const list of listsOf(findCourseUnit(path.code))) {
      remove(list, part);
    }
  },
  "GET /api/course-units/{code}/shared-parts": ({ code }) => {
    const own = listsOf(findCourseUnit(code)).flat();
    return findShared().filter(({ id }) => !own.some((part) => part.id === id));
  },
  "PUT /api/course-units/{code}/reused-parts/{partId}": (path) => {
    addToCourseUnit(path.code, path.partId, { reused: true });
  },
  "POST /api/course-units/{code}/copies": ({ code }, body) => {
    const { partId } = body as Schemas["NewCopy"];
    addToCourseUnit(code, partId, { ...newPart(), criterionCodes: [] });
  },

  // UC10
  "POST /api/document-templates": (_, body) => {
    templates.push(body as Schemas["DocumentTemplate"]);
  },
  "PATCH /api/document-templates/{templateName}": ({ templateName }, body) => {
    change(
      find(templates, ({ name }) => name === templateName),
      body,
    );
  },
};

// Has the status code that the real API would give.
class StubError extends Error {
  constructor(
    readonly status: number,
    message: string,
  ) {
    super(message);
  }
}

// When a middleware returns an answer, openapi-fetch makes no network call.
export const stub: Middleware = {
  async onRequest({ request, schemaPath, params }) {
    const operation = operations[`${request.method} ${schemaPath}` as keyof typeof operations];
    if (operation === undefined) {
      return Response.json({ message: "The stub does not know this call." }, { status: 404 });
    }
    const text = await request.text();
    try {
      const data = operation(params.path as Path, text === "" ? undefined : JSON.parse(text));
      // JSON has no undefined.
      return Response.json(data ?? null);
    } catch (error) {
      if (error instanceof StubError) {
        return Response.json({ message: error.message }, { status: error.status });
      }
      throw error;
    }
  },
};

const newId = () => crypto.randomUUID();
const newPart = (): CourseUnitPart => ({ id: newId(), shared: false, reused: false });

function find<T>(list: T[], matches: (item: T) => boolean): T {
  const item = list.find(matches);
  if (item === undefined) {
    throw new StubError(404, "This does not exist (any more).");
  }
  return item;
}

function remove<T>(list: T[], item: T) {
  const index = list.indexOf(item);
  if (index !== -1) {
    list.splice(index, 1);
  }
}

const findCourseUnit = (code: string) =>
  find(courseUnits, (courseUnit) => courseUnit.code === code);

const findDimension = ({ code, dimensionName }: Path) =>
  find(findCourseUnit(code).dimensions, ({ name }) => name === dimensionName);

const findCriterion = (path: Path) =>
  find(findDimension(path).criteria, ({ code }) => code === path.criterionCode);

const findCriteria = (courseUnit: CourseUnit) =>
  courseUnit.dimensions.flatMap(({ criteria }) => criteria);

const listsOf = (courseUnit: CourseUnit): CourseUnitPart[][] => [
  courseUnit.learningOutcomes,
  courseUnit.dimensions,
  courseUnit.lessons,
  courseUnit.assessments,
];

const findPart = ({ code, partId }: Path) =>
  find(listsOf(findCourseUnit(code)).flat(), ({ id }) => id === partId);

function changePart(path: Path, body: unknown) {
  change(findPart(path), body);
  return [];
}

// Does the same check as OWERepository.wijzigVeld (K8).
function change(object: object, body: unknown) {
  const { field, oldValue, newValue } = body as Change;
  const fields = object as Record<string, string | number>;

  if (newValue === "") {
    throw new StubError(422, "Fill in a value.");
  }
  if (newValue === "conflict") {
    // Plays the other user, who was a bit faster.
    fields[field] = `${oldValue} (changed by someone else)`;
  }
  if (String(fields[field]) !== oldValue) {
    throw new StubError(409, "Another user changed this field in the meantime.");
  }
  fields[field] = typeof fields[field] === "number" ? Number(newValue) : newValue;
}

function findCoverage(courseUnit: CourseUnit): Schemas["Coverage"][] {
  return courseUnit.learningOutcomes.map((learningOutcome) => {
    const codes = findCriteria(courseUnit)
      .filter(({ learningOutcomeNumbers }) =>
        learningOutcomeNumbers.includes(learningOutcome.number),
      )
      .map(({ code }) => code);
    const count = (list: { criterionCodes: string[] }[]) =>
      list.filter(({ criterionCodes }) => criterionCodes.some((code) => codes.includes(code)))
        .length;

    const criterionCount = codes.length;
    const assessmentCount = count(courseUnit.assessments);
    const lessonCount = count(courseUnit.lessons);
    const complete = Math.min(criterionCount, assessmentCount, lessonCount) > 0;
    return { learningOutcome, criterionCount, assessmentCount, lessonCount, complete };
  });
}

function findShared(): SharedPart[] {
  return courseUnits.flatMap((courseUnit) => [
    ...toShared("LEARNING_OUTCOME", courseUnit.learningOutcomes, ({ description }) => description),
    ...toShared("DIMENSION", courseUnit.dimensions, ({ name }) => name),
    ...toShared("LESSON", courseUnit.lessons, ({ name }) => name),
    ...toShared("ASSESSMENT", courseUnit.assessments, ({ name }) => name),
  ]);
}

function toShared<T extends CourseUnitPart>(
  kind: SharedPart["kind"],
  list: T[],
  nameOf: (part: T) => string,
): SharedPart[] {
  return list
    .filter(({ shared, reused }) => shared && !reused)
    .map((part) => ({
      id: part.id,
      kind,
      name: nameOf(part),
      copyable: kind === "LESSON" || kind === "ASSESSMENT",
    }));
}

// Puts a shared part in the list of its own kind, with some of its fields replaced.
function addToCourseUnit(code: string, partId: string, replaced: object) {
  const target = listsOf(findCourseUnit(code));
  for (const courseUnit of courseUnits) {
    for (const [index, list] of listsOf(courseUnit).entries()) {
      const original = list.find(({ id, reused }) => id === partId && !reused);
      if (original !== undefined) {
        target[index].push({ ...original, ...replaced });
        return;
      }
    }
  }
  throw new StubError(404, "This part does not exist any more.");
}
