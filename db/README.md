# Database

The tables are made by migrations: SQL files in `db/migrations/`.
[dbmate](https://github.com/amacneil/dbmate) runs them in the order of their filename.
It stores in the table `schema_migrations` which files it has run, and runs each file once.

The service `schema` in `compose.yaml` and `compose.server.yaml` runs the new migrations at
every start, before the api starts.
A failing migration stops the deploy: the api does not start.

## Change the tables

Install dbmate, on macOS with `brew install dbmate`.
Run the commands from the root of the repository.

1. Make a new file:

   ```sh
   dbmate new create_example
   ```

2. Write the change under `-- migrate:up`, and the SQL that reverts it under `-- migrate:down`.
3. Run the new migrations on your own database:

   ```sh
   export DATABASE_URL='postgres://icde:icde@localhost/icde?sslmode=disable'
   dbmate --no-dump-schema up
   ```

`dbmate --no-dump-schema down` reverts the last migration.
`dbmate status` shows which migrations have run.

Never change a migration that is on `develop` or `main`, because dbmate does not run it again.
Make a new migration instead.
