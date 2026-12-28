-- migrate:up

-- Pattern: none, the account that the API uses.

-- The API logs in as icde_api, which can read and write rows and nothing else.
-- So a mistake in the API cannot drop a table.
-- dbmate runs the migrations as icde, the owner of the tables.
-- An account belongs to the whole server and not to one database, so it can exist already.
DO $$
BEGIN
    IF NOT EXISTS (SELECT FROM pg_roles WHERE rolname = 'icde_api') THEN
        -- Move the password to a secret before the database holds real data, as in
        -- compose.server.yaml.
        CREATE ROLE icde_api LOGIN PASSWORD 'icde_api';
    END IF;
END
$$;

GRANT USAGE ON SCHEMA public_en TO icde_api;
GRANT SELECT, INSERT, UPDATE, DELETE ON ALL TABLES IN SCHEMA public_en TO icde_api;

-- Gives the same rights on the tables of later migrations.
ALTER DEFAULT PRIVILEGES IN SCHEMA public_en
    GRANT SELECT, INSERT, UPDATE, DELETE ON TABLES TO icde_api;

-- migrate:down

ALTER DEFAULT PRIVILEGES IN SCHEMA public_en
    REVOKE SELECT, INSERT, UPDATE, DELETE ON TABLES FROM icde_api;
REVOKE ALL ON ALL TABLES IN SCHEMA public_en FROM icde_api;
REVOKE USAGE ON SCHEMA public_en FROM icde_api;
DROP ROLE icde_api;
