// Pattern: uses Gateway.
// A page about one programme: the title, a list to choose the programme from, and the content.
// The address of the page holds the choice.
import type { ReactNode } from "react";
import { useTranslation } from "react-i18next";
import { Navigate, useNavigate, useParams } from "react-router";

import { api } from "../api/client";
import { useApi } from "../api/useApi";
import { Loaded } from "../components/Loaded";
import { PageHeading } from "../components/PageHeading";
import { type ProgrammePage, programmeUrl } from "./urls";

const loadProgrammes = () => api.GET("/api/programmes");

interface ProgrammeChoiceProps {
  title: string;
  // The page to open for another programme.
  page: ProgrammePage;
  // The buttons on the line of the title.
  actions?: (programmeName: string) => ReactNode;
  children: (programmeName: string) => ReactNode;
}

export function ProgrammeChoice({ title, page, actions, children }: ProgrammeChoiceProps) {
  const { t } = useTranslation();
  const { state } = useApi(loadProgrammes);
  const { programmeName } = useParams();
  // The buttons need a programme that exists.
  const isKnown = state.kind === "loaded" && state.data.some(({ name }) => name === programmeName);

  return (
    <>
      <div className="heading">
        <PageHeading>{title}</PageHeading>
        <div className="actions">
          {isKnown && programmeName !== undefined && actions?.(programmeName)}
        </div>
      </div>
      <Loaded state={state}>
        {(programmes) =>
          programmes.length === 0 ? (
            <p>{t("There are no programmes yet.")}</p>
          ) : (
            <ProgrammeSelect page={page} names={programmes.map(({ name }) => name)}>
              {children}
            </ProgrammeSelect>
          )
        }
      </Loaded>
    </>
  );
}

function ProgrammeSelect({
  page,
  names,
  children,
}: Pick<ProgrammeChoiceProps, "page" | "children"> & { names: string[] }) {
  const { t } = useTranslation();
  const navigate = useNavigate();
  const { programmeName: chosen } = useParams();

  // The address without a programme opens the first one.
  // `replace` keeps that address out of the history, or the Back button would come back here.
  if (chosen === undefined) {
    return <Navigate to={programmeUrl(names[0], page)} replace />;
  }
  if (!names.includes(chosen)) {
    return <p>{t("This page does not exist.")}</p>;
  }

  return (
    <>
      <label className="inline">
        {t("Programme")}
        <select
          value={chosen}
          onChange={(event) => {
            void navigate(programmeUrl(event.target.value, page));
          }}
        >
          {names.map((name) => (
            <option key={name}>{name}</option>
          ))}
        </select>
      </label>
      {children(chosen)}
    </>
  );
}
