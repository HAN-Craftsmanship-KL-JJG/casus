// Pattern: none, a React component for the layout.
// A table with a heading per column, or a sentence when there are no rows.
// On a phone, style.css shows each row as a card.
import type { CSSProperties, ReactElement } from "react";

interface TableProps {
  columns: string[];
  rows: ReactElement[];
  empty: string;
}

export function Table({ columns, rows, empty }: TableProps) {
  if (rows.length === 0) {
    return <p>{empty}</p>;
  }
  // A card has the heading of the column before each value.
  // CSS variables bring the headings there, so the rows need no change.
  const labels = Object.fromEntries(
    columns.map((column, index) => [`--label-${String(index + 1)}`, JSON.stringify(column)]),
  ) as CSSProperties;

  return (
    <div className="table-box">
      <table style={labels}>
        <thead>
          <tr>
            {columns.map((column) => (
              <th key={column}>{column}</th>
            ))}
          </tr>
        </thead>
        <tbody>{rows}</tbody>
      </table>
    </div>
  );
}
