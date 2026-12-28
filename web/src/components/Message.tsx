// Pattern: none, a React component for the layout.
// A warning or an error. The role makes a screen reader read it out at once.
import type { ReactNode } from "react";

export function Message({ children }: { children: ReactNode }) {
  return (
    <div className="message" role="alert">
      {children}
    </div>
  );
}
