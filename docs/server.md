# Server

The server that runs ICDE, and the files that belong to it.
[Deployment](deployment.md) describes how a change reaches it.

## Files

| File | Purpose |
| --- | --- |
| `compose.yaml` | The stack on a laptop |
| `compose.server.yaml` | The stack on the server, once per environment |
| `db/migrations/` | The tables, see [Database](../db/README.md) |
| `.doco-cd.prd.yml` | doco-cd settings for `main`: production and `infra` |
| `.doco-cd.dev.yml` | doco-cd settings for `develop`: development |
| `infra/compose.yaml` | Proxy, doco-cd, Beszel, Pocket ID, OAuth2 Proxy and pgAdmin |
| `infra/Caddyfile` | Which name the proxy passes to which container |
| `infra/setup.sh` | Connects Beszel, pgAdmin and ICDE to Pocket ID |
| `infra/pgadmin-servers.json` | The two databases that pgAdmin shows |
| `.github/workflows/ci.yml` | Builds the images and tells doco-cd |

Four things to know:

- The service `db-upgrade` runs before the database starts.
  After a new major version of PostgreSQL, it upgrades the data with `pg_upgrade`.
  Give it the same version as the service `db`, also when Dependabot raises only one of them.
  The job `upgrade` in `CI` starts the database of `main` and then the new version on the same
  data, so a pull request shows a failing upgrade before the deploy.
- The service `schema` runs the new migrations at every start, before the api starts.
  A failing migration stops the deploy: the api does not start.
- The database password is in the Compose files.
  That is accepted while the database holds no real data.
- Store data in a named volume, never in a relative bind mount such as `./data`.
  doco-cd runs each commit from a fresh copy of the repository, so that data is lost.

## The server

| | |
| --- | --- |
| Provider | mijn.host, VPS size S: 1 core, 4 GB memory, 20 GB disk |
| Operating system | Debian 13 |
| Clock | UTC |

| Setting | Value | File on the server |
| --- | --- | --- |
| SSH | Keys only, no passwords | `/etc/ssh/sshd_config.d/00-keys-only.conf` |
| fail2ban | One hour block after five failed SSH logins | `/etc/fail2ban/jail.d/icde.conf` |
| Firewall | From the internet only SSH, HTTP and HTTPS | `/etc/nftables.conf` |
| Docker | Engine and Compose from Docker's repository | `/etc/apt/sources.list.d/` |
| Container logs | At most 3 files of 10 MB per container | `/etc/docker/daemon.json` |
| IPv6 | On for containers and the network `proxy` | `/etc/docker/daemon.json` |
| Updates | Daily, for Debian and Docker | `/etc/apt/apt.conf.d/52unattended-upgrades-icde` |
| Restart | At 04:00 UTC when an update needs it | The same file |
| Secrets | Readable by root only | `/srv/infra/.env` |

A restart or a Docker update takes the sites down for about a minute.

The firewall is the nftables table `inet host-firewall`.
It lets in TCP ports 22, 80 and 443, and UDP port 443 for HTTP/3.
Traffic between containers, and from containers to the server, stays open.
A port that a Compose file publishes stays closed to the internet, unless it is 80 or 443.
Docker and fail2ban keep their own tables.
For that reason, `/etc/nftables.conf` has no `flush ruleset`, and
`/etc/systemd/system/nftables.service.d/icde.conf` makes `systemctl stop nftables` remove only
`host-firewall`.
Check a change with `nft -c -f /etc/nftables.conf` and load it with `systemctl reload nftables`.

The proxy passes each name to one container, as set in `infra/Caddyfile`:

![Which name the proxy passes to which container](diagrams/proxy-routing.svg)

## Secrets

`/srv/infra/.env` holds nine values.
Make each one with `openssl rand -hex 32`, except `ICDE_COOKIE_SECRET`.
Make that one with `openssl rand -hex 16`, because OAuth2 Proxy refuses a longer key.
doco-cd reads the file when it deploys `infra`.

| Name | Purpose |
| --- | --- |
| `WEBHOOK_SECRET` | Signs the message from GitHub to doco-cd |
| `POCKET_ID_ENCRYPTION_KEY` | Encrypts the data of Pocket ID |
| `POCKET_ID_API_KEY` | Lets `setup.sh` call Pocket ID |
| `BESZEL_OIDC_SECRET` | Beszel proves who it is to Pocket ID |
| `BESZEL_ADMIN_PASSWORD` | The admin account of Beszel, `admin@icde.nl` |
| `PGADMIN_OIDC_SECRET` | pgAdmin proves who it is to Pocket ID |
| `PGADMIN_ADMIN_PASSWORD` | The admin account of pgAdmin, which cannot log in |
| `ICDE_OIDC_SECRET` | OAuth2 Proxy proves who it is to Pocket ID, for the ICDE sites |
| `ICDE_COOKIE_SECRET` | Encrypts the login cookie of the ICDE sites |

Keep a copy of `POCKET_ID_ENCRYPTION_KEY`: without it the data of Pocket ID is unreadable.

## Security

What protects the server and the application, checked on 2026-12-28.

