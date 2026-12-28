// Short names for the messages in the contract.
// They are Data Transfer Objects: data without rules. The rules are on the server (A1).
import type { components } from "./schema";

type Schemas = components["schemas"];

export type Criterion = Schemas["Criterion"];
export type DocumentTemplate = Schemas["DocumentTemplate"];
export type SharedPart = Schemas["SharedPart"];
export type NewAssessment = Schemas["NewAssessment"];
export type CourseUnit = Schemas["CourseUnit"];
export type CourseUnitPart = Schemas["CourseUnitPart"];
export type Violation = Schemas["Violation"];
export type Change = Schemas["Change"];
