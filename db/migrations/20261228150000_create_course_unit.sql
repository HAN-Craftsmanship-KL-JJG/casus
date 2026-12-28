-- migrate:up

-- Pattern: Identity Field and Foreign Key Mapping, for the objects and their references.
-- Pattern: Association Table Mapping, for the many-to-many relations.
-- Pattern: Class Table Inheritance, for the kinds of part.
-- The tables for the classes of the chapter Building blocks of the design document.
-- The checks repeat the most important validation rules of the domain.
-- They are a safety net: the domain gives the user a message, the database only refuses.

CREATE TABLE course_unit (
    course_unit_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    code text NOT NULL UNIQUE,
    name text NOT NULL,
    credits integer NOT NULL CHECK (credits > 0),
    number_of_weeks integer NOT NULL CHECK (number_of_weeks > 0),
    programme_name text NOT NULL REFERENCES programme (name)
);
CREATE INDEX ON course_unit (programme_name);

CREATE TABLE outcome_unit (
    outcome_unit_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    name text NOT NULL,
    credits integer NOT NULL CHECK (credits > 0),
    course_unit_id uuid NOT NULL REFERENCES course_unit (course_unit_id) ON DELETE CASCADE,
    -- CourseUnit.findOutcomeUnit finds an outcome unit by its name.
    UNIQUE (course_unit_id, name)
);

-- CourseUnitPart and its four kinds: a table for each class (Class Table Inheritance).
-- So reuse needs one table, reused_part, with a foreign key to any kind of part.
CREATE TABLE part (
    part_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    shared boolean NOT NULL DEFAULT false
);

CREATE TABLE learning_outcome (
    part_id uuid PRIMARY KEY REFERENCES part (part_id) ON DELETE CASCADE,
    number integer NOT NULL,
    description text NOT NULL,
    -- No cascade: an outcome unit with learning outcomes cannot be deleted (BR9).
    outcome_unit_id uuid NOT NULL REFERENCES outcome_unit (outcome_unit_id),
    UNIQUE (outcome_unit_id, number)
);

CREATE TABLE dimension (
    part_id uuid PRIMARY KEY REFERENCES part (part_id) ON DELETE CASCADE,
    name text NOT NULL,
    course_unit_id uuid NOT NULL REFERENCES course_unit (course_unit_id)
);
CREATE INDEX ON dimension (course_unit_id);

CREATE TABLE lesson (
    part_id uuid PRIMARY KEY REFERENCES part (part_id) ON DELETE CASCADE,
    name text NOT NULL,
    week integer NOT NULL CHECK (week > 0),
    description text NOT NULL DEFAULT '',
    course_unit_id uuid NOT NULL REFERENCES course_unit (course_unit_id)
);
CREATE INDEX ON lesson (course_unit_id);

CREATE TABLE assessment (
    part_id uuid PRIMARY KEY REFERENCES part (part_id) ON DELETE CASCADE,
    name text NOT NULL,
    kind text NOT NULL CHECK (kind IN ('TEST', 'ASSIGNMENT')),
    start_week integer NOT NULL CHECK (start_week > 0),
    deadline_week integer NOT NULL,
    course_unit_id uuid NOT NULL REFERENCES course_unit (course_unit_id),
    CHECK (start_week <= deadline_week)
);
CREATE INDEX ON assessment (course_unit_id);

CREATE TABLE criterion (
    criterion_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    code text NOT NULL,
    name text NOT NULL,
    weight integer NOT NULL,
    minimum_score integer NOT NULL,
    explanation text NOT NULL DEFAULT '',
    dimension_id uuid NOT NULL
        REFERENCES dimension (part_id) ON DELETE CASCADE,
    UNIQUE (dimension_id, code)
);

CREATE TABLE level (
    criterion_id uuid NOT NULL
        REFERENCES criterion (criterion_id) ON DELETE CASCADE,
    score integer NOT NULL,
    description text NOT NULL,
    PRIMARY KEY (criterion_id, score)
);

-- The associations between many objects on both sides (Association Table Mapping).

CREATE TABLE criterion_learning_outcome (
    criterion_id uuid NOT NULL
        REFERENCES criterion (criterion_id) ON DELETE CASCADE,
    learning_outcome_id uuid NOT NULL REFERENCES learning_outcome (part_id) ON DELETE CASCADE,
    PRIMARY KEY (criterion_id, learning_outcome_id)
);

CREATE TABLE lesson_criterion (
    lesson_id uuid NOT NULL REFERENCES lesson (part_id) ON DELETE CASCADE,
    criterion_id uuid NOT NULL
        REFERENCES criterion (criterion_id) ON DELETE CASCADE,
    PRIMARY KEY (lesson_id, criterion_id)
);

CREATE TABLE assessment_criterion (
    assessment_id uuid NOT NULL REFERENCES assessment (part_id) ON DELETE CASCADE,
    criterion_id uuid NOT NULL
        REFERENCES criterion (criterion_id) ON DELETE CASCADE,
    PRIMARY KEY (assessment_id, criterion_id)
);

-- The parts that a course unit reuses from another course unit. The row is the reference of BR6.
CREATE TABLE reused_part (
    course_unit_id uuid NOT NULL REFERENCES course_unit (course_unit_id) ON DELETE CASCADE,
    -- No cascade: a part that another course unit reuses cannot be deleted (BR13).
    part_id uuid NOT NULL REFERENCES part (part_id),
    PRIMARY KEY (course_unit_id, part_id)
);
CREATE INDEX ON reused_part (part_id);

-- migrate:down

DROP TABLE reused_part, assessment_criterion, lesson_criterion,
    criterion_learning_outcome, level, criterion, assessment, lesson,
    dimension, learning_outcome, part, outcome_unit, course_unit;
