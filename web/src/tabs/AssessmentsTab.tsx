// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// UC11: the assessments of a course unit.
import { api } from "../api/client";
import type { Change, CourseUnit, Violation } from "../api/types";
import { AddForm } from "../components/AddForm";
import { EditableField } from "../components/EditableField";
import { NumberField, Select, TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { type AssessmentKind, assessmentKinds, toOptions } from "../components/kinds";
import { Table } from "../components/Table";
import { ViolationList } from "../components/ViolationList";
import { CriterionChoice } from "./CriterionChoice";
import { PartActions } from "./PartActions";
import type { TabProps } from "./tab";
import { useViolations } from "./useViolations";

export function AssessmentsTab({ courseUnit, reload }: TabProps) {
  const { violations, showSaved } = useViolations(reload);
  const assessments = courseUnit.assessments.toSorted((a, b) => a.startWeek - b.startWeek);

  return (
    <>
      <h2>Assessments</h2>
      <ViolationList violations={violations} />
      <Table
        columns={["Name", "Kind", "Start week", "Deadline week", "Criteria", "Actions"]}
        empty="There are no assessments yet."
        rows={assessments.map((assessment) => (
          <AssessmentRow
            key={assessment.id}
            courseUnit={courseUnit}
            reload={reload}
            assessment={assessment}
            onSaved={showSaved}
          />
        ))}
      />
      <AddAssessment code={courseUnit.code} onSaved={showSaved} />
    </>
  );
}

type AssessmentRowProps = TabProps & {
  assessment: CourseUnit["assessments"][number];
  onSaved: (violations: Violation[]) => Promise<void>;
};

function AssessmentRow({ courseUnit, reload, assessment, onSaved }: AssessmentRowProps) {
  const { name, kind, startWeek, deadlineWeek, criterionCodes } = assessment;
  const params = { path: { code: courseUnit.code, partId: assessment.id } };
  const editing = {
    readOnly: assessment.reused,
    save: (body: Change) =>
      api.PATCH("/api/course-units/{code}/assessments/{partId}", { params, body }),
    onSaved,
    onConflict: reload,
  };

  return (
    <tr>
      <td>
        <EditableField label="Name" field="name" value={name} {...editing} />
      </td>
      <td>{assessmentKinds[kind]}</td>
      <td>
        <EditableField label="Start week" field="startWeek" value={startWeek} {...editing} />
      </td>
      <td>
        <EditableField
          label="Deadline week"
          field="deadlineWeek"
          value={deadlineWeek}
          {...editing}
        />
      </td>
      <td>{criterionCodes.join(", ")}</td>
      <td>
        <PartActions courseUnit={courseUnit} reload={reload} part={assessment} />
      </td>
    </tr>
  );
}

interface AddAssessmentProps {
  code: string;
  onSaved: (violations: Violation[]) => Promise<void>;
}

function AddAssessment({ code, onSaved }: AddAssessmentProps) {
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
    <AddForm title="Add an assessment" send={add} onSaved={onSaved}>
      <TextField label="Name" name="name" />
      <Select label="Kind" name="kind" options={toOptions(assessmentKinds)} />
      <NumberField label="Start week" name="startWeek" />
      <NumberField label="Deadline week" name="deadlineWeek" />
      <CriterionChoice code={code} />
    </AddForm>
  );
}
