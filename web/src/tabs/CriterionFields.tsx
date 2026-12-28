// Pattern: shows a Data Transfer Object.
// The fields of a criterion. The forms for a new dimension and a new criterion both use them.
import type { CourseUnit, Criterion } from "../api/types";
import { CheckboxGroup, NumberField, TextArea, TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";

const scores = [10, 8, 6, 4, 1];
const levelField = (score: number) => `level${String(score)}`;

export function CriterionFields({ courseUnit }: { courseUnit: CourseUnit }) {
  return (
    <>
      <TextField label="Code" name="code" />
      <TextField label="Name of the criterion" name="name" />
      <NumberField label="Weight" name="weight" />
      <NumberField label="Minimum score" name="minimumScore" />
      <TextArea label="Explanation" name="explanation" />
      {scores.map((score) => (
        <TextArea
          key={score}
          label={`Description of level ${String(score)}`}
          name={levelField(score)}
          required={false}
        />
      ))}
      <CheckboxGroup
        label="Assesses these learning outcomes"
        name="learningOutcomeNumbers"
        options={courseUnit.learningOutcomes.map(({ number, description }) => ({
          value: String(number),
          text: `${String(number)}. ${description}`,
        }))}
      />
    </>
  );
}

export function readCriterion(form: FormValues): Criterion {
  return {
    code: form.text("code"),
    name: form.text("name"),
    weight: form.number("weight"),
    minimumScore: form.number("minimumScore"),
    explanation: form.text("explanation"),
    levels: scores
      .map((score) => ({ score, description: form.text(levelField(score)) }))
      .filter(({ description }) => description !== ""),
    learningOutcomeNumbers: form.list("learningOutcomeNumbers").map(Number),
  };
}