### Server

| Check | Result |
| --- | --- |
| Open ports, tested from the internet | Only 22, 80 and 443 |
| Programs that listen on the server | Only SSH and the proxy |
| Services | Only Debian, Docker, fail2ban and the updates |
| Login | Only `root` has a shell, with one SSH key and no password |
| Updates | None waiting |
| Containers | A memory limit, and no extra rights (`cap_drop: ALL`), except PostgreSQL and its upgrade |
| Databases | No port to the internet, only the networks of Docker |

Repeat the check with these commands on the server:

```sh
ss -tulpn                                     # programs that listen
nft list table inet host-firewall             # firewall rules
systemctl list-units --type=service --state=running
sshd -T | grep -E 'passwordauth|permitroot'   # login settings
fail2ban-client status sshd                   # blocked addresses
docker ps --format '{{.Names}} {{.Ports}}'    # only infra-proxy-1 shows 0.0.0.0
```

### Application

| Risk | Protection | Where |
| --- | --- | --- |
| A visitor without a login | The proxy asks OAuth2 Proxy at every request | `infra/Caddyfile` |
| A browser that sends its own `X-Auth-Request-User` | The proxy removes the header first | `infra/Caddyfile` |
| A user without the role | The API checks the role before each operation | `api/src/rest/access.cpp` |
| Another site that sends a change (CSRF) | The web server checks `Sec-Fetch-Site` | `web/Caddyfile` |
| A script of another site, or this site in a frame | The header `Content-Security-Policy` | `web/Caddyfile` |
| SQL in a text field | Each value is a parameter of the query, never part of the SQL | `api/src/data/` |
| A wrong, empty or too long value | The domain refuses it with status 422 (K13) | `api/src/domain/validation.cpp` |
| Commands for Pandoc or Typst in a text field | `asText` puts a backslash before each punctuation mark | `api/src/domain/DocumentTemplate.cpp` |
| A mistake in the API that changes the tables | The API uses the account `icde_api`, which can only change rows | `db/README.md` |

### Repository

The repository is public, so it holds no secret.
GitHub blocks a push with a known kind of secret, and reports libraries with a known problem.
CodeQL checks the code.
`gitleaks git .` scans the whole history.
Its one result, in `infra/compose.yaml`, is the hash of an image and not a secret.

### Accepted for now

- The database password `icde` is in the Compose files, while the database holds no real data.
- A functional administrator can write any Typst code in a layout.
  Typst reads no files outside its temporary directory, but a slow layout can keep a thread of the
  document server busy.
- doco-cd controls Docker, so it controls the server.
  Only its webhook path is public, and it refuses a message without a valid signature.

## Monitoring, database and login

| Address | Program | Purpose |
| --- | --- | --- |
| <https://monitor.icde.nl> | Beszel | Processor, memory, disk and network, per container |
| <https://db.icde.nl> | pgAdmin | View and edit the databases of production and development |
| <https://auth.icde.nl> | Pocket ID | Accounts, with login by passkey |

Beszel, pgAdmin and the ICDE sites use the login of Pocket ID.
[Login](login.md) explains the login of the ICDE sites.

A login to Beszel goes through Pocket ID and back:

![Sequence diagram of the login to Beszel](diagrams/login-sequence.svg)

The container `setup` runs `infra/setup.sh` at every start of `infra`.
The script does what neither program can read from a file:

- registers Beszel, pgAdmin and ICDE as clients in Pocket ID
- makes the groups in Pocket ID, and sets which programs their members can log in to
- marks every email address in Pocket ID as verified, because Beszel refuses an unverified one
- sets Pocket ID as the login of Beszel
- gives the Beszel agent the key of Beszel
- adds the server as a system in Beszel

It skips what is already in place.
`docker logs infra-setup-1` shows what it did.

