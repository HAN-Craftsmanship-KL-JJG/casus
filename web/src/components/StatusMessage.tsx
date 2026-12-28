// Pattern: none, a React component for the layout.
// Tells a screen reader that a change is saved. Sighted users see the change itself.
import i18n from "../language/i18n";

const id = "status";

// It has to be on the page before the text comes, or a screen reader does not read it out.
export function StatusMessage() {
  return <div id={id} role="status" className="visually-hidden" />;
}

export function announceSaved() {
  const element = document.getElementById(id);
  if (element === null) {
    return;
  }
  // The same text twice is no change for a screen reader, so the old text goes away first.
  element.textContent = "";
  setTimeout(() => {
    element.textContent = i18n.t("The change is saved.");
  }, 100);
}
