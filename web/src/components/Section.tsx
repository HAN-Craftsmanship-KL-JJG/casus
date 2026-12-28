// Pattern: none, a React component for the layout.
// A part of a page: a title with its buttons on the same line, and the content below.
// Every tab uses it, so a button is always at the same place, next to what it works on.
import type { ReactNode } from "react";

interface SectionProps {
  title: string;
  // Such as the button to add a row.
  actions?: ReactNode;
  children: ReactNode;
}

export function Section({ title, actions, children }: SectionProps) {
  return (
    <section>
      <div className="heading">
        <h2>{title}</h2>
        <div className="actions">{actions}</div>
      </div>
      {children}
    </section>
  );
}
