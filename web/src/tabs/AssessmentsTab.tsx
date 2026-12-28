// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// UC11: the assessments of a course unit.
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import type { Change, CourseUnit, Violation } from "../api/types";
import { AddForm } from "../components/AddForm";
import { EditableField } from "../components/EditableField";
import { NumberField, Select, TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { type AssessmentKind, assessmentKinds, toOptions } from "../components/kinds";
import { Section } from "../components/Section";
import { Table } from "../components/Table";
import { ViolationList } from "../components/ViolationList";
import { CriterionChoice } from "./CriterionChoice";
import { CriterionLinks } from "./CriterionLinks";
import { PartActions } from "./PartActions";
import { PartStatus } from "./PartStatus";
import type { TabProps } from "./tab";
import { useViolations } from "./useViolations";

const criterionPath = "/api/course-units/{code}/assessments/{partId}/criteria/{criterionCode}";

export function AssessmentsTab({ courseUnit, isEditing, reload }: TabProps) {
  const { t } = useTranslation();
  const { violations, showSaved } = useViolations(reload);
  const assessments = courseUnit.assessments.toSorted((a, b) => a.startWeek - b.startWeek);

  return (
    <Section
      title={t("Assessments")}
      actions={<AddAssessment code={courseUnit.code} onSaved={showSaved} />}
    >
      <ViolationList violations={violations} />
      <Table
        columns={[t("Name"), t("Kind"), t("Start week"), t("Deadline week"), t("Criteria")]}
        hasActions={isEditing}
        empty={t("There are no assessments yet.")}
        rows={assessments.map((assessment) => (
          <AssessmentRow
            key={assessment.id}
            courseUnit={courseUnit}
            isEditing={isEditing}
            reload={reload}
            assessment={assessment}
            onSaved={showSaved}
          />
        ))}
      />
    </Section>
  );
}

type AssessmentRowProps = TabProps & {
  assessment: CourseUnit["assessments"][number];
  onSaved: (violations: Violation[]) => Promise<void>;
};

function AssessmentRow({ courseUnit, isEditing, reload, assessment, onSaved }: AssessmentRowProps) {
  const { t } = useTranslation();
  const { name, kind, startWeek, deadlineWeek, criterionCodes } = assessment;
  const params = { path: { code: courseUnit.code, partId: assessment.id } };
  const linkParams = (criterionCode: string) => ({
    params: { path: { ...params.path, criterionCode } },
  });
  const editing = {
    isEditing: isEditing && !assessment.reused,
    save: (body: Change) =>
      api.PATCH("/api/course-units/{code}/assessments/{partId}", { params, body }),
    onSaved,
    onConflict: reload,
  };

  return (
    <tr>
      <td>
        <EditableField label={t("Name")} field="name" value={name} {...editing} />
        <PartStatus part={assessment} />
      </td>
      <td>{t(assessmentKinds[kind])}</td>
      <td>
        <EditableField label={t("Start week")} field="startWeek" value={startWeek} {...editing} />
      </td>
      <td>
        <EditableField
          label={t("Deadline week")}
          field="deadlineWeek"
          value={deadlineWeek}
          {...editing}
        />
      </td>
      <td>
        <CriterionLinks
          courseUnit={courseUnit}
          criterionCodes={criterionCodes}
          isEditing={editing.isEditing}
          add={(criterionCode) => api.PUT(criterionPath, linkParams(criterionCode))}
          remove={(criterionCode) => api.DELETE(criterionPath, linkParams(criterionCode))}
          onSaved={onSaved}
        />
      </td>
      {isEditing && (
        <td>
          <PartActions
            courseUnit={courseUnit}
            reload={reload}
            part={assessment}
            name={assessment.name}
          />
        </td>
      )}
    </tr>
  );
}

interface AddAssessmentProps {
  code: string;
  onSaved: (violations: Violation[]) => Promise<void>;
}

function AddAssessment({ code, onSaved }: AddAssessmentProps) {
  const { t } = useTranslation();
  const add = (form: FormValues) =>
    api.POST("/api/course-units/{code}/assessments", {
      params: { path: { code } },
      body: {
        name: form.text("name"),
        kind: form.text("kind") as AssessmentKind,
        startWeek: form.number("startWeek"),
        deadlineWeek: form.number("deadlineWeek"),
        criterionCodes: form.list("criterionCodes"),
      },
    });

  return (
    <AddForm title={t("Add an assessment")} send={add} onSaved={onSaved}>
      <TextField label={t("Name")} name="name" />
      <Select label={t("Kind")} name="kind" options={toOptions(assessmentKinds, t)} />
      <NumberField label={t("Start week")} name="startWeek" />
      <NumberField label={t("Deadline week")} name="deadlineWeek" />
      <CriterionChoice code={code} />
    </AddForm>
  );
}
