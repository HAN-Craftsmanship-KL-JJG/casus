// Pattern: uses Gateway.
// A button that calls the API, and shows why when the server refuses.
import { type ReactNode, useState } from "react";

import { type ApiCall, call } from "../api/call";
import { Message } from "./Message";

interface ActionButtonProps {
  children: ReactNode;
  // Asked before an action that cannot be undone.
  confirm?: string;
  send: () => ApiCall<unknown>;
  onDone: () => unknown;
}

export function ActionButton({ children, confirm, send, onDone }: ActionButtonProps) {
  const [message, setMessage] = useState<string | null>(null);

  async function run() {
    if (confirm !== undefined && !window.confirm(confirm)) {
      return;
    }
    const result = await call(send());
    if (!result.ok) {
      setMessage(result.message);
      return;
    }
    setMessage(null);
    await onDone();
  }

  return (
    <>
      <button type="button" onClick={() => void run()}>
        {children}
      </button>
      {message !== null && <Message>{message}</Message>}
    </>
  );
}
