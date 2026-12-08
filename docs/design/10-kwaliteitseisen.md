# Kwaliteitseisen

Dit hoofdstuk koppelt de eisen uit de casus aan het ontwerp, en werkt de
[kwaliteitsdoelen](01-introductie-en-doelen.md#kwaliteitsdoelen) uit in scenario's.

## Eisen uit de casus

De [traceerbaarheid](05-bouwstenen.md#traceerbaarheid) koppelt de use cases en
bedrijfsregels aan het ontwerp.
Deze tabel doet dat voor de eisen uit de casus en de wensen van de opdrachtgever.

| Eis | Ontwerp | Status |
| --- | --- | --- |
| Samenwerken zonder versieconflicten | Veldwaardecontrole in PostgreSQL (K8) | Ontworpen |
| Scheiding van inhoud en vorm | Documentsjabloon, Documentomzetter (K5), UC10 | Ontworpen |
| Document als PDF of Word, geheel of deels | Bestandstype, onderdelen (UC06), A2 | Ontworpen |
| EVL-beschrijving en toetsplanning | SoortDocument, zie onder | Ontworpen |
| Gegevensvalidatie van een OWE | Validatie in de domeinklassen (S1), UC05 | Ontworpen |
| Inconsistenties detecteren | Consistentieregel en vijf regels (K4) | Ontworpen |
| Lessen sluiten aan op toetsen | CriteriumHeeftLesRegel, CriteriumBeoordeeldRegel | Ontworpen |
| Meer dan 3 toetsen in een week | ToetsdrukRegel (BR5), ook in UC11 | Ontworpen |
| Onderdelen delen binnen HBO-ICT | OWEOnderdeel.deel, OWEOnderdeel.hergebruikIn (K6) | Ontworpen |
| Overzicht van de dekking | Opleiding.bepaalDekking, Dekking.voegToe | Ontworpen |
| Uitbreidbaar | Nieuwe regel is een nieuwe klasse, nieuw sjabloon is data | Ontworpen |
| Inloggen door ICDE zelf | Geen, zie C1 | Open, blok 2 |
| Iterative Grading | Geen, ICDE legt geen beoordelingen vast | Buiten het prototype |
| Koppeling Brightspace, Osiris | Geen, het prototype heeft geen koppeling | Buiten het prototype |

De toetsplanning als tabel en als overzicht per week zijn twee documentsjablonen van de soort
TOETSPLANNING.
Een latere koppeling roept dezelfde systeemoperaties aan als de gebruikersinterface.

## Kwaliteitsscenario's

Elk scenario beschrijft een situatie en het gedrag dat ICDE dan toont.

| Kwaliteit | Scenario | Hoe het ontwerp het haalt |
| --- | --- | --- |
| Correctheid | Een ontwikkelaar laat een OWE controleren | Elke regel is een eigen klasse, apart te testen zonder database (K4, A1) |
| Uitbreidbaarheid | De opdrachtgever wil een nieuwe consistentieregel | Een nieuwe klasse, geen wijziging in bestaande klassen (K4) |
| Uitbreidbaarheid | Een opleiding wil een ander documentformaat | De functioneel beheerder past een sjabloon aan, zonder nieuwe code (K5, UC10) |
| Samenwerken | Twee ontwikkelaars wijzigen hetzelfde veld | De tweede wijziging krijgt HTTP 409 en ziet de nieuwste waarde (K8) |
| Vervangbaarheid | Het team vervangt PostgreSQL of het dataformaat | Alleen de datalaag of `rest` wijzigt (A4) |
| Beschikbaarheid | Een documentsjabloon loopt vast | Alleen de documentserver hangt, de andere use cases werken door (A2) |
