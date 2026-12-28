-- migrate:up

-- The tables for the classes of the chapter Klassendiagram, from the design of issue #90.
-- The checks repeat the most important validation rules of the domein.
-- They are a safety net: the domein gives the user a message, the database only refuses.

CREATE TABLE owe (
    owe_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    code text NOT NULL UNIQUE,
    naam text NOT NULL,
    studiepunten integer NOT NULL CHECK (studiepunten > 0),
    aantal_weken integer NOT NULL CHECK (aantal_weken > 0),
    opleiding_naam text NOT NULL REFERENCES opleiding (naam)
);
CREATE INDEX ON owe (opleiding_naam);

CREATE TABLE evl (
    evl_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    naam text NOT NULL,
    studiepunten integer NOT NULL CHECK (studiepunten > 0),
    owe_id uuid NOT NULL REFERENCES owe (owe_id) ON DELETE CASCADE,
    -- OWE.zoekEVL finds an EVL by its naam.
    UNIQUE (owe_id, naam)
);

-- OWEOnderdeel and its four kinds: a table for each class (Class Table Inheritance).
-- So reuse needs one table, owe_onderdeel, with a foreign key to any kind of onderdeel.
CREATE TABLE onderdeel (
    onderdeel_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    gedeeld boolean NOT NULL DEFAULT false
);

CREATE TABLE leeruitkomst (
    onderdeel_id uuid PRIMARY KEY REFERENCES onderdeel (onderdeel_id) ON DELETE CASCADE,
    nummer integer NOT NULL,
    omschrijving text NOT NULL,
    -- No cascade: an EVL with leeruitkomsten cannot be deleted (BR9).
    evl_id uuid NOT NULL REFERENCES evl (evl_id),
    UNIQUE (evl_id, nummer)
);

CREATE TABLE beoordelingsdimensie (
    onderdeel_id uuid PRIMARY KEY REFERENCES onderdeel (onderdeel_id) ON DELETE CASCADE,
    naam text NOT NULL,
    owe_id uuid NOT NULL REFERENCES owe (owe_id)
);
CREATE INDEX ON beoordelingsdimensie (owe_id);

CREATE TABLE les (
    onderdeel_id uuid PRIMARY KEY REFERENCES onderdeel (onderdeel_id) ON DELETE CASCADE,
    naam text NOT NULL,
    onderwijsweek integer NOT NULL CHECK (onderwijsweek > 0),
    beschrijving text NOT NULL DEFAULT '',
    owe_id uuid NOT NULL REFERENCES owe (owe_id)
);
CREATE INDEX ON les (owe_id);

CREATE TABLE toetsmoment (
    onderdeel_id uuid PRIMARY KEY REFERENCES onderdeel (onderdeel_id) ON DELETE CASCADE,
    naam text NOT NULL,
    soort text NOT NULL CHECK (soort IN ('TOETS', 'OPDRACHT')),
    startweek integer NOT NULL CHECK (startweek > 0),
    deadlineweek integer NOT NULL,
    owe_id uuid NOT NULL REFERENCES owe (owe_id),
    CHECK (startweek <= deadlineweek)
);
CREATE INDEX ON toetsmoment (owe_id);

CREATE TABLE beoordelingscriterium (
    criterium_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    code text NOT NULL,
    naam text NOT NULL,
    weging integer NOT NULL,
    minimumscore integer NOT NULL,
    uitleg text NOT NULL DEFAULT '',
    dimensie_id uuid NOT NULL
        REFERENCES beoordelingsdimensie (onderdeel_id) ON DELETE CASCADE,
    UNIQUE (dimensie_id, code)
);

CREATE TABLE niveau (
    criterium_id uuid NOT NULL
        REFERENCES beoordelingscriterium (criterium_id) ON DELETE CASCADE,
    score integer NOT NULL,
    beschrijving text NOT NULL,
    PRIMARY KEY (criterium_id, score)
);

-- The associations between many objects on both sides (Association Table Mapping).

CREATE TABLE criterium_leeruitkomst (
    criterium_id uuid NOT NULL
        REFERENCES beoordelingscriterium (criterium_id) ON DELETE CASCADE,
    leeruitkomst_id uuid NOT NULL REFERENCES leeruitkomst (onderdeel_id) ON DELETE CASCADE,
    PRIMARY KEY (criterium_id, leeruitkomst_id)
);

CREATE TABLE les_criterium (
    les_id uuid NOT NULL REFERENCES les (onderdeel_id) ON DELETE CASCADE,
    criterium_id uuid NOT NULL
        REFERENCES beoordelingscriterium (criterium_id) ON DELETE CASCADE,
    PRIMARY KEY (les_id, criterium_id)
);

CREATE TABLE toetsmoment_criterium (
    toetsmoment_id uuid NOT NULL REFERENCES toetsmoment (onderdeel_id) ON DELETE CASCADE,
    criterium_id uuid NOT NULL
        REFERENCES beoordelingscriterium (criterium_id) ON DELETE CASCADE,
    PRIMARY KEY (toetsmoment_id, criterium_id)
);

-- The onderdelen that an OWE reuses from another OWE. The row is the reference of BR6.
CREATE TABLE owe_onderdeel (
    owe_id uuid NOT NULL REFERENCES owe (owe_id) ON DELETE CASCADE,
    -- No cascade: an onderdeel that another OWE reuses cannot be deleted (BR13).
    onderdeel_id uuid NOT NULL REFERENCES onderdeel (onderdeel_id),
    PRIMARY KEY (owe_id, onderdeel_id)
);
CREATE INDEX ON owe_onderdeel (onderdeel_id);

CREATE TABLE documentsjabloon (
    documentsjabloon_id uuid PRIMARY KEY DEFAULT gen_random_uuid(),
    naam text NOT NULL UNIQUE,
    soort_document text NOT NULL,
    -- The parts in the order of the document, separated by commas.
    -- One text instead of a table: nothing searches for a part, and the names have no comma.
    onderdelen text NOT NULL,
    opmaak text NOT NULL DEFAULT ''
);

-- migrate:down

DROP TABLE documentsjabloon, owe_onderdeel, toetsmoment_criterium, les_criterium,
    criterium_leeruitkomst, niveau, beoordelingscriterium, toetsmoment, les,
    beoordelingsdimensie, leeruitkomst, onderdeel, evl, owe;
