// Pattern: uses Gateway.
// A list to choose a programme from, above the content for that programme.
import { type ReactNode, useState } from "react";
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import { useApi } from "../api/useApi";
import { Loaded } from "../components/Loaded";

const loadProgrammes = () => api.GET("/api/programmes");

interface ProgrammeChoiceProps {
  children: (programmeName: string) => ReactNode;
}

export function ProgrammeChoice({ children }: ProgrammeChoiceProps) {
  const { t } = useTranslation();
  const { state } = useApi(loadProgrammes);

  return (
    <Loaded state={state}>
      {(programmes) =>
        programmes.length === 0 ? (
          <p>{t("There are no programmes yet.")}</p>
        ) : (
          <ProgrammeSelect names={programmes.map(({ name }) => name)}>{children}</ProgrammeSelect>
        )
      }
    </Loaded>
  );
}

function ProgrammeSelect({ names, children }: ProgrammeChoiceProps & { names: string[] }) {
  const { t } = useTranslation();
  const [chosen, setChosen] = useState(names[0]);

  return (
    <>
      <label className="inline">
        {t("Programme")}
        <select
          value={chosen}
          onChange={(event) => {
            setChosen(event.target.value);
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
