// Pattern: uses Gateway.
// The number of consistency rules that the course unit breaks, for on the tab (UC05).
import { useCallback } from "react";
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import type { CourseUnit } from "../api/types";
import { useApi } from "../api/useApi";

export function ConsistencyCount({ courseUnit }: { courseUnit: CourseUnit }) {
  const { t } = useTranslation();
  // Each change loads a new courseUnit, and that starts a new count.
  const load = useCallback(
    () =>
      api.GET("/api/course-units/{code}/violations", {
        params: { path: { code: courseUnit.code } },
      }),
    [courseUnit],
  );
  const { state } = useApi(load);

  // Keeps the space free, so the tabs do not move when the number comes.
  if (state.kind === "loading") {
    return <span className="count loading" />;
  }
  // The tab shows the error when the check fails.
  if (state.kind !== "loaded" || state.data.length === 0) {
    return null;
  }
  const number = state.data.length;
  return (
    <>
      <span className="count" aria-hidden="true">
        {number}
      </span>
      <span className="visually-hidden"> {t("(problems: {{number}})", { number })}</span>
    </>
  );
}
