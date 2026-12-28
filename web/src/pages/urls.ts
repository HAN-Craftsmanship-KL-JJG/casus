// Pattern: none, helper functions for the addresses of the pages.
// The addresses have the same structure as the paths of the REST API.
// The programme is in the address, so a link or a bookmark opens the same programme.

export type ProgrammePage = "course-units" | "coverage";

export function programmeUrl(programmeName: string, page: ProgrammePage) {
  return `/programmes/${encodeURIComponent(programmeName)}/${page}`;
}

export function courseUnitUrl(programmeName: string, code: string) {
  return `${programmeUrl(programmeName, "course-units")}/${encodeURIComponent(code)}`;
}
