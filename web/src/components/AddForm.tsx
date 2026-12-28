// Pattern: uses Gateway.
// A form that adds something through the API.
// It only checks for empty required fields. The business rules run on the server (S1).
import { type ReactNode, type SubmitEvent, useState } from "react";
import { useTranslation } from "react-i18next";

import { type ApiCall, call } from "../api/call";
import { FormValues } from "./FormValues";
import { Message } from "./Message";
import { announceSaved } from "./StatusMessage";

interface AddFormProps<T> {
  title: string;
  // For a form next to a more important one.
  secondary?: boolean;
  children: ReactNode;
  send: (form: FormValues) => ApiCall<T>;
  onSaved: (data: T) => unknown;
}

export function AddForm<T>({ title, secondary = false, children, send, onSaved }: AddFormProps<T>) {
  const { t } = useTranslation();
  const [message, setMessage] = useState<string | null>(null);

  async function submit(event: SubmitEvent<HTMLFormElement>) {
    event.preventDefault();
    const form = event.currentTarget;
    const result = await call(send(new FormValues(form)));
    if (!result.ok) {
      // The input stays in the form for a second try (UC04 and UC11, flow 4A).
      setMessage(result.message);
      return;
    }
    setMessage(null);
    form.reset();
    announceSaved();
    await onSaved(result.data);
  }

  return (
    <details>
      <summary className={secondary ? "add" : "add primary"}>{title}</summary>
      <form onSubmit={(event) => void submit(event)}>
        {children}
        {message !== null && <Message>{message}</Message>}
        <button type="submit" className="primary">
          {t("Save")}
        </button>
      </form>
    </details>
  );
}
