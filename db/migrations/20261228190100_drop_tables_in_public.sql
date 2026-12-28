-- migrate:up

-- Pattern: none, removes the tables of the earlier migrations.
-- The migration before this one copied their rows to the schema public_en.

DROP TABLE public.reused_part, public.assessment_criterion, public.lesson_criterion,
    public.criterion_learning_outcome, public.level, public.criterion, public.assessment,
    public.lesson, public.dimension, public.learning_outcome, public.part, public.outcome_unit,
    public.course_unit, public.programme, public.document_template;

-- migrate:down

-- The rows are gone, so only a backup brings these tables back.
DO $$
BEGIN
    RAISE EXCEPTION 'Restore a backup to go back to the tables in the schema public';
END $$;
