// Pattern: uses Gateway.
// The buttons to share (UC09) and remove a part.
// They work for all four kinds of part, because each one is a CourseUnitPart (D2).
import { api } from "../api/client";
import type { CourseUnitPart } from "../api/types";
import { ActionButton } from "../components/ActionButton";
import type { TabProps } from "./tab";

export function PartActions({ courseUnit, reload, part }: TabProps & { part: CourseUnitPart }) {
  const params = { path: { code: courseUnit.code, partId: part.id } };
  const canShare = !part.shared && !part.reused;

  return (
    <div className="actions">
      {part.reused && <span className="label">Reused</span>}
      {part.shared && !part.reused && <span className="label">Shared</span>}
      {canShare && (
        <ActionButton
          send={() => api.PUT("/api/course-units/{code}/parts/{partId}/shared", { params })}
          onDone={reload}
        >
          Share
        </ActionButton>
      )}
      <ActionButton
        confirm="Remove this part?"
        send={() => api.DELETE("/api/course-units/{code}/parts/{partId}", { params })}
        onDone={reload}
      >
        Remove
      </ActionButton>
    </div>
  );
}
