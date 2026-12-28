-- migrate:up

-- Pattern: Data Mapper, the table for PostgresProgrammeRepository.
-- Databases from before dbmate can already have these tables, so this migration checks that.
-- Later migrations need no such check: dbmate runs each migration once.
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

-- migrate:down

DROP TABLE programme;
