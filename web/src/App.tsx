import { useEffect, useState } from "react";

interface Status {
  name: string;
  version: string;
}

interface Opleiding {
  naam: string;
}

type State<T> = { kind: "loading" } | { kind: "loaded"; data: T } | { kind: "failed" };

// Fetches JSON from the API once, when the component appears.
function useApi<T>(url: string): State<T> {
  const [state, setState] = useState<State<T>>({ kind: "loading" });

  useEffect(() => {
    fetch(url)
      .then((response) => {
        if (!response.ok) {
          throw new Error(`${url} answers ${String(response.status)}`);
        }
        return response.json() as Promise<T>;
      })
      .then((data) => {
        setState({ kind: "loaded", data });
      })
      .catch(() => {
        setState({ kind: "failed" });
      });
  }, [url]);

  return state;
}

export function App() {
  const status = useApi<Status>("/api/status");
  const opleidingen = useApi<Opleiding[]>("/api/opleidingen");

  return (
    <main>
      <h1>ICDE</h1>
      <p>Integrated Course Design Environment</p>
      <p>Deze applicatie is in ontwikkeling.</p>
      <StatusList state={status} />
      <OpleidingList state={opleidingen} />
    </main>
  );
}

function StatusList({ state }: { state: State<Status> }) {
  if (state.kind === "loading") {
    return <p>Status ophalen...</p>;
  }
  if (state.kind === "failed") {
    return <p>De applicatieserver geeft geen antwoord.</p>;
  }
  const { data: status } = state;
  return (
    <dl>
      <dt>Applicatieserver</dt>
      <dd>
        {status.name} {status.version}
      </dd>
    </dl>
  );
}

function OpleidingList({ state }: { state: State<Opleiding[]> }) {
  if (state.kind === "loading") {
    return <p>Opleidingen ophalen...</p>;
  }
  if (state.kind === "failed") {
    return <p>De opleidingen zijn niet op te halen.</p>;
  }
  if (state.data.length === 0) {
    return <p>Er zijn nog geen opleidingen.</p>;
  }
  return (
    <section>
      <h2>Opleidingen</h2>
      <ul>
        {state.data.map((opleiding) => (
          <li key={opleiding.naam}>{opleiding.naam}</li>
        ))}
      </ul>
    </section>
  );
}
