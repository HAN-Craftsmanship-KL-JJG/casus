// Pattern: none, a React hook for the layout.
// A menu can be wider than a phone, and then scrolls sideways.
// This brings the link of the open page into sight.
import { useEffect, useRef } from "react";

export function useScrollToActive(active: string) {
  const navRef = useRef<HTMLElement>(null);

  useEffect(() => {
    const nav = navRef.current;
    const link = nav?.querySelector<HTMLElement>(".active");
    if (nav && link) {
      // Puts the link in the middle. scrollIntoView would also scroll the page itself.
      nav.scrollLeft = link.offsetLeft - nav.offsetLeft - (nav.clientWidth - link.offsetWidth) / 2;
    }
  }, [active]);

  return navRef;
}
