-- migrate:up

-- Example data for development and the demo.
-- OOSE-DT has one mistake for each consistentieregel, so UC05 has something to show:
--   BR1 leeruitkomst 3, BR2 the les Guest lecture, BR3 and BR4 criterium SAD-3, BR5 week 7.
-- OOPD has shared onderdelen, so UC07 has something to reuse.
-- The ids are fixed, because the rows refer to each other.

INSERT INTO owe (owe_id, code, naam, studiepunten, aantal_weken, opleiding_naam) VALUES
    ('0a000000-0000-4000-8000-000000000001', 'OOSE-DT',
     'Object Oriented Software Engineering', 15, 16, 'HBO-ICT'),
    ('0a000000-0000-4000-8000-000000000002', 'OOPD',
     'Object Oriented Programming and Design', 15, 8, 'HBO-ICT');

INSERT INTO evl (evl_id, naam, studiepunten, owe_id) VALUES
    ('0b000000-0000-4000-8000-000000000001', 'Software Analysis and Design', 8,
     '0a000000-0000-4000-8000-000000000001'),
    ('0b000000-0000-4000-8000-000000000002', 'Distributed Application Development', 7,
     '0a000000-0000-4000-8000-000000000001'),
    ('0b000000-0000-4000-8000-000000000003', 'Object Oriented Programming', 15,
     '0a000000-0000-4000-8000-000000000002');

INSERT INTO onderdeel (onderdeel_id, gedeeld) VALUES
    ('0c000000-0000-4000-8000-000000000001', false),
    ('0c000000-0000-4000-8000-000000000002', false),
    ('0c000000-0000-4000-8000-000000000003', false),
    ('0c000000-0000-4000-8000-000000000004', true),
    ('0d000000-0000-4000-8000-000000000001', false),
    ('0d000000-0000-4000-8000-000000000002', true),
    ('0e000000-0000-4000-8000-000000000001', false),
    ('0e000000-0000-4000-8000-000000000002', false),
    ('0e000000-0000-4000-8000-000000000003', false),
    ('0e000000-0000-4000-8000-000000000004', true),
    ('0f000000-0000-4000-8000-000000000001', false),
    ('0f000000-0000-4000-8000-000000000002', false),
    ('0f000000-0000-4000-8000-000000000003', false),
    ('0f000000-0000-4000-8000-000000000004', false),
    ('0f000000-0000-4000-8000-000000000005', true);

INSERT INTO leeruitkomst (onderdeel_id, nummer, omschrijving, evl_id) VALUES
    ('0c000000-0000-4000-8000-000000000001', 1,
     'The student analyses a problem and records the requirements.',
     '0b000000-0000-4000-8000-000000000001'),
    ('0c000000-0000-4000-8000-000000000002', 2,
     'The student designs an object oriented system with patterns.',
     '0b000000-0000-4000-8000-000000000001'),
    ('0c000000-0000-4000-8000-000000000003', 3,
     'The student builds a distributed application.',
     '0b000000-0000-4000-8000-000000000002'),
    ('0c000000-0000-4000-8000-000000000004', 1,
     'The student writes maintainable object oriented code.',
     '0b000000-0000-4000-8000-000000000003');

INSERT INTO beoordelingsdimensie (onderdeel_id, naam, owe_id) VALUES
    ('0d000000-0000-4000-8000-000000000001', 'Analysis and design',
     '0a000000-0000-4000-8000-000000000001'),
    ('0d000000-0000-4000-8000-000000000002', 'Code quality',
     '0a000000-0000-4000-8000-000000000002');

INSERT INTO beoordelingscriterium
    (criterium_id, code, naam, weging, minimumscore, uitleg, dimensie_id) VALUES
    ('1a000000-0000-4000-8000-000000000001', 'SAD-1', 'Use cases', 40, 4,
     'The use cases describe the goals of the actors.',
     '0d000000-0000-4000-8000-000000000001'),
    ('1a000000-0000-4000-8000-000000000002', 'SAD-2', 'Class diagram', 40, 4,
     'The class diagram follows from the sequence diagrams.',
     '0d000000-0000-4000-8000-000000000001'),
    ('1a000000-0000-4000-8000-000000000003', 'SAD-3', 'Motivation', 20, 4,
     'Each design choice names the alternatives.',
     '0d000000-0000-4000-8000-000000000001'),
    ('1a000000-0000-4000-8000-000000000004', 'OOPD-1', 'Clean code', 100, 4,
     'The code is readable and has no code smells.',
     '0d000000-0000-4000-8000-000000000002');

