-- migrate:up

-- Pattern: Identity Field and Foreign Key Mapping, for the objects and their references.
-- Pattern: Association Table Mapping, for the many-to-many relations.
-- Pattern: Class Table Inheritance, for the kinds of part.
-- The database design of #90, with the English names of the API and the design document.
-- Each table, column, type, key and delete rule is the same as in that design.
-- The schema public_en holds the tables, and public holds only the administration of dbmate.

CREATE SCHEMA public_en;

CREATE TABLE public_en.programme (
    programme_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    name varchar(255) NOT NULL
);

CREATE TABLE public_en.course_unit (
    course_unit_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    code varchar(50) NOT NULL UNIQUE,
    name varchar(255) NOT NULL,
    credits integer NOT NULL,
    number_of_weeks integer NOT NULL,
    programme_id uuid NOT NULL REFERENCES public_en.programme (programme_id)
);
CREATE INDEX idx_course_unit_programme ON public_en.course_unit (programme_id);

CREATE TABLE public_en.outcome_unit (
    outcome_unit_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    name varchar(255) NOT NULL,
    credits integer NOT NULL,
    course_unit_id uuid NOT NULL REFERENCES public_en.course_unit (course_unit_id)
);
CREATE INDEX idx_outcome_unit_course_unit ON public_en.outcome_unit (course_unit_id);

-- CourseUnitPart and its four kinds: a table for each class (Class Table Inheritance).
-- Deleting the row in part also deletes the row of the kind.
CREATE TABLE public_en.part (
    part_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    shared boolean NOT NULL DEFAULT false
);

CREATE TABLE public_en.learning_outcome (
    part_id uuid PRIMARY KEY REFERENCES public_en.part (part_id) ON DELETE CASCADE,
    number integer NOT NULL,
    description text NOT NULL,
    outcome_unit_id uuid NOT NULL REFERENCES public_en.outcome_unit (outcome_unit_id),
    UNIQUE (outcome_unit_id, number)
);
CREATE INDEX idx_learning_outcome_outcome_unit ON public_en.learning_outcome (outcome_unit_id);

CREATE TABLE public_en.dimension (
    part_id uuid PRIMARY KEY REFERENCES public_en.part (part_id) ON DELETE CASCADE,
    name varchar(255) NOT NULL,
    course_unit_id uuid NOT NULL REFERENCES public_en.course_unit (course_unit_id)
);
CREATE INDEX idx_dimension_course_unit ON public_en.dimension (course_unit_id);

CREATE TABLE public_en.lesson (
    part_id uuid PRIMARY KEY REFERENCES public_en.part (part_id) ON DELETE CASCADE,
    name varchar(255) NOT NULL,
    week integer NOT NULL,
    description text,
    course_unit_id uuid NOT NULL REFERENCES public_en.course_unit (course_unit_id)
);
CREATE INDEX idx_lesson_course_unit ON public_en.lesson (course_unit_id);

CREATE TABLE public_en.assessment (
    part_id uuid PRIMARY KEY REFERENCES public_en.part (part_id) ON DELETE CASCADE,
    name varchar(255) NOT NULL,
    kind varchar(100) NOT NULL,
    start_week integer NOT NULL,
    deadline_week integer NOT NULL,
    course_unit_id uuid NOT NULL REFERENCES public_en.course_unit (course_unit_id)
);
CREATE INDEX idx_assessment_course_unit ON public_en.assessment (course_unit_id);

-- No cascade: delete the levels before their criterion, and the criteria before their dimension.
CREATE TABLE public_en.criterion (
    criterion_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    code varchar(50) NOT NULL,
    name varchar(255) NOT NULL,
    weight numeric(8, 2) NOT NULL,
    minimum_score numeric(8, 2) NOT NULL,
    explanation text,
    dimension_id uuid NOT NULL REFERENCES public_en.dimension (part_id),
    UNIQUE (dimension_id, code)
);
CREATE INDEX idx_criterion_dimension ON public_en.criterion (dimension_id);

CREATE TABLE public_en.level (
    level_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    score numeric(8, 2) NOT NULL,
    description text NOT NULL,
    criterion_id uuid NOT NULL REFERENCES public_en.criterion (criterion_id)
);
CREATE INDEX idx_level_criterion ON public_en.level (criterion_id);

-- The associations between many objects on both sides (Association Table Mapping).

