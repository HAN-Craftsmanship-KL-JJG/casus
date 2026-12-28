-- The service schema in compose.yaml and compose.server.yaml runs this file at every start.
-- So every statement must be safe to run again on a database that already has the tables:
-- CREATE TABLE IF NOT EXISTS, ALTER TABLE ... ADD COLUMN IF NOT EXISTS, and
-- INSERT ... ON CONFLICT DO NOTHING.
-- #90 replaces this file with the tables for all classes in the class diagrams of the design.

-- The table of the first starting point of the application. No code uses it.
DROP TABLE IF EXISTS example;

-- Version 0.2.0 had this table with Dutch names. The rename keeps the rows.
DO $$
BEGIN
    IF to_regclass('opleiding') IS NOT NULL AND to_regclass('programme') IS NULL THEN
        ALTER TABLE opleiding RENAME TO programme;
        ALTER TABLE programme RENAME COLUMN naam TO name;
        UPDATE programme SET name = 'Nursing' WHERE name = 'Verpleegkunde';
    END IF;
END $$;

-- The name is the key, because ProgrammeRepository.find finds a programme by its name.
CREATE TABLE IF NOT EXISTS programme (
    name text PRIMARY KEY
);

-- Example data for development and the demo. Pabo is the teacher training of the HAN.
INSERT INTO programme (name) VALUES
    ('HBO-ICT'),
    ('Nursing'),
    ('Pabo')
ON CONFLICT DO NOTHING;
