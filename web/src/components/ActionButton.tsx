// Pattern: uses Gateway.
// A button that calls the API, and shows why when the server refuses.
import { type ReactNode, useState } from "react";

import { type ApiCall, call } from "../api/call";
import { BinIcon } from "./icons";
import { Message } from "./Message";
import { announceSaved } from "./StatusMessage";
import { useKeepFocus } from "./useKeepFocus";

interface ActionButtonProps {
  children: ReactNode;
  // Shown before the text. An action that cannot be undone has the bin.
  icon?: ReactNode;
  // What the button works on. A screen reader reads it after the text of the button, because
  // "Remove" alone does not tell which row it is.
  subject: string;
  // Asked before an action that cannot be undone. The button then also looks different.
  confirm?: string;
  send: () => ApiCall<unknown>;
  onDone: () => unknown;
}

export function ActionButton({
  children,
  icon,
  subject,
  confirm,
  send,
  onDone,
}: ActionButtonProps) {
  const [message, setMessage] = useState<string | null>(null);
  const rememberPlace = useKeepFocus();

  async function run(button: HTMLElement) {
    if (confirm !== undefined && !window.confirm(confirm)) {
      return;
    }
    rememberPlace(button);
    const result = await call(send());
    if (!result.ok) {
      setMessage(result.message);
      return;
    }
    setMessage(null);
    announceSaved();
    await onDone();
  }

  const isDanger = confirm !== undefined;

  return (
    <>
      <button
        type="button"
        className={isDanger ? "danger" : ""}
        onClick={(event) => void run(event.currentTarget)}
      >
        {isDanger ? <BinIcon /> : icon}
        {children}
        <span className="visually-hidden"> {subject}</span>
      </button>
      {message !== null && <Message>{message}</Message>}
    </>
  );
}
