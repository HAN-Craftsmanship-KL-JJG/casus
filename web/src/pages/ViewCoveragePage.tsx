// Pattern: uses Gateway.
// UC08: the number of criteria, assessments and lessons for each learning outcome.
import { useCallback } from "react";

import { api } from "../api/client";
import { useApi } from "../api/useApi";
import { Loaded } from "../components/Loaded";
import { Table } from "../components/Table";
import { ProgrammeChoice } from "./ProgrammeChoice";

export function ViewCoveragePage() {
  return (
    <>
      <h1>Coverage</h1>
      <ProgrammeChoice>
        {/* Without the key, the table of the previous programme stays up while loading. */}
        {(name) => <CoverageTable key={name} programmeName={name} />}
      </ProgrammeChoice>
    </>
  );
}

function CoverageTable({ programmeName }: { programmeName: string }) {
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
            <p>The programme covers all learning outcomes.</p>
          )}
          <Table
            columns={["Learning outcome", "Criteria", "Assessments", "Lessons", "Coverage"]}
            empty="There are no learning outcomes yet."
            rows={coverages.map((coverage) => (
              <tr key={coverage.learningOutcome.id} className={coverage.complete ? "" : "gap"}>
                <td>{coverage.learningOutcome.description}</td>
                <td>{coverage.criterionCount}</td>
                <td>{coverage.assessmentCount}</td>
                <td>{coverage.lessonCount}</td>
                <td>{coverage.complete ? "Complete" : "Incomplete"}</td>
              </tr>
            ))}
          />
        </>
      )}
    </Loaded>
  );
}
