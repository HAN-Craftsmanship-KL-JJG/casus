# Database

The tables are made by migrations: SQL files in `db/migrations/`.
[dbmate](https://github.com/amacneil/dbmate) runs them in the order of their filename.
It stores in the table `schema_migrations` which files it has run, and runs each file once.

The service `schema` in `compose.yaml` and `compose.server.yaml` runs the new migrations at
every start, before the api starts.
A failing migration stops the deploy: the api does not start.

## The schemas

PostgreSQL groups tables in schemas.
The name of a schema ends with the language of its table names.

| Schema | Content |
| --- | --- |
| `public_en` | The tables of the API, with the English names of the design document |
| `public_nl` | The original design with Dutch names, from issue #90, only on the development server |
| `public` | Only `schema_migrations`, the administration of dbmate |

The [database design](../docs/design/08-concepts.md#database-design) shows the tables and explains
the keys and the delete rules.
Change that section and its diagram together with the tables.

The API sets `search_path` to `public_en` in `api/src/data/connectDatabase.cpp`, so its queries
use a table name without the schema.
Do not set `search_path` for the whole database.
dbmate then looks for `schema_migrations` in another schema, and runs every migration again.

## The accounts

| Account | Used by | May do |
| --- | --- | --- |
| `icde` | dbmate and pgAdmin | Everything, it is the superuser |
| `icde_api` | The API and the integration tests | Read, add, change and delete rows in `public_en` |

So a mistake in the API cannot drop or change a table.
A new table in `public_en` gets the same rights by itself, when `icde` makes it.
PostgreSQL does not know the roles of the users, because the API checks those, see
[Login](../docs/login.md#who-may-do-what).

## Change the tables

Install dbmate, on macOS with `brew install dbmate`.
Run the commands from the root of the repository.

1. Make a new file:

   ```sh
   dbmate new create_example
   ```

2. Write the change under `-- migrate:up`, and the SQL that reverts it under `-- migrate:down`.
   Write the schema before each table name, such as `public_en.lesson`.
3. Run the new migrations on your own database:

   ```sh
   export DATABASE_URL='postgres://icde:icde@localhost/icde?sslmode=disable'
   dbmate --no-dump-schema up
   ```

`dbmate --no-dump-schema down` reverts the last migration.
`dbmate status` shows which migrations have run.
A migration that deletes data cannot be reverted: restore a backup instead.
In `psql`, `\dt public_en.*` shows the tables.

Never change a migration that is on `develop` or `main`, because dbmate does not run it again.
Make a new migration instead.
