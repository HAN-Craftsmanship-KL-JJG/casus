import { useEffect, useState } from "react";

import { api } from "./api/client";
import type { components } from "./api/schema";

type Status = components["schemas"]["Status"];
type Programme = components["schemas"]["Programme"];
type User = components["schemas"]["User"];

type State<T> = { kind: "loading" } | { kind: "loaded"; data: T } | { kind: "failed" };

// The calls to the API. They are outside the components, so useApi gets the same function on
// every render and calls it only once.
const loadStatus = () => api.GET("/api/status");
const loadProgrammes = () => api.GET("/api/programmes");
const loadUser = () => api.GET("/api/user");

// Logs out of ICDE, then of Pocket ID, so the next visit asks for the passkey again.
const logoutUrl =
  "/oauth2/sign_out?rd=" + encodeURIComponent("https://auth.icde.nl/api/oidc/end-session");

// Calls the API once, when the component appears.
// An answer without data, such as a 500, shows as failed.
function useApi<T>(load: () => Promise<{ data?: T }>): State<T> {
  const [state, setState] = useState<State<T>>({ kind: "loading" });

  useEffect(() => {
    load()
      .then(({ data }) => {
        setState(data === undefined ? { kind: "failed" } : { kind: "loaded", data });
      })
      .catch(() => {
        setState({ kind: "failed" });
      });
  }, [load]);

  return state;
}

export function App() {
  const status = useApi(loadStatus);
  const programmes = useApi(loadProgrammes);
  const user = useApi(loadUser);

  return (
    <main>
      <h1>ICDE</h1>
      <p>Integrated Course Design Environment</p>
      <p>Deze applicatie is in ontwikkeling.</p>
      <Login state={user} />
      <StatusList state={status} />
      <ProgrammeList state={programmes} />
    </main>
  );
}

// Status 401 shows as failed. On the server the login has expired, and a reload logs in again.
// `docker compose up` on a laptop has no login, so there it always fails. See docs/login.md.
function Login({ state }: { state: State<User> }) {
  if (state.kind === "loading") {
    return null;
  }
  if (state.kind === "failed") {
    return (
      <p>
        Niet ingelogd. Laad de pagina opnieuw om in te loggen. Met docker compose op een laptop is
        er geen login.
      </p>
    );
  }
  return (
    <p>
      Ingelogd als {state.data.name} (<a href={logoutUrl}>uitloggen</a>)
    </p>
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

function ProgrammeList({ state }: { state: State<Programme[]> }) {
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
        {state.data.map((programme) => (
          <li key={programme.name}>{programme.name}</li>
        ))}
      </ul>
    </section>
  );
}
