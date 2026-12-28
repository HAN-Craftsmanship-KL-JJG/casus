// Pattern: Data Transfer Object, the messages of the API without rules.
// The rules are on the server (A1).
// Short names for the messages in the contract.
import type { components } from "./schema";

type Schemas = components["schemas"];

export type Criterion = Schemas["Criterion"];
export type DocumentTemplate = Schemas["DocumentTemplate"];
export type SharedPart = Schemas["SharedPart"];
export type NewAssessment = Schemas["NewAssessment"];
export type CourseUnit = Schemas["CourseUnit"];
export type CourseUnitPart = Schemas["CourseUnitPart"];
export type User = Schemas["User"];
export type Violation = Schemas["Violation"];
export type Change = Schemas["Change"];
