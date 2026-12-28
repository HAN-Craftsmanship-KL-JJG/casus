// Pattern: none, texts for the Data Transfer Objects.
// The texts for the enumerations in the contract.
// With Record, a kind without a text is a type error.
import type { DocumentTemplate, NewAssessment, SharedPart } from "../api/types";

export type AssessmentKind = NewAssessment["kind"];
export type DocumentKind = DocumentTemplate["documentKind"];

export const assessmentKinds: Record<AssessmentKind, string> = {
  TEST: "Test",
  ASSIGNMENT: "Assignment",
};

export const documentKinds: Record<DocumentKind, string> = {
  COURSE_UNIT_DESCRIPTION: "Course unit description",
  OUTCOME_UNIT_DESCRIPTION: "Outcome unit description",
  ASSESSMENT_PLAN: "Assessment plan",
  ASSESSMENT_FORM: "Assessment form",
};

export const partKinds: Record<SharedPart["kind"], string> = {
  LEARNING_OUTCOME: "Learning outcome",
  DIMENSION: "Dimension",
  LESSON: "Lesson",
  ASSESSMENT: "Assessment",
};

export function toOptions(kinds: Record<string, string>) {
  return Object.entries(kinds).map(([value, text]) => ({ value, text }));
}
