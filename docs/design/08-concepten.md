# Overkoepelende concepten

Dit hoofdstuk beschrijft de concepten die in meer delen van ICDE terugkomen.

## Domeinmodel

Het domeinmodel legt de begrippen uit de use cases en hun verbanden vast, en controleert het model
tegen de use cases.

### Diagram

![Domeinmodel van ICDE](diagrams/domeinmodel.svg)

### Concepten

De concepten komen uit Noun Phrase Identification: de zelfstandige naamwoorden in de casus, de
Modulebeschrijving en de use case beschrijvingen.
Synoniemen, rollen en dingen buiten het systeem vallen af.
De casus eist minimaal 10 concepten.
Het model heeft er 11: alleen de concepten die een use case nodig heeft.

| Zelfstandig naamwoord | Besluit | Betekenis of reden |
| --- | --- | --- |
| opleiding | concept Opleiding | Een HBO-opleiding, zoals HBO-ICT. UC08 kiest een opleiding. |
| OWE, onderwijseenheid, module | concept OWE | Een onderwijseenheid, zoals OOSE-DT. |
| eenheid van leeruitkomsten | concept EVL | Een deel van een OWE. ICDE genereert de EVL-beschrijving. |
| leeruitkomst, leerdoel | concept Leeruitkomst | Wat een student na de OWE kan. |
| beoordelingsdimensie | concept Beoordelingsdimensie | Een groep criteria in de rubric. |
| beoordelingscriterium | concept Beoordelingscriterium | Een eis in de rubric, de kern van de consistentiecontrole. |
| niveau | concept Niveau | Een score op een criterium, met een beschrijving. |
| les, lesplanning | concept Les | Een les. De lesplanning is de verzameling lessen. |
| toets, opdracht, toetsmoment | concept Toetsmoment | Een toets of opdracht in de toetsplanning. |
| onderdeel, onderwijsonderdeel | concept OWE-onderdeel | Abstract: een leeruitkomst, dimensie, les of toetsmoment die te delen is (D2). |
| documentsjabloon, documentformaat, sjabloon | concept Documentsjabloon | De vorm van een soort document, los van de inhoud. |
| profiel, opleidingsprofiel | geen concept | De HAN kent geen profielen, zie D3. |
| rubric | geen concept | Een dimensie met criteria en niveaus. |
| toetsplanning | geen concept | De verzameling toetsmomenten. |
| onderwijsweek | attribuut | Een weeknummer zonder eigen eigenschappen. |
| ontwikkelaar, coördinator, beheerder | geen concept | Rollen van actoren, geen domeinkennis. |
| OWE-beschrijving, beoordelingsformulier | geen concept | Uitvoer van UC06, niet bewaard. |
| PDF, Word | geen concept | Bestandstype dat de gebruiker kiest in UC06. |
| student, beoordeling | geen concept | ICDE legt geen beoordelingen vast. |
| inconsistentie, dekkingsoverzicht | geen concept | Uitvoer van UC05 en UC08. |
| versie, versiebeheer | geen concept | Een niet-functionele eis voor samenwerken. |
| Brightspace, Osiris | geen concept | Externe systemen zonder koppeling in het prototype. |
| didactiek | geen concept | Een werkwijze, geen ding met gegevens. |

Toelichting bij enkele attributen:

- aantalWeken van OWE is de looptijd in onderwijsweken, zie BR8.
- weging en minimumscore komen uit de rubric.
  In de rubric van OOSE-DT heeft criterium B_Casus1-2 weging 10 en minimum 4.
- soort van Toetsmoment is toets of opdracht.
- soortDocument is OWE-beschrijving, EVL-beschrijving, toetsplanning of beoordelingsformulier.
- gedeeld zegt of andere OWE's het onderdeel kunnen hergebruiken (UC09).
- onderdelen, volgorde en opmaak van Documentsjabloon bepalen welke gegevens het document toont,
  in welke volgorde en hoe.
  Het bestandstype (PDF of Word) is geen attribuut, want de gebruiker kiest het per document in
  UC06.

### Associaties

Een multipliciteit staat bij het concept waarvan je het aantal telt.
De vraag per associatie: met hoeveel B's heeft een A te maken, gedurende het hele bestaan van A?

