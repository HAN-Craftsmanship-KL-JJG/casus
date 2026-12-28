// Pattern: Gateway, turns every failure of a call into a Result.
// Waits for a call to the API. A refusal, an expired login and a dead network all come back as a
// Result with a message, which saves every component a try/catch.

export type Result<T> =
  { ok: true; data: T } | { ok: false; status: number | null; message: string };

// What openapi-fetch returns.
export type ApiCall<T> = Promise<{ data?: T; error?: unknown; response: Response }>;

export async function call<T>(request: ApiCall<T>): Promise<Result<T>> {
  try {
    const { data, error, response } = await request;
    if (response.ok) {
      // A 204 has no data. T is undefined then.
      return { ok: true, data: data as T };
    }
    return { ok: false, status: response.status, message: findMessage(error, response.status) };
  } catch {
    return { ok: false, status: null, message: "The server cannot be reached." };
  }
}

function findMessage(error: unknown, status: number): string {
  if (status === 401) {
    return "The login has expired. Reload the page.";
  }
  if (typeof error === "object" && error !== null && "message" in error) {
    return String(error.message);
  }
  return `The server cannot do this (status ${String(status)}).`;
}
