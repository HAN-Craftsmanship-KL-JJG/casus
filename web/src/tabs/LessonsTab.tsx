// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// UC04: the lessons of a course unit.
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import type { Change, CourseUnit, Violation } from "../api/types";
import { AddForm } from "../components/AddForm";
import { EditableField } from "../components/EditableField";
import { NumberField, TextArea, TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { Section } from "../components/Section";
import { Table } from "../components/Table";
import { ViolationList } from "../components/ViolationList";
import { CriterionChoice } from "./CriterionChoice";
import { CriterionLinks } from "./CriterionLinks";
import { PartActions } from "./PartActions";
import { PartStatus } from "./PartStatus";
import type { TabProps } from "./tab";
import { useViolations } from "./useViolations";

const criterionPath = "/api/course-units/{code}/lessons/{partId}/criteria/{criterionCode}";

export function LessonsTab({ courseUnit, isEditing, reload }: TabProps) {
  const { t } = useTranslation();
  const { violations, showSaved } = useViolations(reload);
  const lessons = courseUnit.lessons.toSorted((a, b) => a.week - b.week);

  return (
    <Section
      title={t("Lessons")}
      actions={<AddLesson code={courseUnit.code} onSaved={showSaved} />}
    >
      <ViolationList violations={violations} />
      <Table
        columns={[t("Week"), t("Name"), t("Description"), t("Criteria")]}
        hasActions={isEditing}
        empty={t("There are no lessons yet.")}
        rows={lessons.map((lesson) => (
          <LessonRow
            key={lesson.id}
            courseUnit={courseUnit}
            isEditing={isEditing}
            reload={reload}
            lesson={lesson}
            onSaved={showSaved}
          />
        ))}
      />
    </Section>
  );
}

type LessonRowProps = TabProps & {
  lesson: CourseUnit["lessons"][number];
  onSaved: (violations: Violation[]) => Promise<void>;
};

function LessonRow({ courseUnit, isEditing, reload, lesson, onSaved }: LessonRowProps) {
  const { t } = useTranslation();
  const params = { path: { code: courseUnit.code, partId: lesson.id } };
  const linkParams = (criterionCode: string) => ({
    params: { path: { ...params.path, criterionCode } },
  });
  const editing = {
    isEditing: isEditing && !lesson.reused,
    save: (body: Change) =>
      api.PATCH("/api/course-units/{code}/lessons/{partId}", { params, body }),
    onSaved,
    onConflict: reload,
  };

  return (
    <tr>
      <td>
        <EditableField label={t("Week")} field="week" value={lesson.week} {...editing} />
      </td>
      <td>
        <EditableField label={t("Name")} field="name" value={lesson.name} {...editing} />
        <PartStatus part={lesson} />
      </td>
      <td>
        <EditableField
          label={t("Description")}
          field="description"
          value={lesson.description}
          {...editing}
        />
      </td>
      <td>
        <CriterionLinks
          courseUnit={courseUnit}
          criterionCodes={lesson.criterionCodes}
          isEditing={editing.isEditing}
          add={(criterionCode) => api.PUT(criterionPath, linkParams(criterionCode))}
          remove={(criterionCode) => api.DELETE(criterionPath, linkParams(criterionCode))}
          onSaved={onSaved}
        />
      </td>
      {isEditing && (
        <td>
          <PartActions courseUnit={courseUnit} reload={reload} part={lesson} name={lesson.name} />
        </td>
      )}
    </tr>
  );
}

interface AddLessonProps {
  code: string;
  onSaved: (violations: Violation[]) => Promise<void>;
}

function AddLesson({ code, onSaved }: AddLessonProps) {
  const { t } = useTranslation();
  const add = (form: FormValues) =>
    api.POST("/api/course-units/{code}/lessons", {
      params: { path: { code } },
      body: {
        name: form.text("name"),
        week: form.number("week"),
        description: form.text("description"),
        criterionCodes: form.list("criterionCodes"),
      },
    });

  return (
    <AddForm title={t("Add a lesson")} send={add} onSaved={onSaved}>
      <TextField label={t("Name")} name="name" />
      <NumberField label={t("Week")} name="week" />
      <TextArea label={t("Description")} name="description" />
      <CriterionChoice code={code} />
    </AddForm>
  );
}
