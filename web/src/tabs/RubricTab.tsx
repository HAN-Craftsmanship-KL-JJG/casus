// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// UC03: the rubric of a course unit, with a table of criteria per dimension.
import { api } from "../api/client";
import type { Change, CourseUnit, Criterion } from "../api/types";
import { ActionButton } from "../components/ActionButton";
import { AddForm } from "../components/AddForm";
import { EditableField } from "../components/EditableField";
import { TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { Table } from "../components/Table";
import { CriterionFields, readCriterion } from "./CriterionFields";
import { PartActions } from "./PartActions";
import type { TabProps } from "./tab";

const columns = [
  "Code",
  "Name",
  "Weight",
  "Minimum",
  "Explanation",
  "Learning outcomes",
  "Actions",
];

export function RubricTab({ courseUnit, reload }: TabProps) {
  return (
    <>
      <h2>Rubric</h2>
      {courseUnit.dimensions.length === 0 && <p>There are no dimensions yet.</p>}
      {courseUnit.dimensions.map((dimension) => (
        <DimensionSection
          key={dimension.id}
          courseUnit={courseUnit}
          reload={reload}
          dimension={dimension}
        />
      ))}
      <AddDimension courseUnit={courseUnit} reload={reload} />
    </>
  );
}

function AddDimension({ courseUnit, reload }: TabProps) {
  const add = (form: FormValues) =>
    api.POST("/api/course-units/{code}/dimensions", {
      params: { path: { code: courseUnit.code } },
      body: { name: form.text("dimensionName"), criterion: readCriterion(form) },
    });

  return (
    <AddForm title="Add a dimension" send={add} onSaved={reload}>
      <TextField label="Name of the dimension" name="dimensionName" />
      <p>A dimension has at least one criterion. Fill in the first one here.</p>
      <CriterionFields courseUnit={courseUnit} />
    </AddForm>
  );
}

type DimensionProps = TabProps & { dimension: CourseUnit["dimensions"][number] };

function DimensionSection({ courseUnit, reload, dimension }: DimensionProps) {
  return (
    <section>
      <div className="heading">
        <h3>{dimension.name}</h3>
        <PartActions courseUnit={courseUnit} reload={reload} part={dimension} />
      </div>
      <Table
        columns={columns}
        empty="There are no criteria yet."
        rows={dimension.criteria.map((criterion) => (
          <CriterionRow
            key={criterion.code}
            courseUnit={courseUnit}
            reload={reload}
            dimension={dimension}
            criterion={criterion}
          />
        ))}
      />
      {!dimension.reused && (
        <AddCriterion courseUnit={courseUnit} reload={reload} dimension={dimension} />
      )}
    </section>
  );
}

function AddCriterion({ courseUnit, reload, dimension }: DimensionProps) {
  const add = (form: FormValues) =>
    api.POST("/api/course-units/{code}/dimensions/{dimensionName}/criteria", {
      params: { path: { code: courseUnit.code, dimensionName: dimension.name } },
      body: readCriterion(form),
    });

  return (
    <AddForm title="Add a criterion" send={add} onSaved={reload}>
      <CriterionFields courseUnit={courseUnit} />
    </AddForm>
  );
}

type CriterionRowProps = DimensionProps & { criterion: Criterion };

function CriterionRow({ courseUnit, reload, dimension, criterion }: CriterionRowProps) {
  const { code, name, weight, minimumScore, explanation, learningOutcomeNumbers } = criterion;
  const path = "/api/course-units/{code}/dimensions/{dimensionName}/criteria/{criterionCode}";
  const params = {
    path: { code: courseUnit.code, dimensionName: dimension.name, criterionCode: code },
  };
  const editing = {
    readOnly: dimension.reused,
    save: (body: Change) => api.PATCH(path, { params, body }),
    onSaved: reload,
    onConflict: reload,
  };

  return (
    <tr>
      <td>{code}</td>
      <td>
        <EditableField label="Name" field="name" value={name} {...editing} />
      </td>
      <td>
        <EditableField label="Weight" field="weight" value={weight} {...editing} />
      </td>
      <td>
        <EditableField
          label="Minimum score"
          field="minimumScore"
          value={minimumScore}
          {...editing}
        />
      </td>
      <td>
        <EditableField label="Explanation" field="explanation" value={explanation} {...editing} />
        <Levels criterion={criterion} />
      </td>
      <td>{learningOutcomeNumbers.join(", ")}</td>
      <td>
        {!dimension.reused && (
          <div className="actions">
            <ActionButton
              confirm="Remove this criterion?"
              send={() => api.DELETE(path, { params })}
              onDone={reload}
            >
              Remove
            </ActionButton>
          </div>
        )}
      </td>
    </tr>
  );
}

function Levels({ criterion }: { criterion: Criterion }) {
  return (
    <details>
      <summary>Levels</summary>
      <dl>
        {criterion.levels.map(({ score, description }) => (
          <div key={score}>
            <dt>{score}</dt>
            <dd>{description}</dd>
          </div>
        ))}
      </dl>
    </details>
  );
}
