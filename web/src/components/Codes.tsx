// Pattern: none, a React component for the layout.
// One or more codes, such as "OOSE-1, OOSE-2".
// A browser breaks a line after a hyphen, so each code gets an element that keeps it whole.
import { Fragment } from "react";

export function Codes({ codes }: { codes: string[] }) {
  return codes.map((code, index) => (
    <Fragment key={code}>
      {index > 0 && ", "}
      <span className="code">{code}</span>
    </Fragment>
  ));
}
