import type { CourseUnit } from "../api/types";

// The props of every tab.
export interface TabProps {
  courseUnit: CourseUnit;
  // Loads the course unit again after a change.
  reload: () => Promise<void>;
}
