// Pattern: uses Gateway.
// A button that opens a form in a dialog, to add something through the API.
// The dialog of the browser itself handles the focus and the Escape key.
// It only checks for empty required fields. The business rules run on the server (S1).
import { type ReactNode, type SubmitEvent, useRef, useState } from "react";
import { useTranslation } from "react-i18next";

import { type ApiCall, call } from "../api/call";
import { FormValues } from "./FormValues";
import { PlusIcon } from "./icons";
import { Message } from "./Message";
import { announceSaved } from "./StatusMessage";
import { developer, type Role, useHasRole } from "./useHasRole";

interface AddFormProps<T> {
  title: string;
  // Without one of these roles, the user does not see it.
  // They are equal to the roles of the call in api/openapi.yaml.
  roles?: Role[];
  children: ReactNode;
  send: (form: FormValues) => ApiCall<T>;
  onSaved: (data: T) => unknown;
}

export function AddForm<T>({ title, roles = developer, children, send, onSaved }: AddFormProps<T>) {
  const { t } = useTranslation();
  const [message, setMessage] = useState<string | null>(null);
  const isAllowed = useHasRole(roles);
  const dialogRef = useRef<HTMLDialogElement>(null);
  const formRef = useRef<HTMLFormElement>(null);

  async function submit(event: SubmitEvent<HTMLFormElement>) {
    event.preventDefault();
    const result = await call(send(new FormValues(event.currentTarget)));
    if (!result.ok) {
      // The input stays in the form for a second try (UC04 and UC11, flow 4A).
      setMessage(result.message);
      return;
    }
    dialogRef.current?.close();
    announceSaved();
    await onSaved(result.data);
  }

  // Runs after saving, after Cancel and after the Escape key.
  function clear() {
    formRef.current?.reset();
    setMessage(null);
  }

  if (!isAllowed) {
    return null;
  }

  return (
    <>
      <button type="button" onClick={() => dialogRef.current?.showModal()}>
        <PlusIcon />
        {title}
      </button>
      <dialog ref={dialogRef} aria-label={title} onClose={clear}>
        <h2>{title}</h2>
        <form ref={formRef} onSubmit={(event) => void submit(event)}>
          {children}
          {message !== null && <Message>{message}</Message>}
          <div className="actions">
            <button type="button" onClick={() => dialogRef.current?.close()}>
              {t("Cancel")}
            </button>
            <button type="submit" className="primary">
              {t("Save")}
            </button>
          </div>
        </form>
      </dialog>
    </>
  );
}
