// Pattern: uses Gateway.
// UC07: reuses a shared part of another course unit.
import { useCallback } from "react";
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import type { SharedPart } from "../api/types";
import { useApi } from "../api/useApi";
import { ActionButton } from "../components/ActionButton";
import { CopyIcon, LinkIcon } from "../components/icons";
import { partKinds } from "../components/kinds";
import { Loaded } from "../components/Loaded";
import { Section } from "../components/Section";
import { Table } from "../components/Table";
import type { TabProps } from "./tab";

export function ReusePartTab({ courseUnit: { code }, reload }: TabProps) {
  const { t } = useTranslation();
  const load = useCallback(
    () => api.GET("/api/course-units/{code}/shared-parts", { params: { path: { code } } }),
    [code],
  );
  const { state, reload: reloadParts } = useApi(load);

  // The course unit gains a part, and the list of parts to choose from can lose one.
  const reloadBoth = () => Promise.all([reload(), reloadParts()]);

  return (
    <Section title={t("Shared parts")}>
      <p>
        {t(
          "A reference changes along with the original. A copy does not, and has no criteria yet.",
        )}
      </p>
      <Loaded state={state}>
        {(parts) => (
          <Table
            columns={[t("Kind"), t("Name")]}
            hasActions
            empty={t("There are no shared parts to add.")}
            rows={parts.map((part) => (
              <SharedPartRow key={part.id} code={code} part={part} onDone={reloadBoth} />
            ))}
          />
        )}
      </Loaded>
    </Section>
  );
}

interface SharedPartRowProps {
  code: string;
  part: SharedPart;
  onDone: () => unknown;
}

function SharedPartRow({ code, part, onDone }: SharedPartRowProps) {
  const { t } = useTranslation();
  const addReference = () =>
    api.PUT("/api/course-units/{code}/reused-parts/{partId}", {
      params: { path: { code, partId: part.id } },
    });
  const addCopy = () =>
    api.POST("/api/course-units/{code}/copies", {
      params: { path: { code } },
      body: { partId: part.id },
    });

  return (
    <tr>
      <td>{t(partKinds[part.kind])}</td>
      <td>{part.name}</td>
      <td>
        <div className="actions">
          <ActionButton subject={part.name} icon={<LinkIcon />} send={addReference} onDone={onDone}>
            {t("Add reference")}
          </ActionButton>
          {/* The server decides which kinds can be copied (K6). */}
          {part.copyable && (
            <ActionButton subject={part.name} icon={<CopyIcon />} send={addCopy} onDone={onDone}>
              {t("Add copy")}
            </ActionButton>
          )}
        </div>
      </td>
    </tr>
  );
}
