// Pattern: uses Gateway.
// UC01: the course units of a programme.
import { useCallback } from "react";
import { useTranslation } from "react-i18next";
import { Link, useNavigate } from "react-router";

import { api } from "../api/client";
import { useApi } from "../api/useApi";
import { AddForm } from "../components/AddForm";
import { NumberField, TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { Loaded } from "../components/Loaded";
import { PageHeading } from "../components/PageHeading";
import { Table } from "../components/Table";
import { ProgrammeChoice } from "./ProgrammeChoice";
import { courseUnitUrl } from "./urls";

export function CourseUnitsPage() {
  const { t } = useTranslation();

  return (
    <>
      <PageHeading>{t("Course units")}</PageHeading>
      <ProgrammeChoice page="course-units">
        {/* Without the key, the list of the previous programme stays up while loading. */}
        {(name) => <CourseUnitList key={name} programmeName={name} />}
      </ProgrammeChoice>
    </>
  );
}

function CourseUnitList({ programmeName }: { programmeName: string }) {
  const { t } = useTranslation();
  const load = useCallback(
    () =>
      api.GET("/api/programmes/{programmeName}/course-units", {
        params: { path: { programmeName } },
      }),
    [programmeName],
  );
  const { state } = useApi(load);

  return (
    <>
      <Loaded state={state}>
        {(courseUnits) => (
          <Table
            columns={[t("Code"), t("Name"), t("Credits"), t("Weeks")]}
            empty={t("There are no course units yet.")}
            rows={courseUnits.map(({ code, name, credits, numberOfWeeks }) => (
              <tr key={code}>
                <td>
                  <Link to={courseUnitUrl(programmeName, code)}>{code}</Link>
                </td>
                <td>{name}</td>
                <td>{credits}</td>
                <td>{numberOfWeeks}</td>
              </tr>
            ))}
          />
        )}
      </Loaded>
      <AddCourseUnit programmeName={programmeName} />
    </>
  );
}

function AddCourseUnit({ programmeName }: { programmeName: string }) {
  const { t } = useTranslation();
  const navigate = useNavigate();

  async function add(form: FormValues) {
    const code = form.text("code");
    const answer = await api.POST("/api/course-units", {
      body: {
        programmeName,
        code,
        name: form.text("name"),
        credits: form.number("credits"),
        numberOfWeeks: form.number("numberOfWeeks"),
        outcomeUnitName: form.text("outcomeUnitName"),
        outcomeUnitCredits: form.number("outcomeUnitCredits"),
      },
    });
    // The answer is empty. onSaved needs the code to open the new course unit.
    return { ...answer, data: code };
  }

  return (
    <AddForm
      title={t("Add a course unit")}
      send={add}
      onSaved={(code) => navigate(courseUnitUrl(programmeName, code))}
    >
      <TextField label={t("Code")} name="code" />
      <TextField label={t("Name")} name="name" />
      <NumberField label={t("Credits")} name="credits" />
      <NumberField label={t("Number of weeks")} name="numberOfWeeks" />
      <p>
        {t("A course unit has at least one unit of learning outcomes. Fill in the first one here.")}
      </p>
      <TextField label={t("Name of the unit")} name="outcomeUnitName" />
      <NumberField label={t("Credits of the unit")} name="outcomeUnitCredits" />
    </AddForm>
  );
}
