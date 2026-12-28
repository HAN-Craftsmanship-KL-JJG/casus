// Pattern: shows Data Transfer Objects.
// The consistency rules that a course unit breaks, as found by the server.
import type { Violation } from "../api/types";
import { Message } from "./Message";

export function ViolationList({ violations }: { violations: Violation[] }) {
  if (violations.length === 0) {
    return null;
  }
  return (
    <Message>
      {/* The server gives its messages in English only. This tells a screen reader so. */}
      <ul lang="en">
        {violations.map(({ rule, message }) => (
          <li key={rule + message}>
            <strong>{rule}</strong> {message}
          </li>
        ))}
      </ul>
    </Message>
  );
}
