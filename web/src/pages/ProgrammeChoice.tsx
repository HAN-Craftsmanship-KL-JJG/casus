// Pattern: uses Gateway.
// A list to choose a programme from, above the content for that programme.
// The address of the page holds the choice.
import type { ReactNode } from "react";
import { useTranslation } from "react-i18next";
import { Navigate, useNavigate, useParams } from "react-router";

import { api } from "../api/client";
import { useApi } from "../api/useApi";
import { Loaded } from "../components/Loaded";
import { type ProgrammePage, programmeUrl } from "./urls";

const loadProgrammes = () => api.GET("/api/programmes");

interface ProgrammeChoiceProps {
  // The page to open for another programme.
  page: ProgrammePage;
  // The buttons at the end of the line with the list.
  actions?: (programmeName: string) => ReactNode;
  children: (programmeName: string) => ReactNode;
}

export function ProgrammeChoice({ page, actions, children }: ProgrammeChoiceProps) {
  const { t } = useTranslation();
  const { state } = useApi(loadProgrammes);

  return (
    <Loaded state={state}>
      {(programmes) =>
        programmes.length === 0 ? (
          <p>{t("There are no programmes yet.")}</p>
        ) : (
          <ProgrammeSelect page={page} actions={actions} names={programmes.map(({ name }) => name)}>
            {children}
          </ProgrammeSelect>
        )
      }
    </Loaded>
  );
}

function ProgrammeSelect({
  page,
  names,
  actions,
  children,
}: ProgrammeChoiceProps & { names: string[] }) {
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
      <div className="heading">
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
        {actions?.(chosen)}
      </div>
      {children(chosen)}
    </>
  );
}
