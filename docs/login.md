# Login

How a user logs in to ICDE, and how the code knows who is logged in.

## Overview

ICDE has no login code of its own.
Three programs on the server do the login:

| Program | Where | Task |
| --- | --- | --- |
| Pocket ID | <https://auth.icde.nl> | Holds the accounts, with login by passkey |
| OAuth2 Proxy | `oauth2-proxy` in `infra/` | Logs in at Pocket ID, keeps the session in a cookie |
| Caddy | `proxy` in `infra/` | Asks OAuth2 Proxy at every request, passes the user on |

The browser gets only an encrypted cookie, never a token.
This is the pattern "Backend for Frontend" from RFC 10017.

![Sequence diagram of the login to ICDE](diagrams/icde-login-sequence.svg)

## Who can log in

Members of the group `icde` or `developers` in Pocket ID.
[Accounts](server.md#accounts) explains the groups and how to add a user.

## What the application gets

At every request, Caddy adds these headers:

| Header | Content |
| --- | --- |
| `X-Auth-Request-User` | The fixed ID of the account in Pocket ID (the claim `sub`) |
| `X-Auth-Request-Email` | The email address |
| `X-Auth-Request-Preferred-Username` | The user name in Pocket ID |
| `X-Auth-Request-Groups` | The groups in Pocket ID, separated by commas |

Use `X-Auth-Request-User` as the key of a user in the database, because it never changes.
Only the function `gebruiker` in `api/src/main.cpp` reads the headers.
`GET /api/gebruiker` returns them as JSON, and the React app shows the name.
When a use case needs the user, the `rest` layer passes the ID as a plain value to the handler.

## Without a login

- A page goes to the login at Pocket ID, and after it back to the same page.
- A call to `/api/` gets status `401`, because a `fetch` cannot follow a redirect to another site.

A session lasts at most 12 hours.
OAuth2 Proxy checks the account at Pocket ID every 5 minutes, so a removed user loses access
within 5 minutes.

The link `uitloggen` logs out of OAuth2 Proxy and then of Pocket ID.

## On a laptop

A laptop has no login.

- `npm run dev` in `web/` adds a fixed development user to `/api` calls, see `web/vite.config.ts`.
- A call straight to the API needs the header:
  `curl -H 'X-Auth-Request-User: test' http://localhost:8080/api/gebruiker`.
- `docker compose up` adds no user, so `/api/gebruiker` answers `401`.

## Settings

| What | Where |
| --- | --- |
| OAuth2 Proxy | `oauth2-proxy` in `infra/compose.yaml` |
| The check at every request | The snippet `login` in `infra/Caddyfile` |
| The client `icde`, the groups and who may log in to what | `infra/setup.sh` |
| `ICDE_OIDC_SECRET` and `ICDE_COOKIE_SECRET` | `/srv/infra/.env`, see [Server](server.md#secrets) |
| The check against changes from other sites | `web/Caddyfile` |
| The development user | `web/vite.config.ts` |
