// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// UC01 and UC02: the learning outcomes of a course unit, and the units that group them.
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import type { Change, CourseUnit } from "../api/types";
import { ActionButton } from "../components/ActionButton";
import { AddForm } from "../components/AddForm";
import { EditableField } from "../components/EditableField";
import { NumberField, Select, TextArea, TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { Section } from "../components/Section";
import { Table } from "../components/Table";
import { PartActions } from "./PartActions";
import { PartStatus } from "./PartStatus";
import type { CourseUnitProps, TabProps } from "./tab";

export function LearningOutcomesTab({ courseUnit, isEditing, reload }: TabProps) {
  const { t } = useTranslation();
  // With one unit, this column would have the same text in every row.
  const hasUnits = courseUnit.outcomeUnits.length > 1;

  return (
    <>
      <Section
        title={t("Units of learning outcomes")}
        actions={<AddOutcomeUnit courseUnit={courseUnit} reload={reload} />}
      >
        <Table
          columns={[t("Name"), t("Credits")]}
          hasActions={isEditing}
          empty={t("There are no units yet.")}
          rows={courseUnit.outcomeUnits.map((unit) => (
            <OutcomeUnitRow
              key={unit.name}
              courseUnit={courseUnit}
              isEditing={isEditing}
              reload={reload}
              outcomeUnit={unit}
            />
          ))}
        />
      </Section>
      <Section
        title={t("Learning outcomes")}
        actions={<AddLearningOutcome courseUnit={courseUnit} reload={reload} />}
      >
        <Table
          columns={[t("Number"), t("Description"), ...(hasUnits ? [t("Unit")] : [])]}
          hasActions={isEditing}
          empty={t("There are no learning outcomes yet.")}
          rows={courseUnit.learningOutcomes.map((learningOutcome) => (
            <LearningOutcomeRow
              key={learningOutcome.id}
              courseUnit={courseUnit}
              isEditing={isEditing}
              reload={reload}
              learningOutcome={learningOutcome}
              hasUnits={hasUnits}
            />
          ))}
        />
      </Section>
    </>
  );
}

type OutcomeUnitRowProps = TabProps & { outcomeUnit: CourseUnit["outcomeUnits"][number] };

function OutcomeUnitRow({ courseUnit, isEditing, reload, outcomeUnit }: OutcomeUnitRowProps) {
  const { t } = useTranslation();
  const params = { path: { code: courseUnit.code, outcomeUnitName: outcomeUnit.name } };

  return (
    <tr>
      <td>{outcomeUnit.name}</td>
      <td>{outcomeUnit.credits}</td>
      {isEditing && (
        <td>
          <div className="actions">
            <ActionButton
              subject={outcomeUnit.name}
              confirm={t("Remove this unit?")}
              send={() =>
                api.DELETE("/api/course-units/{code}/outcome-units/{outcomeUnitName}", { params })
              }
              onDone={reload}
            >
              {t("Remove")}
            </ActionButton>
          </div>
        </td>
      )}
    </tr>
  );
}

function AddOutcomeUnit({ courseUnit, reload }: CourseUnitProps) {
  const { t } = useTranslation();
  const add = (form: FormValues) =>
    api.POST("/api/course-units/{code}/outcome-units", {
      params: { path: { code: courseUnit.code } },
      body: { name: form.text("name"), credits: form.number("credits") },
    });

  return (
    <AddForm title={t("Add a unit")} send={add} onSaved={reload}>
      <TextField label={t("Name")} name="name" />
      <NumberField label={t("Credits")} name="credits" />
    </AddForm>
  );
}

type LearningOutcomeRowProps = TabProps & {
  learningOutcome: CourseUnit["learningOutcomes"][number];
  hasUnits: boolean;
};

function LearningOutcomeRow({
  courseUnit,
  isEditing,
  reload,
  learningOutcome,
  hasUnits,
}: LearningOutcomeRowProps) {
  const { t } = useTranslation();
  const { id, number, description, outcomeUnitName, reused } = learningOutcome;
  const params = { path: { code: courseUnit.code, partId: id } };
  const editing = {
    isEditing: isEditing && !reused,
    save: (body: Change) =>
      api.PATCH("/api/course-units/{code}/learning-outcomes/{partId}", { params, body }),
    onSaved: reload,
    onConflict: reload,
  };

  return (
    <tr>
      <td>
        <EditableField label={t("Number")} field="number" value={number} {...editing} />
      </td>
      <td>
        <EditableField
          label={t("Description")}
          field="description"
          value={description}
          {...editing}
        />
        <PartStatus part={learningOutcome} />
      </td>
      {hasUnits && <td>{outcomeUnitName}</td>}
      {isEditing && (
        <td>
          <PartActions
            courseUnit={courseUnit}
            reload={reload}
            part={learningOutcome}
            name={`${t("Learning outcome")} ${String(number)}`}
          />
        </td>
      )}
    </tr>
  );
}

function AddLearningOutcome({ courseUnit, reload }: CourseUnitProps) {
  const { t } = useTranslation();
  const units = courseUnit.outcomeUnits.map(({ name }) => ({ value: name, text: name }));
  const add = (form: FormValues) =>
    api.POST("/api/course-units/{code}/learning-outcomes", {
      params: { path: { code: courseUnit.code } },
      body: {
        outcomeUnitName: form.text("outcomeUnitName"),
        number: form.number("number"),
        description: form.text("description"),
      },
    });

  return (
    <AddForm title={t("Add a learning outcome")} send={add} onSaved={reload}>
      <Select label={t("Unit of learning outcomes")} name="outcomeUnitName" options={units} />
      <NumberField label={t("Number")} name="number" />
      <TextArea label={t("Description")} name="description" />
    </AddForm>
  );
}
