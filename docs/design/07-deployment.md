# Deployment

Dit hoofdstuk toont waar de programma's van ICDE draaien.

![Deployment diagram van ICDE](diagrams/deploymentdiagram.svg)

Elk programma uit [niveau 1](05-bouwstenen.md#niveau-1-programmas) van de bouwstenen is een
container.
De webserver met Caddy levert de gebruikersinterface en stuurt `/api` door naar de
applicatieserver.
Eén server draait twee omgevingen, elk met de vier containers en een eigen database.

| Omgeving | Adres | Branch |
| --- | --- | --- |
| Productie (prd) | `https://icde.nl` | `main` |
| Ontwikkeling (dev) | `https://dev.icde.nl` | `develop` |

- Alleen de proxy is open voor het internet.
  Hij regelt HTTPS en stuurt elk adres naar de webserver van de juiste omgeving.
- De applicatieserver, de documentserver en de database zijn alleen bereikbaar binnen hun eigen
  omgeving.
  pgAdmin is de enige uitzondering: het beheerprogramma voor de database, achter een login.
- doco-cd rolt een nieuwe versie uit zodra een pull request naar `main` of `develop` is gemerged.
  Het rolt ook het vaste deel `infra` uit: de proxy, het inloggen en doco-cd zelf.
- Een ontwikkelaar start dezelfde vier containers op een laptop met `compose.yaml`.
