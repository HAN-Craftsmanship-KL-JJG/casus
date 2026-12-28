# Deployment

How a change reaches the server.
[Server](server.md) describes the server itself.

## Environments

| Environment | Address | Branch |
| --- | --- | --- |
| Production | `https://icde.nl`, also `https://prd.icde.nl` | `main` |
| Development | `https://dev.icde.nl` | `develop` |

![Deployment diagram of ICDE](design/diagrams/deployment-diagram.svg)

The server runs three Compose projects.
doco-cd deploys all three.

| Project | Contents | Branch |
| --- | --- | --- |
| `icde-prd` | Web server, application server, document server, database | `main` |
| `icde-dev` | The same four, with their own database | `develop` |
| `infra` | Proxy (Caddy), doco-cd, Beszel, Pocket ID, OAuth2 Proxy, pgAdmin | `main` |

Only the proxy is open to the internet.
It gets the certificates and passes each name to the right container.

## From push to new version

![Sequence diagram of a deployment](diagrams/deployment-sequence.svg)

1. A pull request merges to `main` or `develop`.
2. The workflow `CI` tags the images in `ghcr.io` with the branch and the commit hash.
   It reuses the images that the pull request built and tested.
   It only builds an image again when its source files differ.
3. The workflow sends a signed message to doco-cd.
4. doco-cd checks the signature and fetches the commit.
5. doco-cd pulls the images and starts the stack.
   Only changed containers restart.

The workflow runs only when a commit changes `compose.server.yaml`, a `.doco-cd` file, `api/`,
`documentserver/`, `web/`, `db/` or `infra/`.
A change to Markdown files alone starts no run.
doco-cd also checks GitHub each hour, in case a message is lost.
An update of `infra` can replace doco-cd itself.

## Back to an earlier version

Every image also has the full commit hash as tag.
To run an earlier build, set `ICDE_TAG` in `.doco-cd.prd.yml` or `.doco-cd.dev.yml` to the hash
of that commit, and merge the change.
Set `ICDE_TAG` back to `main` or `develop` after the fix.

An earlier image does not revert the tables: the database keeps every migration that has run.
If the earlier build cannot use the new tables, add a migration that reverts the change.
See [Database](../db/README.md).

## Laptop and server

| | Laptop | Server |
| --- | --- | --- |
| File | `compose.yaml` | `compose.server.yaml` |
| Address | `http://localhost:8080` | `https://icde.nl` or `https://dev.icde.nl` |
| Images | Built on the laptop | Pulled from `ghcr.io` |
| Started by | The developer | doco-cd |

## Security

doco-cd starts whatever the Compose files say.
Whoever can change a watched branch controls the server.

- doco-cd watches only `main` and `develop`, which change only through a pull request.
- Only the job `deploy` of the workflow `CI` on those branches can use the secret
  `WEBHOOK_SECRET`.
- Only `main` and `develop` tag images with a branch, the tag that doco-cd pulls.
  A pull request pushes its images with the tag `src-<hash>` only.
  A pull request from a fork pushes nothing.
- Secrets live in GitHub and on the server, not in the repository.
- Both environments share one doco-cd, so a change on `develop` can also reach production.
  That is accepted for a prototype.

## DNS

The domain is registered at mijn.host.
The records `icde.nl` and `*.icde.nl` (A and AAAA) point to the server.