Accounts and groups are explained in [Accounts](#accounts).

## Accounts

Pocket ID at <https://auth.icde.nl> holds all accounts.
Only a Pocket ID admin can add, change or block them.
The first admin is the person who opened `/setup`, see [Set up a new server](#set-up-a-new-server).

### Groups

A group decides which programs an account may log in to.
`infra/setup.sh` makes the groups and sets these rules at every start of `infra`.

| Group | Gives access to | For |
| --- | --- | --- |
| `course-developer` | The ICDE sites, production and development | Course developers |
| `programme-coordinator` | The same | Programme coordinators |
| `functional-administrator` | The same | Functional administrators |
| `guest` | The same | Anyone who may read everything and change nothing |
| `developers` | The ICDE sites, Beszel and pgAdmin | The team |

An account in no group can log in to Pocket ID, but to nothing else.
Pocket ID then shows "You are not allowed to access this service."
Change the rules in `infra/setup.sh`, not in the admin screen: the next start of `infra` sets
them back.

The first four groups are the roles of the design document.
[Login](login.md#who-may-do-what) shows what each role may do.
An account can be in more than one group.
`developers` is no role: a member of the team also needs a role group, or the API answers `403`.

Admin rights in Pocket ID are separate from the groups.
Give them only to whoever manages accounts, with `Admin Privileges` in the account.

### Add, change or remove a user

The [guides](guide/README.md) show each step with screenshots.
It covers a new account, a login code for a lost passkey, and removing access.

Beszel at <https://monitor.icde.nl> and pgAdmin at <https://db.icde.nl> show a button
`Pocket ID`, and make their own account at the first login.
They keep a running session after a removal, until it ends or the user logs out.

## pgAdmin

pgAdmin shows two servers, `icde-prd` and `icde-dev`, in the group `ICDE`.
pgAdmin logs in to both databases as `icde`, the owner of the tables, with the password `icde`.
pgAdmin asks for it at the first connection and can save it per user.

pgAdmin reaches the databases over the network `database`.
`infra` makes that network, and the database of each environment joins it as
`icde-prd-db` or `icde-dev-db`.
Start `infra` before the environments, or their start fails on the missing network.

pgAdmin reads `infra/pgadmin-servers.json` only at its first start.
After a change to that file, delete the volume `infra_pgadmin-data`.
Users then lose their saved passwords and settings.

## Change a shared network

Docker cannot change an existing network, such as `proxy` or `database` from `infra`.
doco-cd makes such a network again by itself, but only when no container of another project is
attached to it.
The web and database containers of `icde-prd` and `icde-dev` are attached, so the deploy of
`infra` fails and the old containers keep running.
doco-cd may then skip that commit (`self-update poisoned`).
A new attempt of the same deploy then does not help.

Make the network again by hand, with the copy of the commit that doco-cd fetched.
All sites are down for about a minute.

1. Merge the change to `main`, and wait until doco-cd logs that the deploy of `infra` failed.
2. Disconnect the containers of the ICDE stacks from the network.
   For `proxy` these are `icde-prd-web-1` and `icde-dev-web-1`.
   For `database` these are `icde-prd-db-1` and `icde-dev-db-1`.

   ```sh
   docker network disconnect proxy icde-prd-web-1
   docker network disconnect proxy icde-dev-web-1
   ```

3. Remove the containers of `infra` and the network, and start `infra` again.
   Replace `<commit>` with the full hash of the merge commit.
   The data stays in the named volumes.

   ```sh
   A=/var/lib/docker/volumes/infra_doco-cd-data/_data/github.com/HAN-Craftsmanship-KL-JJG/casus
   D=$A/artifacts/<commit>/infra
   C="docker compose -p infra --project-directory $D -f $D/compose.yaml --env-file /srv/infra/.env"
   $C rm -s -f
   docker network rm proxy
   $C up -d
   ```

4. Connect the containers again, with the aliases that Compose gave them.
   For `database` the aliases are `db` and `icde-prd-db` or `icde-dev-db`.

   ```sh
   docker network connect --alias web --alias icde-prd-web proxy icde-prd-web-1
   docker network connect --alias web --alias icde-dev-web proxy icde-dev-web-1
   ```

5. At its start, the new doco-cd deploys `infra` once more with its own labels.
   Wait until all containers are healthy: `docker ps`.

## Upgrade Pocket ID to version 3

Version 3 changes the database of Pocket ID, and version 2 cannot read it afterwards.
Make a backup on the server before the merge to `main` that brings version 3.
Nobody can log in for a few seconds.

```sh
docker stop infra-pocket-id-1
cp -a /var/lib/docker/volumes/infra_pocket-id-data/_data /root/pocket-id-v2
docker start infra-pocket-id-1
```

After the deploy, `docker logs infra-pocket-id-1` shows `Upgraded to Pocket ID v3`.
Check that the login works on all sites, and then delete `/root/pocket-id-v2`.
Accounts that changed after the backup are not in it.

To go back to version 2, put the backup in place, and then merge a revert of the upgrade to `main`:

```sh
docker stop infra-pocket-id-1
D=/var/lib/docker/volumes/infra_pocket-id-data
mv $D/_data /root/pocket-id-v3
cp -a /root/pocket-id-v2 $D/_data
```

## Set up a new server

Only the first start is by hand.
After that, doco-cd keeps the application and `infra` up to date.

1. Install Debian 13 and Docker Engine with the Compose plugin.
2. Apply the settings from the table under [The server](#the-server).
3. Point the DNS records from [Deployment](deployment.md#dns) to the server.
4. Copy the directory `infra/` to `/srv/infra/` on the server.
5. Make `/srv/infra/.env` with the nine values, readable by root only.
6. Run `docker compose up -d` in `/srv/infra/`.
7. Open <https://auth.icde.nl/setup> at once and make the admin account of Pocket ID.
   The first visitor of that address becomes admin.
   Put that account in the group `developers` and in the role groups, see [Accounts](#accounts).
8. Run `docker compose up -d` again, so `setup.sh` verifies the email address.
9. Store the value of `WEBHOOK_SECRET` as a secret in the GitHub environments `production` and
   `development`.

For another domain, replace `icde.nl` in `infra/Caddyfile`, `infra/compose.yaml`,
`infra/setup.sh`, `web/src/App.tsx` and `.github/workflows/ci.yml`.
