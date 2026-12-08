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

The browser never gets a token from Pocket ID.
It gets only an encrypted cookie, which JavaScript cannot read.
This is the pattern "Backend for Frontend" from RFC 10017, OAuth 2.0 for Browser-Based
Applications.
The RFC calls it the safest pattern for an application in the browser.

![Sequence diagram of the login to ICDE](diagrams/icde-login-sequence.svg)

## Who can log in

Only members of the group `icde` in Pocket ID.
`infra/setup.sh` makes the group.
An admin adds each user to it in Pocket ID, see [Server](server.md#monitoring-database-and-login).
A user outside the group gets the page `403 Forbidden` after the login.

## What the application gets

At every request, Caddy adds these headers before it passes the request on:

| Header | Content |
| --- | --- |
| `X-Auth-Request-User` | The fixed ID of the account in Pocket ID (the claim `sub`) |
| `X-Auth-Request-Email` | The email address |
| `X-Auth-Request-Preferred-Username` | The user name in Pocket ID |
| `X-Auth-Request-Groups` | The groups in Pocket ID, separated by commas |

Use `X-Auth-Request-User` as the key of a user in the database.
A user can change the email address and the user name, but not this ID.

The headers reach the code like this:

- `api/src/main.cpp` reads them in the function `gebruiker`, the only place that does.
- `GET /api/gebruiker` returns them as JSON (`icde::rest::makeGebruiker`).
- The React app calls `/api/gebruiker` and shows the name with a link to log out.
- `api/openapi.yaml` describes the login as the security scheme `login`, and every operation
  answers `401` without it.

Keep Drogon out of `domein` and `applicatie`, see [Layers](layers.md).
When a use case needs the user, the `rest` layer passes the ID as a plain value to the handler.

## Without a login

- A page goes to the login at Pocket ID, and after it back to the same page.
- A call to `/api/` gets status `401`.
  A `fetch` cannot follow a redirect to another site, so the API does not redirect.
  The React app then asks the user to reload the page.

The session lasts at most 12 hours.
OAuth2 Proxy renews the session at Pocket ID every 5 minutes.
A disabled account, or a user removed from the group `icde`, loses access at the next renewal.

## Log out

The link `uitloggen` in the React app opens `/oauth2/sign_out`.
OAuth2 Proxy deletes its cookie and sends the browser to the logout page of Pocket ID.
Without that second step, the next visit would log in again without a passkey.

## On a laptop

A laptop has no proxy and no login.

- `npm run dev` in `web/` passes `/api` calls on to port 8080 with a fixed development user in
  the headers, see `web/vite.config.ts`.
- A call straight to the API on port 8080 needs the headers as well:
  `curl -H 'X-Auth-Request-User: test' http://localhost:8080/api/gebruiker`.
- `docker compose up` has no login either.
  `/api/gebruiker` then answers `401`.

## Security

Each risk, with its measure:

- A browser sends its own user headers.
  Caddy removes all `X-Auth-Request-*` headers before it asks OAuth2 Proxy.
- A request skips the proxy.
  Only `web` reaches the API, and only containers on the network `proxy` reach `web`.
- Another site sends a change with the cookie (CSRF).
  `web/Caddyfile` refuses a change unless the browser marks it `Sec-Fetch-Site: same-origin`.
- A login on `dev.icde.nl` opens `icde.nl`.
  The cookie name starts with `__Host-`, so the browser keeps one cookie per site.
- Someone reads the cookie.
  The cookie is `HttpOnly`, `Secure` and encrypted with `ICDE_COOKIE_SECRET`.
- Someone intercepts a code from Pocket ID.
  OAuth2 Proxy uses PKCE (`S256`) and a client secret.

Three rules keep these measures working:

- Keep Caddy at version 2.11.2 or later.
  Older versions pass a user header from the browser on when OAuth2 Proxy does not set it
  (CVE-2026-30851).
- Do not turn on the OAuth2 Proxy options that skip the login for some requests, such as
  `skip_auth_routes`, `skip_auth_regex` or `trusted_ips`.
  Several bugs in 2025 and 2026 let requests past the login through these options.
- Do not publish the port of `web` or `api` on the server.

`Sec-Fetch-Site: same-origin` also blocks a change from `dev.icde.nl` to `icde.nl`.
`SameSite` on the cookie does not, because both names belong to the same site `icde.nl`.
A script or `curl` that sends a change must set this header itself.

One risk remains.
A container on the network `proxy`, such as pgAdmin, can reach `web` without Caddy and set the
headers itself.
That needs a container that is already broken into, so a prototype accepts it.

## Settings

| What | Where |
| --- | --- |
| OAuth2 Proxy | `oauth2-proxy` in `infra/compose.yaml` |
| The check at every request | The snippet `login` in `infra/Caddyfile` |
| The client and the group `icde` in Pocket ID | `infra/setup.sh` |
| `ICDE_OIDC_SECRET` and `ICDE_COOKIE_SECRET` | `/srv/infra/.env`, see [Server](server.md#secrets) |
| The check against changes from other sites | `web/Caddyfile` |
| The development user | `web/vite.config.ts` |
