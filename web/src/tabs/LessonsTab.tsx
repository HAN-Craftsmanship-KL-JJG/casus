// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// UC04: the lessons of a course unit.
import { api } from "../api/client";
import type { Change, CourseUnit, Violation } from "../api/types";
import { AddForm } from "../components/AddForm";
import { EditableField } from "../components/EditableField";
import { NumberField, TextArea, TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { Table } from "../components/Table";
import { ViolationList } from "../components/ViolationList";
import { CriterionChoice } from "./CriterionChoice";
import { PartActions } from "./PartActions";
import type { TabProps } from "./tab";
import { useViolations } from "./useViolations";

export function LessonsTab({ courseUnit, reload }: TabProps) {
  const { violations, showSaved } = useViolations(reload);
  const lessons = courseUnit.lessons.toSorted((a, b) => a.week - b.week);

  return (
    <>
      <h2>Lessons</h2>
      <ViolationList violations={violations} />
      <Table
        columns={["Week", "Name", "Description", "Criteria", "Actions"]}
        empty="There are no lessons yet."
        rows={lessons.map((lesson) => (
          <LessonRow
            key={lesson.id}
            courseUnit={courseUnit}
            reload={reload}
            lesson={lesson}
            onSaved={showSaved}
          />
        ))}
      />
      <AddLesson code={courseUnit.code} onSaved={showSaved} />
    </>
  );
}

type LessonRowProps = TabProps & {
  lesson: CourseUnit["lessons"][number];
  onSaved: (violations: Violation[]) => Promise<void>;
};

function LessonRow({ courseUnit, reload, lesson, onSaved }: LessonRowProps) {
  const params = { path: { code: courseUnit.code, partId: lesson.id } };
  const editing = {
    readOnly: lesson.reused,
    save: (body: Change) =>
      api.PATCH("/api/course-units/{code}/lessons/{partId}", { params, body }),
    onSaved,
    onConflict: reload,
  };

  return (
    <tr>
      <td>
        <EditableField label="Week" field="week" value={lesson.week} {...editing} />
      </td>
      <td>
        <EditableField label="Name" field="name" value={lesson.name} {...editing} />
      </td>
      <td>
        <EditableField
          label="Description"
          field="description"
          value={lesson.description}
          {...editing}
        />
      </td>
      <td>{lesson.criterionCodes.join(", ")}</td>
      <td>
        <PartActions courseUnit={courseUnit} reload={reload} part={lesson} />
      </td>
    </tr>
  );
}

interface AddLessonProps {
  code: string;
  onSaved: (violations: Violation[]) => Promise<void>;
}

function AddLesson({ code, onSaved }: AddLessonProps) {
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
    <AddForm title="Add a lesson" send={add} onSaved={onSaved}>
      <TextField label="Name" name="name" />
      <NumberField label="Week" name="week" />
      <TextArea label="Description" name="description" />
      <CriterionChoice code={code} />
    </AddForm>
  );
}
