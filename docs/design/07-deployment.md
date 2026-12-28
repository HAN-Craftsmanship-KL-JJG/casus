# Deployment

This chapter shows where the programs of ICDE run.

![Deployment diagram of ICDE](diagrams/deployment-diagram.svg)

Each program from [level 1](05-building-blocks.md#level-1-programs) of the building blocks is a
container.
The web server with Caddy serves the user interface and passes `/api` on to the application server.
One server runs two environments, each with the four containers and its own database.

| Environment | Address | Branch |
| --- | --- | --- |
| Production (prd) | `https://icde.nl` | `main` |
| Development (dev) | `https://dev.icde.nl` | `develop` |

- Only the proxy is open to the internet.
  It handles HTTPS and sends each address to the web server of the right environment.
- The application server, the document server and the database can be reached only within their own
  environment.
  pgAdmin is the only exception: the management program for the database, behind a login.
- After a merge to `main` or `develop`, the workflow CI builds the images and puts them on
  `ghcr.io`.
  Then the workflow reports the new version to doco-cd, which gets the images and deploys them.
- From `main`, doco-cd also deploys the fixed part `infra`: the proxy, the login and doco-cd
  itself.
- A developer starts the same four containers on a laptop with `compose.yaml`.
