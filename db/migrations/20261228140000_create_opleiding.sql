-- migrate:up

-- Databases from before dbmate already have these tables.
-- Later migrations do not need IF EXISTS or IF NOT EXISTS: dbmate runs each migration once.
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

-- migrate:down

DROP TABLE opleiding;
