// Pattern: uses Gateway.
// The criteria of a lesson or an assessment (UC04 and UC11), with a checkbox for each criterion
// of the course unit while the user edits.
// Each click saves one link, so two users can change other criteria at the same time (K12).
import { useState } from "react";
import { useTranslation } from "react-i18next";

import { type ApiCall, call } from "../api/call";
import type { CourseUnit, Violation } from "../api/types";
import { Codes } from "../components/Codes";
import { Message } from "../components/Message";
import { announceSaved } from "../components/StatusMessage";
import { developer, useHasRole } from "../components/useHasRole";

interface CriterionLinksProps {
  courseUnit: CourseUnit;
  criterionCodes: string[];
  isEditing: boolean;
  add: (criterionCode: string) => ApiCall<Violation[]>;
  remove: (criterionCode: string) => ApiCall<Violation[]>;
  onSaved: (violations: Violation[]) => Promise<void>;
}

export function CriterionLinks({
  courseUnit,
  criterionCodes,
  isEditing,
  add,
  remove,
  onSaved,
}: CriterionLinksProps) {
  const { t } = useTranslation();
  const [message, setMessage] = useState<string | null>(null);
  const isAllowed = useHasRole(developer);
  const criteria = courseUnit.dimensions.flatMap((dimension) => dimension.criteria);

  async function change(criterionCode: string, isLinked: boolean) {
    const result = await call(isLinked ? add(criterionCode) : remove(criterionCode));
    if (!result.ok) {
      setMessage(result.message);
      return;
    }
    setMessage(null);
    announceSaved();
    await onSaved(result.data);
  }

  if (!isEditing || !isAllowed || criteria.length === 0) {
    return <Codes codes={criterionCodes} />;
  }
  return (
    <fieldset>
      <legend className="visually-hidden">{t("Criteria")}</legend>
      {criteria.map(({ code, name }) => (
        <label key={code} className="checkbox">
          <input
            type="checkbox"
            checked={criterionCodes.includes(code)}
            onChange={(event) => void change(code, event.target.checked)}
          />
          {code} {name}
        </label>
      ))}
      {message !== null && <Message>{message}</Message>}
    </fieldset>
  );
}