CREATE TABLE public_en.criterion_learning_outcome (
    criterion_id uuid NOT NULL
        REFERENCES public_en.criterion (criterion_id) ON DELETE CASCADE,
    learning_outcome_id uuid NOT NULL
        REFERENCES public_en.learning_outcome (part_id) ON DELETE CASCADE,
    PRIMARY KEY (criterion_id, learning_outcome_id)
);

CREATE TABLE public_en.lesson_criterion (
    lesson_id uuid NOT NULL REFERENCES public_en.lesson (part_id) ON DELETE CASCADE,
    criterion_id uuid NOT NULL
        REFERENCES public_en.criterion (criterion_id) ON DELETE CASCADE,
    PRIMARY KEY (lesson_id, criterion_id)
);

CREATE TABLE public_en.assessment_criterion (
    assessment_id uuid NOT NULL REFERENCES public_en.assessment (part_id) ON DELETE CASCADE,
    criterion_id uuid NOT NULL
        REFERENCES public_en.criterion (criterion_id) ON DELETE CASCADE,
    PRIMARY KEY (assessment_id, criterion_id)
);

-- The parts that a course unit reuses from another course unit. The row is the reference of BR6.
-- The delete rule also removes the reference, so only the handler keeps a reused part (BR13).
CREATE TABLE public_en.reused_part (
    course_unit_id uuid NOT NULL
        REFERENCES public_en.course_unit (course_unit_id) ON DELETE CASCADE,
    part_id uuid NOT NULL REFERENCES public_en.part (part_id) ON DELETE CASCADE,
    PRIMARY KEY (course_unit_id, part_id)
);
CREATE INDEX idx_reused_part_part ON public_en.reused_part (part_id);

CREATE TABLE public_en.document_template (
    document_template_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    name varchar(255) NOT NULL,
    document_kind varchar(100) NOT NULL,
    -- The names of the parts, as a list in the order of the document.
    parts jsonb,
    layout text
);

-- Copy the rows of the old tables. The ids stay the same, so all references stay valid.

INSERT INTO public_en.programme (name) SELECT name FROM public.programme;

INSERT INTO public_en.course_unit
    (course_unit_id, code, name, credits, number_of_weeks, programme_id)
SELECT c.course_unit_id, c.code, c.name, c.credits, c.number_of_weeks, p.programme_id
FROM public.course_unit AS c
JOIN public_en.programme AS p ON p.name = c.programme_name;

INSERT INTO public_en.outcome_unit (outcome_unit_id, name, credits, course_unit_id)
SELECT outcome_unit_id, name, credits, course_unit_id FROM public.outcome_unit;

INSERT INTO public_en.part (part_id, shared) SELECT part_id, shared FROM public.part;

INSERT INTO public_en.learning_outcome (part_id, number, description, outcome_unit_id)
SELECT part_id, number, description, outcome_unit_id FROM public.learning_outcome;

INSERT INTO public_en.dimension (part_id, name, course_unit_id)
SELECT part_id, name, course_unit_id FROM public.dimension;

INSERT INTO public_en.lesson (part_id, name, week, description, course_unit_id)
SELECT part_id, name, week, description, course_unit_id FROM public.lesson;

INSERT INTO public_en.assessment
    (part_id, name, kind, start_week, deadline_week, course_unit_id)
SELECT part_id, name, kind, start_week, deadline_week, course_unit_id FROM public.assessment;

INSERT INTO public_en.criterion
    (criterion_id, code, name, weight, minimum_score, explanation, dimension_id)
SELECT criterion_id, code, name, weight, minimum_score, explanation, dimension_id
FROM public.criterion;

INSERT INTO public_en.level (score, description, criterion_id)
SELECT score, description, criterion_id FROM public.level;

INSERT INTO public_en.criterion_learning_outcome (criterion_id, learning_outcome_id)
SELECT criterion_id, learning_outcome_id FROM public.criterion_learning_outcome;

INSERT INTO public_en.lesson_criterion (lesson_id, criterion_id)
SELECT lesson_id, criterion_id FROM public.lesson_criterion;

INSERT INTO public_en.assessment_criterion (assessment_id, criterion_id)
SELECT assessment_id, criterion_id FROM public.assessment_criterion;

INSERT INTO public_en.reused_part (course_unit_id, part_id)
SELECT course_unit_id, part_id FROM public.reused_part;

INSERT INTO public_en.document_template (document_template_id, name, document_kind, parts, layout)
SELECT
    document_template_id, name, document_kind, to_jsonb(string_to_array(parts, ',')), layout
FROM public.document_template;

-- migrate:down

DROP SCHEMA public_en CASCADE;
