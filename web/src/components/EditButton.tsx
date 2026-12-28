// Pattern: none, a React component for the layout.
// Unlocks and locks the fields of a page, so nobody changes one by accident.
import { useTranslation } from "react-i18next";

import { CheckIcon, PencilIcon } from "./icons";
import { developer, type Role, useHasRole } from "./useHasRole";

interface EditButtonProps {
  isEditing: boolean;
  // The roles that can change something on the page.
  roles: Role[];
  onChange: (isEditing: boolean) => void;
}

// It says "Done" and not "Save", because each field already saves when the user leaves it.
export function EditButton({ isEditing, roles, onChange }: EditButtonProps) {
  const { t } = useTranslation();
  const isAllowed = useHasRole(roles);

  if (!isAllowed) {
    return null;
  }

  return (
    <button
      type="button"
      className={isEditing ? "primary" : ""}
      onClick={() => {
        onChange(!isEditing);
      }}
    >
      {isEditing ? <CheckIcon /> : <PencilIcon />}
      {isEditing ? t("Done") : t("Edit")}
    </button>
  );
}

export function EditHint({ roles = developer }: { roles?: Role[] }) {
  const { t } = useTranslation();
  const isAllowed = useHasRole(roles);

  // A coordinator can share a part, but has no fields.
  if (!isAllowed) {
    return null;
  }

  return <p className="label">{t("A change is saved when you leave the field.")}</p>;
}
