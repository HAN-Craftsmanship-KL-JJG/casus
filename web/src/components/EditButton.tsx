// Pattern: none, a React component for the layout.
// Unlocks and locks the fields of a page, so nobody changes one by accident.
import { useTranslation } from "react-i18next";

import { CheckIcon, PencilIcon } from "./icons";

interface EditButtonProps {
  isEditing: boolean;
  onChange: (isEditing: boolean) => void;
}

// It says "Done" and not "Save", because each field already saves when the user leaves it.
export function EditButton({ isEditing, onChange }: EditButtonProps) {
  const { t } = useTranslation();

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

export function EditHint() {
  const { t } = useTranslation();

  return <p className="label">{t("A change is saved when you leave the field.")}</p>;
}
