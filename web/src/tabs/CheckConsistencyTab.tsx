// Pattern: uses Gateway.
// UC05: the consistency check of a course unit.
// The server applies the rules. A new rule there needs no change on this screen (K4).
import { useCallback } from "react";
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import { useApi } from "../api/useApi";
import { Loaded } from "../components/Loaded";
import { Section } from "../components/Section";
import { ViolationList } from "../components/ViolationList";
import type { TabProps } from "./tab";

export function CheckConsistencyTab({ courseUnit, reload }: TabProps) {
  const { t } = useTranslation();
  // A new courseUnit starts a new check, so this list and the number on the tab stay equal.
  const load = useCallback(
    () =>
      api.GET("/api/course-units/{code}/violations", {
        params: { path: { code: courseUnit.code } },
      }),
    [courseUnit],
  );
  const { state } = useApi(load);

  return (
    <Section
      title={t("Consistency check")}
      actions={
        <button type="button" onClick={() => void reload()}>
          {t("Check again")}
        </button>
      }
    >
      <Loaded state={state}>
        {(violations) => (
          <>
            {violations.length === 0 && <p>{t("The course unit is consistent.")}</p>}
            <ViolationList violations={violations} />
          </>
        )}
      </Loaded>
    </Section>
  );
}
