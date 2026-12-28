// Pattern: uses Gateway.
// The buttons to share (UC09) and remove a part. PartStatus shows if a part is shared.
// Of a reused part, only the reference goes (UC07, 1A).
// They work for all four kinds of part, because each one is a CourseUnitPart (D2).
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import type { CourseUnitPart } from "../api/types";
import { ActionButton } from "../components/ActionButton";
import { ShareIcon } from "../components/icons";
import type { CourseUnitProps } from "./tab";

type PartActionsProps = CourseUnitProps & {
  part: CourseUnitPart;
  // The kinds of part have no shared field for a name.
  name: string;
};

export function PartActions({ courseUnit, reload, part, name }: PartActionsProps) {
  const { t } = useTranslation();
  const params = { path: { code: courseUnit.code, partId: part.id } };
  const canShare = !part.shared && !part.reused;

  return (
    <div className="actions">
      {canShare && (
        <ActionButton
          subject={name}
          icon={<ShareIcon />}
          roles={["programme-coordinator"]}
          send={() => api.PUT("/api/course-units/{code}/parts/{partId}/shared", { params })}
          onDone={reload}
        >
          {t("Share")}
        </ActionButton>
      )}
      {part.reused ? (
        <ActionButton
          subject={name}
          confirm={t("Remove this reference? The original stays in its own course unit.")}
          send={() => api.DELETE("/api/course-units/{code}/reused-parts/{partId}", { params })}
          onDone={reload}
        >
          {t("Remove reference")}
        </ActionButton>
      ) : (
        <ActionButton
          subject={name}
          confirm={t("Remove this part?")}
          send={() => api.DELETE("/api/course-units/{code}/parts/{partId}", { params })}
          onDone={reload}
        >
          {t("Remove")}
        </ActionButton>
      )}
    </div>
  );
}
