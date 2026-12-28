// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// UC03: the rubric of a course unit, with a table of criteria per dimension.
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import type { Change, CourseUnit, Criterion } from "../api/types";
import { ActionButton } from "../components/ActionButton";
import { AddForm } from "../components/AddForm";
import { EditableField } from "../components/EditableField";
import { TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { Section } from "../components/Section";
import { Table } from "../components/Table";
import type { Text } from "../language/i18n";
import { CriterionFields, readCriterion } from "./CriterionFields";
import { PartActions } from "./PartActions";
import { PartStatus } from "./PartStatus";
import type { CourseUnitProps, TabProps } from "./tab";

const columns: Text[] = ["Code", "Name", "Weight", "Minimum", "Explanation", "Learning outcomes"];
const widths = ["11%", "20%", "10%", "10%", "auto", "14%"];

export function RubricTab({ courseUnit, isEditing, reload }: TabProps) {
  const { t } = useTranslation();

  return (
    <Section title={t("Rubric")} actions={<AddDimension courseUnit={courseUnit} reload={reload} />}>
      {courseUnit.dimensions.length === 0 && <p>{t("There are no dimensions yet.")}</p>}
      {courseUnit.dimensions.map((dimension) => (
        <DimensionSection
          key={dimension.id}
          courseUnit={courseUnit}
          isEditing={isEditing}
          reload={reload}
          dimension={dimension}
        />
      ))}
    </Section>
  );
}

function AddDimension({ courseUnit, reload }: CourseUnitProps) {
  const { t } = useTranslation();
  const add = (form: FormValues) =>
    api.POST("/api/course-units/{code}/dimensions", {
      params: { path: { code: courseUnit.code } },
      body: { name: form.text("dimensionName"), criterion: readCriterion(form) },
    });

  return (
    <AddForm title={t("Add a dimension")} send={add} onSaved={reload}>
      <TextField label={t("Name of the dimension")} name="dimensionName" />
      <p>{t("A dimension has at least one criterion. Fill in the first one here.")}</p>
      <CriterionFields courseUnit={courseUnit} />
    </AddForm>
  );
}

interface DimensionProps {
  dimension: CourseUnit["dimensions"][number];
}

function DimensionSection({ courseUnit, isEditing, reload, dimension }: TabProps & DimensionProps) {
  const { t } = useTranslation();

  return (
    <section>
      <div className="heading">
        <h3>{dimension.name}</h3>
        <div className="actions">
          {isEditing && (
            <PartActions
              courseUnit={courseUnit}
              reload={reload}
              part={dimension}
              name={dimension.name}
            />
          )}
        </div>
      </div>
      <PartStatus part={dimension} />
      <Table
        columns={columns.map((column) => t(column))}
        widths={widths}
        hasActions={isEditing}
        empty={t("There are no criteria yet.")}
        rows={dimension.criteria.map((criterion) => (
          <CriterionRow
            key={criterion.code}
            courseUnit={courseUnit}
            isEditing={isEditing}
            reload={reload}
            dimension={dimension}
            criterion={criterion}
          />
        ))}
      />
      <div className="actions">
        {!dimension.reused && (
          <AddCriterion courseUnit={courseUnit} reload={reload} dimension={dimension} />
        )}
      </div>
    </section>
  );
}

function AddCriterion({ courseUnit, reload, dimension }: CourseUnitProps & DimensionProps) {
  const { t } = useTranslation();
  const add = (form: FormValues) =>
    api.POST("/api/course-units/{code}/dimensions/{dimensionName}/criteria", {
      params: { path: { code: courseUnit.code, dimensionName: dimension.name } },
      body: readCriterion(form),
    });

  return (
    <AddForm title={t("Add a criterion")} send={add} onSaved={reload}>
      <CriterionFields courseUnit={courseUnit} />
    </AddForm>
  );
}

type CriterionRowProps = TabProps & DimensionProps & { criterion: Criterion };

function CriterionRow({ courseUnit, isEditing, reload, dimension, criterion }: CriterionRowProps) {
  const { t } = useTranslation();
  const { code, name, weight, minimumScore, explanation, learningOutcomeNumbers } = criterion;
  const path = "/api/course-units/{code}/dimensions/{dimensionName}/criteria/{criterionCode}";
  const params = {
    path: { code: courseUnit.code, dimensionName: dimension.name, criterionCode: code },
  };
  const editing = {
    isEditing: isEditing && !dimension.reused,
    save: (body: Change) => api.PATCH(path, { params, body }),
    onSaved: reload,
    onConflict: reload,
  };

  return (
    <tr>
      <td className="code">{code}</td>
      <td>
        <EditableField label={t("Name")} field="name" value={name} {...editing} />
      </td>
      <td>
        <EditableField label={t("Weight")} field="weight" value={weight} {...editing} />
      </td>
      <td>
        <EditableField
          label={t("Minimum score")}
          field="minimumScore"
          value={minimumScore}
          {...editing}
        />
      </td>
      <td>
        <EditableField
          label={t("Explanation")}
          field="explanation"
          value={explanation}
          {...editing}
        />
        <Levels criterion={criterion} />
      </td>
      <td>{learningOutcomeNumbers.join(", ")}</td>
      {isEditing && (
        <td>
          {!dimension.reused && (
            <div className="actions">
              <ActionButton
                subject={code}
                confirm={t("Remove this criterion?")}
                send={() => api.DELETE(path, { params })}
                onDone={reload}
              >
                {t("Remove")}
              </ActionButton>
            </div>
          )}
        </td>
      )}
    </tr>
  );
}

function Levels({ criterion }: { criterion: Criterion }) {
  const { t } = useTranslation();

  return (
    <details>
      <summary>{t("Levels")}</summary>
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
