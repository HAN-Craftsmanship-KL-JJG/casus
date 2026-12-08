# Lints and builds the React frontend, and serves it with Caddy.

# The build stage.
FROM node:24.22.3-alpine AS build

WORKDIR /src

# The packages, in their own layer: they only reinstall when the lock file changes.
COPY package.json package-lock.json ./
RUN npm ci

# The configuration of the linters, Vite and TypeScript, then the code.
COPY .prettierignore .prettierrc.json eslint.config.js redocly.yaml ./
COPY index.html tsconfig.json vite.config.ts ./
COPY swagger ./swagger
COPY src ./src

# The contract of the REST API, from the build context `api` in compose.yaml and ci.yml.
# The scripts in package.json find it at ../api/openapi.yaml.
COPY --from=api openapi.yaml /api/openapi.yaml

# A finding of Redocly, ESLint or Prettier stops the build, and so does a type error.
RUN npm run lint && npm run build


# The final image, with only Caddy and the built files.
FROM caddy:2.11.9-alpine

COPY Caddyfile /etc/caddy/Caddyfile
COPY --from=build /src/dist /srv
