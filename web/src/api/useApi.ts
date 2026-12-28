// Pattern: uses Gateway.
// Loads data when a component appears, and again on reload.
import { useCallback, useEffect, useState } from "react";

import { type ApiCall, call } from "./call";

// One value, because three booleans would allow "loading" and "failed" at the same time.
export type State<T> =
  { kind: "loading" } | { kind: "loaded"; data: T } | { kind: "failed"; message: string };

// A new `load` function starts a new call. Define it outside the component or use useCallback.
export function useApi<T>(load: () => ApiCall<T>) {
  const [state, setState] = useState<State<T>>({ kind: "loading" });

  useEffect(() => {
    void fetchState(load).then(setState);
  }, [load]);

  // Call this after a change. It also brings in the changes of other users.
  const reload = useCallback(async () => {
    setState(await fetchState(load));
  }, [load]);

  return { state, reload };
}

async function fetchState<T>(load: () => ApiCall<T>): Promise<State<T>> {
  const result = await call(load());
  return result.ok
    ? { kind: "loaded", data: result.data }
    : { kind: "failed", message: result.message };
}
