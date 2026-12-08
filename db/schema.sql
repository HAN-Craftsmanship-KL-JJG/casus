-- The service schema in compose.yaml and compose.server.yaml runs this file at every start.
-- So every statement must be safe to run again on a database that already has the tables:
-- CREATE TABLE IF NOT EXISTS, ALTER TABLE ... ADD COLUMN IF NOT EXISTS, and
-- INSERT ... ON CONFLICT DO NOTHING.
-- #90 replaces this file with the tables for all classes of the chapter Klassendiagram.

-- The table of the first starting point of the application. No code uses it.
DROP TABLE IF EXISTS example;

-- The naam is the key, because OpleidingRepository.zoek finds an opleiding by its naam.
CREATE TABLE IF NOT EXISTS opleiding (
    naam text PRIMARY KEY
);

-- Example data for development and the demo.
INSERT INTO opleiding (naam) VALUES
    ('HBO-ICT'),
    ('Pabo'),
    ('Verpleegkunde')
ON CONFLICT DO NOTHING;
