// Pattern: none, a React hook for the roles of the user.
// Tells if the user may do something, to leave out the buttons that the server would refuse.
// This is only for a clear screen. The server checks the roles itself (docs/login.md).
import { createContext, use } from "react";

import type { User } from "../api/types";
import type { State } from "../api/useApi";

// The names of the groups in Pocket ID.
export type Role =
  "course-developer" | "programme-coordinator" | "functional-administrator" | "guest";

// Most changes are for this role, so the components have it as their default.
export const developer: Role[] = ["course-developer"];

// App fills this. A context saves passing the user through every component.
export const UserContext = createContext<State<User>>({ kind: "loading" });

// True when the user has one of the roles.
export function useHasRole(roles: Role[]) {
  const user = use(UserContext);

  switch (user.kind) {
    case "loading":
      return false;
    // The server then tells the user what is wrong.
    case "failed":
      return true;
    case "loaded":
      return roles.some((role) => user.data.groups.includes(role));
  }
}
