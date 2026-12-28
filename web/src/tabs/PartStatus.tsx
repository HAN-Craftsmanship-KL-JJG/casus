// Pattern: shows a Data Transfer Object.
// Tells below the name of a part that other course units use it too (UC07 and UC09).
// It also explains why a reused part has no fields to edit (BR7).
import { useTranslation } from "react-i18next";

import type { CourseUnitPart } from "../api/types";

export function PartStatus({ part }: { part: CourseUnitPart }) {
  const { t } = useTranslation();

  if (part.reused) {
    return <div className="label">{t("Reused from another course unit")}</div>;
  }
  if (part.shared) {
    return <div className="label">{t("Other course units can reuse this")}</div>;
  }
  return null;
}
