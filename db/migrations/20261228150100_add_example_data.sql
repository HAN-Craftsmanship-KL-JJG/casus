-- migrate:up

-- Pattern: none, rows for the tables of the earlier migrations.
-- Example data for development and the demo.
-- OOSE-DT has one mistake for each consistency rule, so UC05 has something to show:
--   BR1 learning outcome 3, BR2 the lesson Guest lecture, BR3 and BR4 criterion SAD-3, BR5 week 7.
-- OOPD has shared parts, so UC07 has something to reuse.
-- The ids are fixed, because the rows refer to each other.

INSERT INTO course_unit
    (course_unit_id, code, name, credits, number_of_weeks, programme_name) VALUES
    ('0a000000-0000-4000-8000-000000000001', 'OOSE-DT',
     'Object Oriented Software Engineering', 15, 16, 'HBO-ICT'),
    ('0a000000-0000-4000-8000-000000000002', 'OOPD',
     'Object Oriented Programming and Design', 15, 8, 'HBO-ICT');

INSERT INTO outcome_unit (outcome_unit_id, name, credits, course_unit_id) VALUES
    ('0b000000-0000-4000-8000-000000000001', 'Software Analysis and Design', 8,
     '0a000000-0000-4000-8000-000000000001'),
    ('0b000000-0000-4000-8000-000000000002', 'Distributed Application Development', 7,
     '0a000000-0000-4000-8000-000000000001'),
    ('0b000000-0000-4000-8000-000000000003', 'Object Oriented Programming', 15,
     '0a000000-0000-4000-8000-000000000002');

INSERT INTO part (part_id, shared) VALUES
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

INSERT INTO learning_outcome (part_id, number, description, outcome_unit_id) VALUES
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

INSERT INTO dimension (part_id, name, course_unit_id) VALUES
    ('0d000000-0000-4000-8000-000000000001', 'Analysis and design',
     '0a000000-0000-4000-8000-000000000001'),
    ('0d000000-0000-4000-8000-000000000002', 'Code quality',
     '0a000000-0000-4000-8000-000000000002');

INSERT INTO criterion
    (criterion_id, code, name, weight, minimum_score, explanation, dimension_id) VALUES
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

INSERT INTO level (criterion_id, score, description)
SELECT criterion_id, score, description
FROM criterion
CROSS JOIN (VALUES
    (1, 'Missing.'),
    (4, 'Mostly wrong.'),
    (6, 'Mostly right.'),
    (10, 'Fully right and motivated.')) AS levels (score, description);

INSERT INTO criterion_learning_outcome (criterion_id, learning_outcome_id) VALUES
    ('1a000000-0000-4000-8000-000000000001', '0c000000-0000-4000-8000-000000000001'),
    ('1a000000-0000-4000-8000-000000000002', '0c000000-0000-4000-8000-000000000002'),
    ('1a000000-0000-4000-8000-000000000003', '0c000000-0000-4000-8000-000000000002'),
    ('1a000000-0000-4000-8000-000000000004', '0c000000-0000-4000-8000-000000000004');

INSERT INTO lesson (part_id, name, week, description, course_unit_id) VALUES
    ('0e000000-0000-4000-8000-000000000001', 'Use cases', 1,
     'Actors, goals and the fully dressed template.', '0a000000-0000-4000-8000-000000000001'),
    ('0e000000-0000-4000-8000-000000000002', 'Class diagrams', 4,
     'From sequence diagram to class diagram.', '0a000000-0000-4000-8000-000000000001'),
    ('0e000000-0000-4000-8000-000000000003', 'Guest lecture', 6,
     'An architect talks about the profession.', '0a000000-0000-4000-8000-000000000001'),
    ('0e000000-0000-4000-8000-000000000004', 'Refactoring', 5,
     'Find and fix code smells.', '0a000000-0000-4000-8000-000000000002');

INSERT INTO lesson_criterion (lesson_id, criterion_id) VALUES
    ('0e000000-0000-4000-8000-000000000001', '1a000000-0000-4000-8000-000000000001'),
    ('0e000000-0000-4000-8000-000000000002', '1a000000-0000-4000-8000-000000000002'),
    ('0e000000-0000-4000-8000-000000000004', '1a000000-0000-4000-8000-000000000004');

INSERT INTO assessment (part_id, name, kind, start_week, deadline_week, course_unit_id) VALUES
    ('0f000000-0000-4000-8000-000000000001', 'Case analysis and design', 'ASSIGNMENT', 2, 8,
     '0a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000002', 'Learning journal', 'ASSIGNMENT', 3, 7,
     '0a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000003', 'Portfolio clean code', 'ASSIGNMENT', 5, 7,
     '0a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000004', 'Test analysis and design', 'TEST', 7, 7,
     '0a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000005', 'Programming test', 'TEST', 8, 8,
     '0a000000-0000-4000-8000-000000000002');

INSERT INTO assessment_criterion (assessment_id, criterion_id) VALUES
    ('0f000000-0000-4000-8000-000000000001', '1a000000-0000-4000-8000-000000000001'),
    ('0f000000-0000-4000-8000-000000000001', '1a000000-0000-4000-8000-000000000002'),
    ('0f000000-0000-4000-8000-000000000005', '1a000000-0000-4000-8000-000000000004');

-- migrate:down

DELETE FROM reused_part;
DELETE FROM part WHERE part_id::text LIKE '0_000000-0000-4000-8000-%';
DELETE FROM course_unit WHERE course_unit_id::text LIKE '0a000000-0000-4000-8000-%';
