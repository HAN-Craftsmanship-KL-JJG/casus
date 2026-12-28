// Pattern: Optimistic Offline Lock, the part in the browser (K8).
// The text that a user types in a field, until the server accepts it.
//
// Two users can edit the same field at once.
// Each change is sent with the value the user started from. If the server has a different value
// by then, it answers 409 and the user picks one of the two.
import { useState } from "react";

import { type ApiCall, call } from "../api/call";
import type { Change } from "../api/types";
import { announceSaved } from "./StatusMessage";

export interface DraftOptions<T> {
  // The name of the field in the contract.
  field: string;
  value: string | number;
  save: (change: Change) => ApiCall<T>;
  onSaved: (data: T) => unknown;
  // Has to load the value of the other user.
  onConflict: () => unknown;
}

interface Draft {
  original: string;
  text: string;
}

export function useDraft<T>({ field, value, save, onSaved, onConflict }: DraftOptions<T>) {
  const saved = String(value);
  const [draft, setDraft] = useState<Draft | null>(null);
  const [message, setMessage] = useState<string | null>(null);
  const [conflict, setConflict] = useState(false);
  const [sending, setSending] = useState(false);
  const text = draft?.text ?? saved;

  function type(newText: string) {
    setDraft({ original: draft?.original ?? saved, text: newText });
  }

  function cancel() {
    setDraft(null);
    setMessage(null);
    setConflict(false);
  }

  async function send(original: string) {
    setSending(true);
    const result = await call(save({ field, oldValue: original, newValue: text }));
    if (result.ok) {
      announceSaved();
      await onSaved(result.data);
      cancel();
      setSending(false);
      return;
    }
    setMessage(result.message);
    if (result.status === 409) {
      await onConflict();
      setConflict(true);
    }
    setSending(false);
  }

  async function submit() {
    // A conflict waits for the choice of the user.
    // Leaving the field while it is sending must not send the change twice.
    if (draft === null || conflict || sending) {
      return;
    }
    if (draft.text === draft.original) {
      cancel();
      return;
    }
    await send(draft.original);
  }

  // Sends the text again, now as a change of the newest value.
  async function overwrite() {
    setConflict(false);
    await send(saved);
  }

  // An open draft has input that the server has not accepted yet.
  return {
    isOpen: draft !== null,
    text,
    message,
    conflict,
    sending,
    type,
    cancel,
    submit,
    overwrite,
  };
}
