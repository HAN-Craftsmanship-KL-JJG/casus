// Pattern: none, a React component for the layout.
// A table with a heading per column, or a sentence when there are no rows.
import type { ReactElement } from "react";

interface TableProps {
  columns: string[];
  rows: ReactElement[];
  empty: string;
}

export function Table({ columns, rows, empty }: TableProps) {
  if (rows.length === 0) {
    return <p>{empty}</p>;
  }
  return (
    <div className="table-box">
      <table>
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
