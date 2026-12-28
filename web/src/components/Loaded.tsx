// Pattern: none, a React component for the layout.
// Shows the data of useApi, or that it is still loading or failed.
import type { ReactNode } from "react";
import { useTranslation } from "react-i18next";

import type { State } from "../api/useApi";
import { Message } from "./Message";

interface LoadedProps<T> {
  state: State<T>;
  children: (data: T) => ReactNode;
}

export function Loaded<T>({ state, children }: LoadedProps<T>) {
  const { t } = useTranslation();

  switch (state.kind) {
    case "loading":
      return <p>{t("Loading...")}</p>;
    case "failed":
      return <Message>{state.message}</Message>;
    case "loaded":
      return children(state.data);
  }
}
