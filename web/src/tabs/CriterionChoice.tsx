// Pattern: uses Gateway.
// The criteria to choose from for a lesson or an assessment (UC04 and UC11, step 2).
// The list includes the criteria of reused dimensions.
import { useCallback } from "react";
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import { useApi } from "../api/useApi";
import { CheckboxGroup } from "../components/fields";
import { Loaded } from "../components/Loaded";

export function CriterionChoice({ code }: { code: string }) {
  const { t } = useTranslation();
  const load = useCallback(
    () => api.GET("/api/course-units/{code}/criteria", { params: { path: { code } } }),
    [code],
  );
  const { state } = useApi(load);

  return (
    <Loaded state={state}>
      {(criteria) => (
        <CheckboxGroup
          label={t("Criteria")}
          name="criterionCodes"
          options={criteria.map((criterion) => ({
            value: criterion.code,
            text: `${criterion.code} ${criterion.name}`,
          }))}
        />
      )}
    </Loaded>
  );
}
