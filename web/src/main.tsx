// Pattern: similar to Plugin, the build mode chooses the real API or the stub.
// Starts the app.
import { StrictMode } from "react";
import { createRoot } from "react-dom/client";
import { BrowserRouter } from "react-router";

import { api } from "./api/client";
import { App } from "./App";
import "./language/i18n";
import "./style.css";

// `npm run dev:stub` sets this mode.
// Vite removes the block from a normal build, and the stub with it.
if (import.meta.env.MODE === "stub") {
  const { stub } = await import("./stub/stub");
  api.use(stub);
}

const root = document.getElementById("root");
if (root === null) {
  throw new Error("Element #root is missing in index.html");
}

createRoot(root).render(
  <StrictMode>
    <BrowserRouter>
      <App />
    </BrowserRouter>
  </StrictMode>,
);
