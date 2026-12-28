// Pattern: uses Optimistic Offline Lock, through useDraft.
// A field that saves when the user leaves it. Escape brings the old value back.
import { type ChangeEvent, type KeyboardEvent, useRef } from "react";
import { useTranslation } from "react-i18next";

import { Message } from "./Message";
import { type DraftOptions, useDraft } from "./useDraft";

interface EditableFieldProps<T> extends DraftOptions<T> {
  label: string;
  // For a part of another course unit (BR7).
  readOnly?: boolean;
}

export function EditableField<T>({ readOnly = false, ...field }: EditableFieldProps<T>) {
  return readOnly ? <span>{field.value}</span> : <DraftField {...field} />;
}

function DraftField<T>({ label, ...options }: DraftOptions<T> & { label: string }) {
  const draft = useDraft(options);
  // The field is one of the two elements, depending on the type of the value.
  const elementRef = useRef<HTMLInputElement & HTMLTextAreaElement>(null);

  function pressKey(event: KeyboardEvent<HTMLElement>) {
    if (event.key === "Escape") {
      draft.cancel();
    }
    // Enter leaves the field, which saves it. Shift+Enter starts a new line.
    if (event.key === "Enter" && !event.shiftKey) {
      event.preventDefault();
      event.currentTarget.blur();
    }
  }

  const input = {
    ref: elementRef,
    "aria-label": label,
    className: "editable",
    value: draft.text,
    // Input during the call would be lost when the answer comes.
    readOnly: draft.sending,
    onBlur: () => void draft.submit(),
    onChange: (event: ChangeEvent<HTMLInputElement | HTMLTextAreaElement>) => {
      draft.type(event.target.value);
    },
    onKeyDown: pressKey,
  };

  return (
    <>
      {typeof options.value === "number" ? (
        <input type="number" {...input} />
      ) : (
        <textarea rows={1} {...input} />
      )}
      {draft.message !== null && <Message>{draft.message}</Message>}
      {draft.conflict && (
        <ConflictChoice
          newest={options.value}
          // The buttons disappear after the choice, so the focus goes back to the field.
          onKeep={() => {
            elementRef.current?.focus();
            draft.cancel();
          }}
          onOverwrite={() => {
            elementRef.current?.focus();
            void draft.overwrite();
          }}
        />
      )}
    </>
  );
}

interface ConflictChoiceProps {
  newest: string | number;
  onKeep: () => void;
  onOverwrite: () => void;
}

function ConflictChoice({ newest, onKeep, onOverwrite }: ConflictChoiceProps) {
  const { t } = useTranslation();

  return (
    <div className="actions">
      <span>
        {t("Newest value:")} <strong>{newest}</strong>
      </span>
      <button type="button" onClick={onKeep}>
        {t("Keep newest value")}
      </button>
      <button type="button" onClick={onOverwrite}>
        {t("Save my input")}
      </button>
    </div>
  );
}
