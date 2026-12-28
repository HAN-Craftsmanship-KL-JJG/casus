// Pattern: none, a React component for the layout.
// A part of a page: a title, the content, and below it the button to add a row.
// Every tab uses it, so the same kind of button is always at the same place.
import type { ReactNode } from "react";

interface SectionProps {
  title: string;
  // The buttons that work on the whole part, on the line of the title.
  actions?: ReactNode;
  // The button to add a row. It is below the rows, because the new row comes there.
  // Two of these buttons are then never close to each other.
  add?: ReactNode;
  children: ReactNode;
}

export function Section({ title, actions, add, children }: SectionProps) {
  return (
    <section>
      <div className="heading">
        <h2>{title}</h2>
        <div className="actions">{actions}</div>
      </div>
      {children}
      <div className="actions">{add}</div>
    </section>
  );
}
