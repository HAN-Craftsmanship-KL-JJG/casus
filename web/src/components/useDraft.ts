// Pattern: Optimistic Offline Lock, the part in the browser (K8).
// The text that a user types in a field, until the server accepts it.
//
// Two users can edit the same field at once.
// Each change is sent with the value the user started from. If the server has a different value
// by then, it answers 409 and the user picks one of the two.
import { useState } from "react";

import { type ApiCall, call } from "../api/call";
import type { Change } from "../api/types";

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
    const result = await call(save({ field, oldValue: original, newValue: text }));
    if (result.ok) {
      await onSaved(result.data);
      cancel();
      return;
    }
    setMessage(result.message);
    if (result.status === 409) {
      await onConflict();
      setConflict(true);
    }
  }

  async function submit() {
    // A conflict waits for the choice of the user.
    if (draft === null || conflict) {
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

  return { text, message, conflict, type, cancel, submit, overwrite };
}
