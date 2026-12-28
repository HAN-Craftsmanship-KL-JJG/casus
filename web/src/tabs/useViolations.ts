// Pattern: keeps Data Transfer Objects.

import { useState } from "react";

import type { Violation } from "../api/types";

// A lesson or an assessment can break a consistency rule and still be saved.
// The answer then has the violations to show (UC04 and UC11, flow 6A).
export function useViolations(reload: () => Promise<void>) {
  const [violations, setViolations] = useState<Violation[]>([]);

  async function showSaved(found: Violation[]) {
    setViolations(found);
    await reload();
  }

  return { violations, showSaved };
}