INSERT INTO niveau (criterium_id, score, beschrijving)
SELECT criterium_id, score, beschrijving
FROM beoordelingscriterium
CROSS JOIN (VALUES
    (1, 'Missing.'),
    (4, 'Mostly wrong.'),
    (6, 'Mostly right.'),
    (10, 'Fully right and motivated.')) AS niveaus (score, beschrijving);

INSERT INTO criterium_leeruitkomst (criterium_id, leeruitkomst_id) VALUES
    ('1a000000-0000-4000-8000-000000000001', '0c000000-0000-4000-8000-000000000001'),
    ('1a000000-0000-4000-8000-000000000002', '0c000000-0000-4000-8000-000000000002'),
    ('1a000000-0000-4000-8000-000000000003', '0c000000-0000-4000-8000-000000000002'),
    ('1a000000-0000-4000-8000-000000000004', '0c000000-0000-4000-8000-000000000004');

INSERT INTO les (onderdeel_id, naam, onderwijsweek, beschrijving, owe_id) VALUES
    ('0e000000-0000-4000-8000-000000000001', 'Use cases', 1,
     'Actors, goals and the fully dressed template.', '0a000000-0000-4000-8000-000000000001'),
    ('0e000000-0000-4000-8000-000000000002', 'Class diagrams', 4,
     'From sequence diagram to class diagram.', '0a000000-0000-4000-8000-000000000001'),
    ('0e000000-0000-4000-8000-000000000003', 'Guest lecture', 6,
     'An architect talks about the profession.', '0a000000-0000-4000-8000-000000000001'),
    ('0e000000-0000-4000-8000-000000000004', 'Refactoring', 5,
     'Find and fix code smells.', '0a000000-0000-4000-8000-000000000002');

INSERT INTO les_criterium (les_id, criterium_id) VALUES
    ('0e000000-0000-4000-8000-000000000001', '1a000000-0000-4000-8000-000000000001'),
    ('0e000000-0000-4000-8000-000000000002', '1a000000-0000-4000-8000-000000000002'),
    ('0e000000-0000-4000-8000-000000000004', '1a000000-0000-4000-8000-000000000004');

INSERT INTO toetsmoment (onderdeel_id, naam, soort, startweek, deadlineweek, owe_id) VALUES
    ('0f000000-0000-4000-8000-000000000001', 'Case analysis and design', 'OPDRACHT', 2, 8,
     '0a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000002', 'Learning journal', 'OPDRACHT', 3, 7,
     '0a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000003', 'Portfolio clean code', 'OPDRACHT', 5, 7,
     '0a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000004', 'Test analysis and design', 'TOETS', 7, 7,
     '0a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000005', 'Programming test', 'TOETS', 8, 8,
     '0a000000-0000-4000-8000-000000000002');

INSERT INTO toetsmoment_criterium (toetsmoment_id, criterium_id) VALUES
    ('0f000000-0000-4000-8000-000000000001', '1a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000001', '1a000000-0000-4000-8000-000000000002'),
    ('0f000000-0000-4000-8000-000000000005', '1a000000-0000-4000-8000-000000000004');

INSERT INTO documentsjabloon (naam, soort_document, onderdelen, opmaak) VALUES
    ('Course unit description', 'OWE_BESCHRIJVING',
     'units of learning outcomes,learning outcomes,rubric,lessons,assessments',
     '#set page(paper: "a4")'),
    ('EVL description', 'EVL_BESCHRIJVING', 'units of learning outcomes,learning outcomes',
     '#set page(paper: "a4")'),
    ('Assessment plan', 'TOETSPLANNING', 'assessments', '#set page(paper: "a4")'),
    ('Assessment plan per week', 'TOETSPLANNING', 'assessments per week',
     '#set page(paper: "a4")'),
    ('Assessment form', 'BEOORDELINGSFORMULIER', 'rubric', '#set page(paper: "a4")');

-- migrate:down

DELETE FROM documentsjabloon WHERE naam IN ('Course unit description', 'EVL description',
    'Assessment plan', 'Assessment plan per week', 'Assessment form');
DELETE FROM owe_onderdeel;
DELETE FROM onderdeel WHERE onderdeel_id::text LIKE '0_000000-0000-4000-8000-%';
DELETE FROM owe WHERE owe_id::text LIKE '0a000000-0000-4000-8000-%';
