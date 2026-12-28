// Pattern: none, starts the app.
import { StrictMode } from "react";
import { createRoot } from "react-dom/client";
import { BrowserRouter } from "react-router";

import { App } from "./App";
import "./language/i18n";
import "./style.css";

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
