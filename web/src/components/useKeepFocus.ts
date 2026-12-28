// Pattern: none, a React hook for the keyboard focus.
// A button can disappear by its own action, such as Remove in a row of a table.
// The focus would then go back to the top of the page. This moves it to the heading above.
import { useEffect, useRef } from "react";

export function useKeepFocus() {
  const headingsAbove = useRef<HTMLElement[]>([]);

  // React runs this after it takes the button off the page.
  useEffect(
    () => () => {
      // The user can be somewhere else by now.
      if (document.activeElement !== document.body) {
        return;
      }
      // The nearest heading can be gone too, when the action removes a whole section.
      const heading = headingsAbove.current.findLast(({ isConnected }) => isConnected);
      if (heading !== undefined) {
        heading.tabIndex = -1;
        // The user stays at the same place in a long list.
        heading.focus({ preventScroll: true });
      }
    },
    [],
  );

  // Call this before the action, while the button is still on the page.
  return function rememberPlace(button: HTMLElement) {
    headingsAbove.current = [
      ...document.querySelectorAll<HTMLElement>("main :is(h1, h2, h3):not(dialog *)"),
    ].filter(
      (heading) =>
        (heading.compareDocumentPosition(button) & Node.DOCUMENT_POSITION_FOLLOWING) !== 0,
    );
  };
}
