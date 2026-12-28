// Pattern: passes a Data Transfer Object to each tab.

import type { CourseUnit } from "../api/types";

export interface CourseUnitProps {
  courseUnit: CourseUnit;
  // Loads the course unit again after a change.
  reload: () => Promise<void>;
}

// The props of every tab.
export interface TabProps extends CourseUnitProps {
  // The button Edit is on. A tab then shows its fields and the buttons of each row.
  isEditing: boolean;
}
