-- migrate:up

-- Pattern: Data Mapper, the table for PostgresDocumentTemplateRepository.

CREATE TABLE document_template (
    document_template_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    name text NOT NULL UNIQUE,
    document_kind text NOT NULL,
    -- The parts in the order of the document, separated by commas.
    -- One text instead of a table: nothing searches for a part, and the names have no comma.
    parts text NOT NULL,
    layout text NOT NULL DEFAULT ''
);

-- The templates that UC06 offers.
INSERT INTO document_template (name, document_kind, parts, layout) VALUES
    ('Course unit description', 'COURSE_UNIT_DESCRIPTION',
     'units of learning outcomes,learning outcomes,rubric,lessons,assessments',
     '#set page(paper: "a4")'),
    ('Outcome unit description', 'OUTCOME_UNIT_DESCRIPTION',
     'units of learning outcomes,learning outcomes',
     '#set page(paper: "a4")'),
    ('Assessment plan', 'ASSESSMENT_PLAN', 'assessments', '#set page(paper: "a4")'),
    ('Assessment plan per week', 'ASSESSMENT_PLAN', 'assessments per week',
     '#set page(paper: "a4")'),
    ('Assessment form', 'ASSESSMENT_FORM', 'rubric', '#set page(paper: "a4")');

-- migrate:down

DROP TABLE document_template;
