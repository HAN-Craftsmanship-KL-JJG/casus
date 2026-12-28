// Pattern: none, a React component for the layout.
// Tells for a few seconds that a change is saved. A screen reader reads it out.
import i18n from "../language/i18n";

const id = "status";
let timer: number | undefined;

// It has to be on the page before the text comes, or a screen reader does not read it out.
export function StatusMessage() {
  return <div id={id} role="status" className="status" />;
}

export function announceSaved() {
  const element = document.getElementById(id);
  if (element === null) {
    return;
  }
  // The same text twice is no change for a screen reader, so the old text goes away first.
  element.textContent = "";
  // A second change within a few seconds starts the time again.
  window.clearTimeout(timer);
  timer = window.setTimeout(() => {
    element.textContent = i18n.t("The change is saved.");
    timer = window.setTimeout(() => {
      element.textContent = "";
    }, 3000);
  }, 100);
}
