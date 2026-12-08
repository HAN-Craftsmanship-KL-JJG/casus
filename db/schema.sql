-- PostgreSQL runs this file once, when the database is still empty.
-- After a change, delete the database: `docker compose down --volumes`.
-- #90 replaces this file with the tables for all classes of the chapter Klassendiagram.

-- The naam is the key, because OpleidingRepository.zoek finds an opleiding by its naam.
CREATE TABLE opleiding (
    naam text PRIMARY KEY
);

-- Example data for development and the demo.
INSERT INTO opleiding (naam) VALUES
    ('HBO-ICT'),
    ('Pabo'),
    ('Verpleegkunde');