| Associatie | Multipliciteit | Onderbouwing |
| --- | --- | --- |
| Opleiding biedt OWE aan | 1 : 0..* | Een OWE hoort bij één opleiding, de eigenaar. |
| OWE bestaat uit EVL | 1 : 1..* | De casus: een OWE bestaat uit een of meer EVL's. |
| EVL groepeert Leeruitkomst | 1 : 0..* | UC05 meldt een OWE zonder leeruitkomsten (2A). |
| OWE beoordeelt met Beoordelingsdimensie | 1 : 0..* | Een nieuwe OWE heeft nog geen rubric. |
| Beoordelingsdimensie bestaat uit Beoordelingscriterium | 1 : 1..* | BR10, groep criteria. |
| Beoordelingscriterium onderscheidt Niveau | 1 : 1..* | Zonder niveau valt er niets te scoren. |
| OWE plant Les | 1 : 0..* | Een nieuwe OWE heeft nog geen lessen. |
| OWE plant Toetsmoment | 1 : 0..* | Een nieuwe OWE heeft nog geen toetsen. |
| Beoordelingscriterium toetst Leeruitkomst | 0..* : 1..* | BR1 controleert de kant 0..*. |
| Les draagt bij aan Beoordelingscriterium | 0..* : 0..* | BR2 en BR3. |
| Toetsmoment beoordeelt Beoordelingscriterium | 0..* : 0..* | BR4. |
| OWE hergebruikt OWE-onderdeel | 0..* : 0..* | UC07, BR6, BR7, BR13. |

Lees 0..* : 1..* bij toetst zo: een criterium toetst minstens één leeruitkomst, en een
leeruitkomst wordt door nul of meer criteria getoetst.

Het model gebruikt geen compositie: bijna elk concept bestaat niet zonder zijn OWE, dus compositie
zou overal staan zonder iets toe te voegen.

Documentsjabloon heeft geen associatie, want een sjabloon geldt voor alle OWE's.
UC06 combineert sjabloon en OWE pas bij het genereren.

### Beperkingen die het diagram niet toont

