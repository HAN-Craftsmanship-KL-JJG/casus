// Pattern: none, a React component for the layout.
// A table with a heading per column, or a sentence when there are no rows.
// On a phone, style.css shows each row as a card.
import type { CSSProperties, ReactElement } from "react";
import { useTranslation } from "react-i18next";

interface TableProps {
  columns: string[];
  rows: ReactElement[];
  empty: string;
  // Adds a last column for the buttons of a row.
  // It is at the right edge, so the buttons of all tables on a page line up.
  hasActions?: boolean;
  // The width of each column in CSS, for tables below each other that have to line up.
  // Without it, the browser chooses the widths from the texts.
  widths?: string[];
}

export function Table({ columns, rows, empty, hasActions = false, widths }: TableProps) {
  const { t } = useTranslation();
  const headings = hasActions ? [...columns, t("Actions")] : columns;

  if (rows.length === 0) {
    return <p>{empty}</p>;
  }
  // A card has the heading of the column before each value.
  // CSS variables bring the headings there, so the rows need no change.
  const labels = Object.fromEntries(
    headings.map((column, index) => [`--label-${String(index + 1)}`, JSON.stringify(column)]),
  ) as CSSProperties;

  return (
    <div className={hasActions ? "table-box has-actions" : "table-box"}>
      <table style={labels}>
        <colgroup>
          {widths?.map((width, index) => (
            <col key={columns[index]} style={{ width }} />
          ))}
        </colgroup>
        <thead>
          <tr>
            {headings.map((column) => (
              <th key={column}>{column}</th>
            ))}
          </tr>
        </thead>
        <tbody>{rows}</tbody>
      </table>
    </div>
  );
}
