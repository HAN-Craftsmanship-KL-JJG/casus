// Pattern: none, a React component for the layout.
// The heading of a page. It also tells the browser and a screen reader which page is open.
import { useEffect, useRef } from "react";

// The heading of the first page of a visit.
let firstHeading: HTMLElement | null = null;

interface PageHeadingProps {
  children: string;
  // The code of what the page shows, before its name.
  code?: string;
  // The open part of the page, such as a tab.
  part?: string;
}

export function PageHeading({ children, code, part }: PageHeadingProps) {
  const headingRef = useRef<HTMLHeadingElement>(null);

  useEffect(() => {
    document.title = [part, code, children, "ICDE"]
      .filter((text) => text !== undefined)
      .join(" - ");
  }, [children, code, part]);

  // React changes the page without a load, so the focus would stay on a link that is gone.
  // A screen reader reads the new heading out. The first page keeps the focus at the top.
  useEffect(() => {
    firstHeading ??= headingRef.current;
    // Compares the elements, because StrictMode runs this twice for the same one.
    if (headingRef.current !== firstHeading) {
      headingRef.current?.focus();
    }
  }, []);

  return (
    <h1 ref={headingRef} tabIndex={-1}>
      {code !== undefined && <span className="code">{code} </span>}
      {children}
    </h1>
  );
}
