// Pattern: uses Gateway.
// UC08: the number of criteria, assessments and lessons for each learning outcome.
import { useCallback } from "react";
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import { useApi } from "../api/useApi";
import { Loaded } from "../components/Loaded";
import { PageHeading } from "../components/PageHeading";
import { Table } from "../components/Table";
import { ProgrammeChoice } from "./ProgrammeChoice";

export function ViewCoveragePage() {
  const { t } = useTranslation();

  return (
    <>
      <PageHeading>{t("Coverage")}</PageHeading>
      <ProgrammeChoice page="coverage">
        {/* Without the key, the table of the previous programme stays up while loading. */}
        {(name) => <CoverageTable key={name} programmeName={name} />}
      </ProgrammeChoice>
    </>
  );
}

function CoverageTable({ programmeName }: { programmeName: string }) {
  const { t } = useTranslation();
  const load = useCallback(
    () =>
      api.GET("/api/programmes/{programmeName}/coverage", { params: { path: { programmeName } } }),
    [programmeName],
  );
  const { state } = useApi(load);

  return (
    <Loaded state={state}>
      {(coverages) => (
        <>
          {coverages.every(({ complete }) => complete) && (
            <p>{t("The programme covers all learning outcomes.")}</p>
          )}
          <Table
            columns={[
              t("Learning outcome"),
              t("Criteria"),
              t("Assessments"),
              t("Lessons"),
              t("Coverage"),
            ]}
            empty={t("There are no learning outcomes yet.")}
            rows={coverages.map((coverage) => (
              <tr key={coverage.learningOutcome.id} className={coverage.complete ? "" : "gap"}>
                <td>{coverage.learningOutcome.description}</td>
                <td>{coverage.criterionCount}</td>
                <td>{coverage.assessmentCount}</td>
                <td>{coverage.lessonCount}</td>
                <td>{coverage.complete ? t("Complete") : t("Incomplete")}</td>
              </tr>
            ))}
          />
        </>
      )}
    </Loaded>
  );
}