Deze regels gelden ook, maar een multipliciteit kan ze niet tonen.
De codes verwijzen naar de [bedrijfsregels](01-introductie-en-doelen.md#bedrijfsregels).
Een onderdeel van de OWE is een eigen of een hergebruikt onderdeel.

- Een criterium toetst alleen leeruitkomsten van de OWE van zijn dimensie.
- Een les en een toetsmoment koppelen alleen criteria van hun OWE (BR11, BR14).
- onderwijsweek, startweek en deadlineweek liggen binnen aantalWeken van de OWE (BR11, BR14).
- Een OWE hergebruikt alleen onderdelen van een andere OWE met gedeeld = ja.

### Validatie

De tabel toont dat het domeinmodel de gegevens van elke use case bevat.

| Use case | Regels | Gegevens | In het model |
| --- | --- | --- | --- |
| UC01 Beheren OWE | BR8, BR13 | OWE met opleiding en EVL's | OWE, biedt aan, bestaat uit |
| UC02 Beheren leeruitkomsten | BR9, BR13 | Leeruitkomst met EVL | Leeruitkomst, groepeert |
| UC03 Beheren beoordelingscriteria | BR10, BR13 | Rubric, getoetste leeruitkomsten | Beoordelingsdimensie, Beoordelingscriterium, Niveau, toetst |
| UC04 Beheren lesplanning | BR2, BR11, BR13 | Les met criteria | Les, plant, draagt bij aan |
| UC05 Controleren consistentie OWE | BR1 tot en met BR5 | Koppelingen en weken | toetst, draagt bij aan, beoordeelt, startweek, deadlineweek |
| UC06 Genereren document | BR12 | Sjabloon en inhoud van de OWE | Documentsjabloon, OWE met haar onderdelen |
| UC07 Hergebruiken gedeeld onderdeel | BR6, BR7, BR13 | Gedeeld onderdeel | OWE-onderdeel, gedeeld, hergebruikt |
| UC08 Opvragen dekkingsoverzicht | BR1, BR3, BR4 | Per leeruitkomst de criteria, toetsmomenten en lessen | biedt aan, bestaat uit, groepeert, toetst, draagt bij aan, beoordeelt |
| UC09 Delen OWE-onderdeel | | Leeruitkomst of rubric | OWE-onderdeel, gedeeld |
| UC10 Beheren documentsjabloon | BR12 | Sjabloon | Documentsjabloon |
| UC11 Beheren toetsplanning | BR5, BR13, BR14 | Toetsmoment met criteria | Toetsmoment, plant, beoordeelt |

Elke flow past bij de multipliciteiten:

- UC04 flow 6A bewaart een les zonder criteria, dat kan door draagt bij aan 0..*.
- UC05 en UC08 flow 2A melden een OWE zonder leeruitkomsten, dat kan door
  groepeert 0..*.
- Een rubric is een Beoordelingsdimensie met haar criteria en niveaus.
- Een kopie in UC07 is een nieuwe les of een nieuw toetsmoment van de eigen OWE.

## API-conventies

De REST API van de applicatieserver volgt het klassendiagram.
Een endpoint roept één systeemoperatie van een handler aan (Remote Facade).
De namen zijn Nederlands en komen uit het klassendiagram (A6).

Regels voor het pad:

- Elk pad begint met `/api`.
- Daarna volgt het object van de eerste parameter van de systeemoperatie.
  Een operatie met `oweCode` begint bij `/api/owes/{oweCode}`, een operatie met `opleidingNaam`
  bij `/api/opleidingen/{opleidingNaam}`.
- Het zelfstandig naamwoord uit de naam van de operatie wordt het volgende deel van het pad, in
  het meervoud: `toevoegenLes` wordt `/lessen`.
- Een pad gebruikt kleine letters, met een streepje tussen twee woorden.
- Een object in een lijst heeft dezelfde sleutel als in de systeemoperatie, zoals `{onderdeelId}`
  of `{dimensieNaam}`.

De soort operatie bepaalt de HTTP-methode:

| Operatie | Methode | Voorbeeld |
| --- | --- | --- |
| `geef...` | GET | `geefCriteria`: `GET /api/owes/{oweCode}/criteria` |
| `toevoegen...`, `maak...` | POST | `toevoegenLes`: `POST /api/owes/{oweCode}/lessen` |
| Wijzigen van één veld (K8) | PATCH | `PATCH /api/owes/{oweCode}/lessen/{onderdeelId}` |
| `verwijder...` | DELETE | `verwijderOnderdeel`: `DELETE /api/owes/{oweCode}/onderdelen/{onderdeelId}` |
| Een andere operatie die niets wijzigt | GET | `controleer`: `GET /api/owes/{oweCode}/controleer` |
| Een andere operatie die iets wijzigt | POST | `deel`: `POST /api/owes/{oweCode}/onderdelen/{onderdeelId}/deel` |

Bij een andere operatie is de naam van de operatie het laatste deel van het pad.
Zo vindt een ontwikkelaar bij elk endpoint direct de handler.

Regels voor JSON:

- De velden heten zoals de parameters en attributen in het klassendiagram, zoals `onderwijsweek`
  en `criteriumCodes`.
- Een waarde van een enumeratie is de naam uit het klassendiagram, zoals `TOETSPLANNING`.
- Een UUID staat in kleine letters, zonder accolades.
- Bij GET staan de overige parameters in de query string, bij POST en PATCH in de body.
- Een wijziging van een veld stuurt `veld`, `oudeWaarde` en `nieuweWaarde` mee (K8).
- `genereer` geeft geen JSON terug, maar het bestand zelf.
- Een fout geeft een object met het veld `melding`.

De API heeft geen versienummer in het pad.
De gebruikersinterface en de applicatieserver komen uit dezelfde commit, dus ze passen altijd bij
elkaar.
Een versienummer is pas nodig als een ander systeem de API gebruikt, zoals Brightspace.

## Fouten

Elke laag geeft fouten op haar eigen niveau.
Een fout uit een lagere laag lekt niet door naar boven.

- Het domein gooit een OngeldigeInvoerException als invoer een validatieregel overtreedt.
- De datalaag zet een fout van Drogon om in een `std::runtime_error`.
  Zo komt geen Drogon-type boven de datalaag.
- `rest` zet de fouten om in een HTTP-statuscode:

| Fout | Statuscode |
| --- | --- |
| Het JSON-bericht is ongeldig | 400 |
| De OWE of het onderdeel bestaat niet | 404 |
| OWERepository.wijzigVeld geeft false terug (K8) | 409 |
| Een OngeldigeInvoerException, met de melding in het antwoord | 422 |
| Elke andere fout | 500 |

## Gelijktijdig werken

Meerdere ontwikkelaars wijzigen tegelijk dezelfde OWE.
Een wijziging gaat altijd over één veld, en bevat de oorspronkelijke waarde.
De datalaag bewaart de wijziging alleen als het veld nog die waarde heeft (K8).
Anders antwoordt `rest` met HTTP 409, en toont de gebruikersinterface de nieuwste gegevens.
Wijzigingen aan verschillende velden hinderen elkaar niet.
