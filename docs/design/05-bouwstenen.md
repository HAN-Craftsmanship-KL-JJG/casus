# Bouwstenen

Met de requirements uit de vorige hoofdstukken begint het ontwerp.
Dit hoofdstuk beschrijft de modulestructuur van ICDE in drie niveaus.
Niveau 1 verdeelt ICDE in programma's, elk op een eigen server.
Niveau 2 verdeelt de applicatieserver in lagen.
Niveau 3 werkt de lagen applicatie en domein uit als klassendiagram.
De keuzes A1 tot en met A5 in het hoofdstuk [Ontwerpkeuzes](09-ontwerpkeuzes.md#ontwerpkeuzes)
onderbouwen de structuur.

## Niveau 1: programma's

Het component diagram toont de programma's en de interfaces ertussen.

![Component diagram van ICDE](diagrams/componentdiagram.svg)

Motivatie: ICDE is verdeeld naar taak.
Elk programma heeft één taak uit de tabel, en praat met de andere alleen via de getekende
interfaces.
Twee grenzen zijn een keuze: de regels op een eigen applicatieserver (A1), en het maken van
bestanden op een eigen documentserver (A2).
Die keuzes geven de alternatieven.

| Programma | Taak | Interface die het aanbiedt |
| --- | --- | --- |
| Gebruikersinterface | Toont de schermen en stuurt de systeemoperaties | Geen |
| Applicatieserver | Voert de use cases en de bedrijfsregels uit | REST API, met JSON |
| Documentserver | Maakt van inhoud en opmaak een PDF- of Word-bestand | Omzetten: `POST /convert/{format}` |
| Database | Bewaart de gegevens | SQL |

Een webserver met Caddy levert de gebruikersinterface aan de browser.
Hij stuurt elk verzoek naar `/api` door naar de applicatieserver, en voegt zelf geen logica toe.

Communicatieregels:

- De gebruikersinterface praat alleen met de REST API.
  Zo staat elke regel op de applicatieserver, voor alle gebruikers (A1).
- Alleen de applicatieserver praat met de database en de documentserver.
- De documentserver bewaart niets en roept niemand aan.
  Een fout in een sjabloon raakt dus geen gegevens (A2).
- Elke aanroep gaat van links naar rechts in het diagram.
  Geen programma roept een programma links van zich aan.

## Niveau 2: lagen van de applicatieserver

Het package diagram toont de lagen van de applicatieserver.
Een laag is een map in `api/src/` en een library in de build.

![Package diagram van de applicatieserver](diagrams/pakketdiagram.svg)

| Laag | Taak | Mag gebruiken |
| --- | --- | --- |
| `rest` | Zet HTTP en JSON om in een aanroep van een handler | `applicatie`, `domein`, Drogon, JsonCpp |
| `applicatie` | Een handler per use case, met de systeemoperaties | `domein` |
| `domein` | Domeinklassen, regels, interfaces van repositories en Documentomzetter | Niets |
| `datalaag` | Implementeert de interfaces met PostgreSQL en de documentserver | `domein`, Drogon |
| `main` | Maakt de objecten en verbindt ze bij de start | Alle lagen |

### Communicatieregels

- Een laag gebruikt alleen de lagen in de tabel.
  Er is geen cyclus tussen de lagen.
- Het domein kent geen andere laag en geen library.
  Het is dus zonder database en zonder netwerk te testen.
- Het domein bevat de interfaces van de repositories en van Documentomzetter.
  De datalaag implementeert ze (Dependency Inversion Principle).
  Daarom wijst de pijl van de datalaag naar het domein, en niet andersom.
- Een endpoint in `rest` roept een handler aan, nooit een repository.
  Het leest de domeinobjecten die de handler teruggeeft, en zet ze om in JSON (A5).
- Alleen de datalaag stuurt SQL naar de database en roept de documentserver aan.
- Alleen `main` kent zowel `rest` als `datalaag`.
  Het maakt de repositories en geeft ze aan de handlers (Dependency Injection).

### Wat over een grens gaat

| Grens | Vorm |
| --- | --- |
| Gebruikersinterface en `rest` | JSON over HTTP |
| `rest` en `applicatie` | Strings, getallen en lijsten als parameters, domeinobjecten als resultaat |
| `applicatie` en `domein` | Domeinobjecten |
| `datalaag` en database | SQL met parameters, rijen terug |
| `datalaag` en documentserver | Inhoud en opmaak over HTTP, het bestand terug |

JSON komt alleen in `rest` voor.
Een ander dataformaat wijzigt dus alleen `rest`.
SQL komt alleen in de datalaag voor.
Een andere database wijzigt dus alleen de datalaag.

### Hoe de build de regels controleert

Elke laag is een eigen CMake-library.
Een library ziet alleen de headers van de lagen die ze mag gebruiken.
Een verboden include stopt de build dus, zoals deze include in de applicatielaag:

```text
src/applicatie/OpvragenDekkingHandler.cpp:2:10: fatal error: 'PostgresOpleidingRepository.hpp' file not found
```

De build stopt ook als het domein of de applicatielaag een library linkt.
Twee regels kan de build niet controleren, omdat `rest` de headers van het domein ziet:
een endpoint roept geen repository aan, en stuurt geen SQL.
Een review controleert die twee.

### Patterns per laag

De lagen volgen het Layers pattern met de drie lagen van Fowler.
`rest` is de presentatielaag van de server, `applicatie` en `domein` vormen de domeinlaag, en
`datalaag` is de data source layer.
Per laag gebruikt ICDE deze patterns uit Patterns of Enterprise Application Architecture (PoEAA):

| Laag | Pattern | Waar | Waarom |
| --- | --- | --- | --- |
| `rest` | Remote Facade | Een endpoint per systeemoperatie | Eén netwerkaanroep per stap van de gebruiker, niet één per domeinobject |
| `rest` | Data Transfer Object | Het JSON-bericht van een endpoint | De gebruikersinterface krijgt alleen de gegevens, niet de domeinobjecten |
| `applicatie` | Service Layer | De handlers | Eén ingang per use case, die de domeinobjecten en repositories aanstuurt |
| `domein` | Domain Model | De domeinklassen | Regels zoals BR5 en hergebruik (K6) vragen om objecten met gedrag en polymorfie |
| `domein` | Separated Interface | De interfaces van de repositories en Documentomzetter | Het domein kent de implementatie niet |
| `datalaag` | Repository | De Postgres-repositories | Het domein vraagt objecten op zonder SQL te kennen (K2) |
| `datalaag` | Data Mapper | De Postgres-repositories | Ze zetten rijen om in domeinobjecten, en die blijven vrij van SQL |
| `datalaag` | Gateway | HttpDocumentomzetter | Eén klasse kent het HTTP-verzoek aan de documentserver |
| `datalaag` | Optimistic Offline Lock | OWERepository.wijzigVeld | Twee gebruikers kunnen tegelijk werken zonder vergrendeling (K8) |

Een handler hoort volgens Larman ook bij het GRASP-pattern Controller (K1).

Niet gebruikt:

- Transaction Script en Active Record.
  Beide zetten de regels of de SQL bij elkaar, en dan is het domein niet zonder database te
  testen (A1).
- Identity Map, Unit of Work en Lazy Load.
  Een verzoek laadt één OWE, wijzigt die en bewaart haar.
  Bij het aantal gebruikers van ICDE is een cache of uitgesteld laden niet nodig.
- De web presentation patterns, zoals Page Controller en Template View.
  Die maken HTML op de server, en ICDE maakt de schermen in de browser met React.

### Gebruikersinterface en documentserver

De gebruikersinterface en de documentserver hebben geen lagen.
De gebruikersinterface toont gegevens en heeft geen eigen regels.
De documentserver is één endpoint dat Pandoc of Typst start.
Een indeling in lagen voegt bij deze twee programma's alleen bestanden toe.

## Niveau 3: klassen van applicatie en domein

Niveau 3 werkt de lagen applicatie en domein uit als design class diagram (DCD).

### Aanpak

Een associatie heeft geen naam.
Multipliciteit en rolnaam staan alleen aan de doelkant (Larman 7.4).
De systeemoperaties komen uit de
[system sequence diagrams](06-runtime.md#system-sequence-diagrams).
De GRASP-patterns verdelen de verantwoordelijkheden, en de sequence diagrams controleren het
ontwerp.

### Klassendiagrammen

Het ontwerp staat in zes diagrammen, zodat elk diagram leesbaar blijft.
Elke klasse staat in één diagram volledig, met attributen en operaties.
In een ander diagram staat ze alleen met haar naam.
Elke parameter van een operatie staat op een eigen regel.

De kleur van een klasse toont in welk diagram ze volledig staat.
Een klasse heeft in elk diagram dezelfde kleur.

| Kleur | Diagram waarin de klasse volledig staat |
| --- | --- |
| Blauw | OWE en documentsjabloon |
| Groen | Rubric |
| Geel | Planning |
| Oranje | OWEOnderdeel en hergebruik |
| Paars | Consistentieregels en dekking |
| Grijs | Handlers en repositories |

Soms lopen twee pijlen van dezelfde klasse naar dezelfde klasse, zoals van Planning naar Les.
Dat zijn twee associaties, elk met een eigen rolnaam.
De ene pijl wijst naar de eigen onderdelen van de OWE, zoals `lessen`.
De andere pijl wijst naar de onderdelen die de OWE hergebruikt van een andere OWE, zoals
`hergebruikteLessen` (K6).
Een hergebruikt onderdeel is hetzelfde object als bij de OWE van herkomst, geen kopie (BR6).
Alleen de OWE van herkomst wijzigt het (BR7), dus het ontwerp houdt de twee lijsten apart.
Dit geldt voor OWE en Leeruitkomst, Rubric en Beoordelingsdimensie, en Planning met Les en
Toetsmoment.

#### OWE en documentsjabloon

OWE heeft de EVL's en leeruitkomsten, en één Rubric en één Planning (K9).

![OWE en documentsjabloon van ICDE](diagrams/klassendiagram-owe.svg)

#### Rubric

![Rubric van ICDE](diagrams/klassendiagram-rubric.svg)

#### Planning

![Planning van ICDE](diagrams/klassendiagram-planning.svg)

#### OWEOnderdeel en hergebruik

Leeruitkomst, Beoordelingsdimensie, Les en Toetsmoment zijn een OWEOnderdeel.
Alleen Les en Toetsmoment zijn Kopieerbaar (K6).

![OWEOnderdeel en hergebruik van ICDE](diagrams/klassendiagram-onderdeel.svg)

#### Consistentieregels en dekking

![Consistentieregels en dekking van ICDE](diagrams/klassendiagram-controle.svg)

#### Handlers en repositories

![Handlers en repositories van ICDE](diagrams/klassendiagram-handlers.svg)

### Van domeinmodel naar ontwerp

De elf concepten zijn elf klassen met dezelfde naam, zonder streepje: OWEOnderdeel.
Net als het domeinmodel gebruikt het klassendiagram geen compositie.
OWEOnderdeel krijgt een id (UUID), waarmee UC07 en UC09 een onderdeel aanwijzen.
Rubric en Planning zijn ontwerpklassen zonder concept in het domeinmodel (K9).
Het attribuut aantalWeken van OWE staat in Planning, omdat alleen de planning de looptijd gebruikt.

Elke associatie is navigeerbaar in één richting, van eigenaar naar onderdeel en van les of
toetsmoment naar criterium, zonder cyclus (Low Coupling).
Een vraag in de andere richting gaat naar een klasse met overzicht, zoals Planning voor de lessen
bij een criterium en OWERepository.wordtHergebruikt voor BR13.

### Traceerbaarheid

#### Per use case

| Use case | Handler | Klassen en operaties |
| --- | --- | --- |
| UC01 | BeheerOWEHandler | Opleiding.maakOWE, OWE.toevoegenEVL, OWE.verwijderEVL |
| UC02 | BeheerOWEHandler | OWE.toevoegenLeeruitkomst, EVL.toevoegenLeeruitkomst |
| UC03 | BeheerRubricHandler | Rubric.toevoegenDimensie, Beoordelingsdimensie.toevoegenCriterium |
| UC04 | BeheerPlanningHandler | Rubric.zoekCriteria, Planning.toevoegenLes, LesDraagtBijRegel |
| UC05 | ControleerConsistentieHandler | Consistentieregel met vijf regels, Overtreding |
| UC06 | GenereerDocumentHandler | Documentsjabloon.maakInhoud, Documentomzetter.zetOm |
| UC07 | HergebruikOnderdeelHandler | OWE.bevat, OWEOnderdeel.hergebruikIn, kopieerNaar |
| UC08 | OpvragenDekkingHandler | Opleiding.bepaalDekking, OWE.bepaalDekking, Dekking.voegToe |
| UC09 | DeelOnderdeelHandler | OWEOnderdeel.deel |
| UC10 | BeheerDocumentsjabloonHandler | Documentsjabloon |
| UC11 | BeheerPlanningHandler | Planning.toevoegenToetsmoment, ToetsdrukRegel |

De namen van de use cases staan in het
[overzicht use cases](01-introductie-en-doelen.md#overzicht-use-cases).

Verwijderen gaat zo:

- Een leeruitkomst, dimensie, les of toetsmoment: BeheerOWEHandler.verwijderOnderdeel en
  OWE.verwijder.
  Eén operatie is genoeg, omdat het allemaal een OWEOnderdeel is.
  OWE geeft de vraag door aan Rubric en Planning (K9).
- Een criterium is geen OWEOnderdeel: BeheerRubricHandler.verwijderCriterium en
  Beoordelingsdimensie.verwijderCriterium.
- Een EVL is geen OWEOnderdeel: BeheerOWEHandler.verwijderEVL en OWE.verwijderEVL.
- Een OWE: BeheerOWEHandler.verwijderOWE en OWERepository.verwijder.

#### Per bedrijfsregel

Per regel de klasse die de regel controleert, en het sequence diagram (SD) dat de regel toont.
De regels zonder SD horen bij CRUD use cases, zie de
[aanpak van de sequence diagrams](06-runtime.md#aanpak).

| Regel | Klasse en operatie | SD |
| --- | --- | --- |
| BR1 | LeeruitkomstGetoetstRegel, met Beoordelingscriterium.toetst | BR1 |
| BR2 | LesDraagtBijRegel, met Les.heeftCriteria | controleer, toevoegenLes |
| BR3 | CriteriumHeeftLesRegel, met Les.dekt | controleer |
| BR4 | CriteriumBeoordeeldRegel, met Toetsmoment.beoordeelt | controleer |
| BR5 | ToetsdrukRegel, met Toetsmoment.omvat | BR5, toevoegenToetsmoment |
| BR6 | OWEOnderdeel.hergebruikIn bewaart een verwijzing, geen kopie | opnemenOnderdeel |
| BR7 | Alleen de OWE die het onderdeel in de eigen lijsten heeft, wijzigt het | - |
| BR8 | Opleiding.maakOWE met de eerste EVL, OWE.verwijderEVL, OWERepository.zoek | - |
| BR9 | EVL.toevoegenLeeruitkomst, met OWE voor een uniek nummer | - |
| BR10 | Rubric.toevoegenDimensie, Beoordelingsdimensie.toevoegenCriterium, verwijderCriterium | - |
| BR11 | Planning.toevoegenLes, controleerWeek, Rubric.zoekCriteria | toevoegenLes, opnemenKopie |
| BR12 | BeheerDocumentsjabloonHandler, met DocumentsjabloonRepository.zoek | - |
| BR13 | verwijderOnderdeel, verwijderCriterium, verwijderOWE, OWERepository.wordtHergebruikt | - |
| BR14 | Planning.toevoegenToetsmoment, controleerWeek, Rubric.zoekCriteria | toevoegenToetsmoment |

### Wat niet in de diagrammen staat

- Getters en setters, omdat ze weinig informatie toevoegen (Larman 7.6).
- Constructors, omdat de maak-operaties al tonen wie wat maakt (K7).
- Wijzigen en bekijken bij de CRUD use cases.
  Een handler controleert een nieuwe waarde met dezelfde regels als bij toevoegen.
  Daarna wijzigt hij één veld met OWERepository.wijzigVeld (K8).
  Het objectId is de UUID waaronder de datalaag het object bewaart.
- Foutmeldingen: een validatieregel of exceptional flow gooit een OngeldigeInvoerException,
  zoals flow 2A van UC05 en flow 4A van UC04, UC06, UC07 en UC11.
- De gebruikersinterface en de implementatie van de repositories en van Documentomzetter, die bij
  blok 2 horen.
