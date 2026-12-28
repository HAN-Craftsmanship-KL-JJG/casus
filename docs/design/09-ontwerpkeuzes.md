# Ontwerpkeuzes

Dit hoofdstuk bevat alle ontwerpkeuzes, de architectuurbeslissingen van arc42.
Elke keuze noemt het probleem, de alternatieven met hun nadeel, en de keuze.
De code van een keuze toont het onderwerp: D voor het domeinmodel, A voor de architectuur, K voor
het klassendiagram en S voor de sequence diagrams.

## Domeinmodel

### D1 Minimum 0 bij de consistentieregels

Probleem: BR1 tot en met BR4 zeggen "minstens één".
Welke multipliciteit krijgen die associaties?

Alternatief: 1..*, zoals de regels zeggen.
Dan kan ICDE een OWE met een inconsistentie niet bewaren, en kan UC05 die niet melden.

Keuze: 0..*.
Een ontwikkelaar legt eerst een les vast en koppelt later de criteria.
UC04 waarschuwt dan, maar slaat de les wel op (flow 6A).

### D2 Generalisatie OWE-onderdeel

Probleem: UC09 deelt "een onderdeel, zoals een leeruitkomst of een rubric".
Leeruitkomst, Beoordelingsdimensie, Les en Toetsmoment zijn allemaal te delen.
Hoe toont het model dat?

Alternatief: een aparte associatie hergebruikt per soort onderdeel.
Dat zijn vier lijnen die hetzelfde zeggen.

Keuze: een abstract concept OWE-onderdeel met vier specialisaties.
De generalisatie laat zien dat delen (UC09) en hergebruiken (UC07) voor alle vier hetzelfde
werken.
Een gedeelde dimensie neemt haar criteria en niveaus mee.
Een kopie (UC07, flow 3A) is een nieuw onderdeel van de eigen OWE, geen hergebruik.

### D3 Geen concept Profiel

Probleem: de casus noemt delen "tussen opleidingen en profielen".

Alternatief: een concept Profiel, als specialisatie binnen een opleiding.
De HAN kent zulke profielen niet, en Opleiding dekt dit al.

Keuze: geen concept Profiel.
ICDE deelt alleen binnen HBO-ICT, dus een onderdeel is gedeeld of niet.
Het attribuut gedeeld legt dat vast, en een gedeeld onderdeel is zichtbaar voor elke andere OWE.

### D4 Les en Toetsmoment hangen aan de OWE, niet aan een EVL

Probleem: de [begrippen](12-woordenlijst.md#begrippen) zeggen dat een EVL leeruitkomsten groepeert
en de toetsen die ze beoordelen.
In de lesplanning van OOSE-DT staat ook per les een EVL.

Alternatief: een directe associatie van Les en Toetsmoment naar EVL.
Die EVL volgt al uit de criteria: criterium, leeruitkomst, EVL.
Een directe associatie is dus dubbel en kan tegenspreken.

Keuze: Les en Toetsmoment hangen aan de OWE, zonder redundante associatie.

## Architectuur

### A1 Waar draait de domeinlogica?

Probleem: de consistentieregels, de validatieregels en het genereren van documenten moeten ergens
draaien.
Meerdere gebruikers werken tegelijk aan dezelfde OWE.

Alternatieven:

- In de gebruikersinterface, met een server die alleen gegevens opslaat.
  Dan draait elke regel op elke client.
  Een latere koppeling met Brightspace of Osiris moet de regels opnieuw bouwen.
- In de database, als stored procedures en constraints.
  Een regel als BR5 (toetsen per week) is dan moeilijk te schrijven en te testen.
  De regels hangen dan af van één databaseproduct, en OO-patterns zoals Strategy zijn niet
  bruikbaar.

Keuze: een eigen applicatie- en domeinlaag op de applicatieserver.
Elke regel staat op één plaats, voor alle gebruikers en latere koppelingen.
Gebruikersinterface en database zijn vervangbaar zonder het domein te wijzigen (Low Coupling).

### A2 Waar wordt het bestand gemaakt?

Probleem: UC06 maakt van de inhoud van een OWE een PDF- of Word-bestand.
Dat is zwaar werk, en het voert de opmaak uit die de functioneel beheerder aanpast (UC10).

Alternatieven:

- In het domein: Documentsjabloon maakt zelf het bestand.
  Dan hangt het domein af van de programma's die het bestand maken, en is het moeilijk te testen.
- Op de applicatieserver, buiten het domein.
  Een trage of vastgelopen omzetting hindert dan alle andere use cases.
  Een fout in een sjabloon draait dan op de server die bij alle gegevens kan.

Keuze: een eigen documentserver, achter de interface Documentomzetter.

- De applicatieserver bestuurt: hij kent de regels en de gegevens.
  De documentserver rekent: hij krijgt inhoud en opmaak, en geeft een bestand terug.
- De documentserver bewaart niets en kan niet bij de database.
  Een fout in een sjabloon raakt dus geen gegevens.
- De interface hoort bij het domein, de implementatie niet, net als bij de repositories
  (Dependency Inversion Principle).
- De documentserver is vervangbaar zonder het domein te wijzigen (Low Coupling).

Gevolg: het maken van een bestand is een aanroep over het netwerk.
Is de documentserver niet bereikbaar, dan is er geen document gemaakt, zoals de postconditie bij
falen van UC06 zegt.
Dat is een technische fout, geen flow van de use case.

### A3 Hoe wacht een handler op de database?

Probleem: Drogon voert een query uit op een eigen thread.
Een handler vraagt een repository om gegevens en heeft het antwoord nodig om verder te gaan.
De applicatie en het domein mogen geen Drogon-types gebruiken, zodat ze zonder database te testen
zijn.

Alternatieven:

- Een callback: de repository roept een functie aan zodra het antwoord er is.
  Dan bestaat elke handler en elke test uit geneste functies, en is de code moeilijk te lezen.
- Coroutines van Drogon: de code leest als gewone code, maar elke repository en handler geeft
  `drogon::Task` terug.
  Dan hangen domein en applicatie af van Drogon, en kan de build de lagen niet meer controleren.

Keuze: de repository wacht op het antwoord, met `execSqlSync` van Drogon.
Een repository geeft gewone C++-types terug, zoals `std::vector<Opleiding>`.
Een unittest vervangt de repository door een versie in het geheugen.

Gevolg: een verzoek houdt een thread van de webserver bezet tot de database antwoordt.
Bij het aantal gebruikers van ICDE is dat geen probleem.
Wordt het dat wel, dan voert de rest-laag de handler uit op een eigen thread.
Handlers en repositories blijven dan hetzelfde.

### A4 Modules per laag of per functie?

Probleem: de code van de applicatieserver moet in modules.
De build moet de communicatieregels kunnen controleren.

Alternatieven:

- Een module per functie, met het endpoint, de handler en de repository van één use case.
  Alle use cases gebruiken OWE en haar delen.
  Elke module hangt dan af van een gedeelde module met het domein, en binnen een module kan een
  endpoint toch SQL sturen.
- Eén module, met een map per laag als afspraak.
  De build ziet dan geen verboden include, en alleen een review vindt een fout.

Keuze: een module per laag, als eigen CMake-library.
Elke library mag alleen de lagen van de
[communicatieregels](05-bouwstenen.md#communicatieregels) gebruiken.
Een verboden include stopt de build.

Gevolg: een nieuwe use case raakt vier mappen: `rest`, `applicatie`, `domein` en `datalaag`.

### A5 Wat geeft een handler terug aan de rest-laag?

Probleem: een endpoint heeft de gegevens van de handler nodig om JSON te maken.

Alternatieven:

- Een Data Transfer Object per resultaat, in de applicatielaag.
  Dan kent `rest` alleen de applicatielaag.
  Maar elke systeemoperatie krijgt een extra klasse met dezelfde velden als een domeinklasse, en
  een wijziging in het domein raakt twee klassen.
- JSON in de handler.
  Dan hangt de applicatielaag af van JsonCpp, en leest elke test van een handler JSON.

Keuze: de handler geeft domeinobjecten terug, en `rest` zet ze om in JSON.
`rest` leest de domeinobjecten alleen.

Gevolg: `rest` ziet de headers van het domein.
De build kan dus niet voorkomen dat een endpoint een repository aanroept.
Een review controleert dat.

### A6 Hoe heten de endpoints van de API?

Probleem: de paden en JSON-velden van de REST API hebben namen nodig.
Het domeinmodel, het klassendiagram en de code gebruiken Nederlandse namen.

Alternatieven:

- Engelse namen, zoals `/api/courses`.
  Dan vertaalt `rest` elke naam, en heet hetzelfde ding in de API anders dan in het ontwerp.
- Een pad per systeemoperatie, zoals `POST /api/onderwijseenheden/{code}/controleer`.
  Dan is de handler direct te vinden, maar de API is dan RPC en geen REST.
  De HTTP-methode draagt dan geen betekenis meer.

Keuze: Nederlandse namen uit het klassendiagram, en paden die een ding noemen, volgens de
[API-conventies](08-concepten.md#api-conventies).
Eén naam geldt in het domeinmodel, de code en de API.
Het OpenAPI-contract koppelt elk pad aan zijn systeemoperatie, zodat de handler toch te vinden is.

### A7 Wie regelt het inloggen?

Probleem: elke use case eist een ingelogde gebruiker, en ICDE staat open op internet.
De applicatieserver moet weten wie een verzoek doet, zonder dat een client dat kan vervalsen.

Alternatieven:

- Eigen accounts met wachtwoorden in de database.
  Dan bewaart ICDE wachtwoorden, en bouwt het team zelf hashen, herstellen en blokkeren.
- De gebruikersinterface logt in bij Pocket ID en stuurt bij elke aanroep een token mee.
  Dan staat het token in de browser, waar een script het kan lezen.
  RFC 10017 raadt dit af voor een zakelijke toepassing.
- De applicatieserver logt zelf in bij Pocket ID en houdt een sessie bij.
  Dan schrijft het team zelf beveiligingscode in C++.

Keuze: Pocket ID en OAuth2 Proxy regelen het inloggen, vóór de webserver.

- Pocket ID bewaart de accounts, en gebruikers loggen in met een passkey.
- De proxy vraagt OAuth2 Proxy bij elk verzoek of de gebruiker is ingelogd.
  Daarna geeft de proxy de gebruiker en diens groepen door in headers.
- De rest-laag leest de gebruiker uit die headers.
  Applicatie en domein krijgen een gewone waarde, zonder Drogon (A1).
- ICDE bevat geen inlogcode, en het token komt niet in de browser.

Gevolg: de applicatieserver vertrouwt de headers.
Dat is veilig, omdat alleen de webserver hem bereikt en de proxy de headers van de browser
verwijdert.
Een latere koppeling met SURFconext vervangt alleen Pocket ID in de instellingen van OAuth2 Proxy.

## Klassendiagram

### K1 Een handler per use case

Probleem: ICDE heeft 11 use cases met samen meer dan 30 systeemoperaties.
Welke klasse ontvangt ze (GRASP Controller)?

Alternatieven:

- Eén facade controller ICDE.
  Alle operaties staan dan in één klasse, met lage cohesie (bloated controller).
- Een eigen handler voor elk van de 11 use cases.
  Vier handlers doen dan hetzelfde: een OWE ophalen, een onderdeel toevoegen en de OWE bewaren.

Keuze: een use case controller per use case, met het achtervoegsel Handler.
CRUD use cases van dezelfde actor over dezelfde gegevens delen een handler, tot ongeveer 10
systeemoperaties.

- UC01 en UC02 delen BeheerOWEHandler.
- UC04 en UC11 delen BeheerPlanningHandler.
- UC03 heeft met dimensies, criteria en niveaus genoeg operaties voor een eigen handler.

Use cases van verschillende actoren veranderen om verschillende redenen, en delen dus geen handler
(Single Responsibility Principle).

### K2 Repositories vinden de objecten

Probleem: een handler krijgt een code of naam en moet het object vinden.
De database draait op een eigen server.

Alternatieven:

- Een rootobject Catalogus, zoals Store bij Larman.
  Dat laadt alle opleidingen voor elke vraag.
- Statische zoekoperaties, zoals OWE.zoek(code).
  Dan kent elke domeinklasse de database, en is ze moeilijk te testen.

Keuze: een repository-interface per ingang: OWERepository, OpleidingRepository en
DocumentsjabloonRepository.
De interface hoort bij het domein, de implementatie bij de datalaag.
Zo hangt het domein niet af van de database (Dependency Inversion Principle).

### K3 De delen van OWE geven alle gegevens

Probleem: de consistentieregels, de dekking en de documenten hebben alle leeruitkomsten,
criteria, lessen en toetsmomenten van een OWE nodig.
Daar horen ook de hergebruikte onderdelen bij.

Alternatief: elke regel zoekt zelf in EVL's, dimensies en hergebruik.
Dan kent elke regel de structuur van OWE.

Keuze: de klasse met de lijst geeft de gegevens (Information Expert).
OWE heeft geefLeeruitkomsten, Rubric geefCriteria, en Planning geefLessen en geefToetsmomenten.
Ze geven eigen en hergebruikte onderdelen samen, zodat de rest van het systeem het verschil niet
ziet (information hiding).

### K4 Een klasse per consistentieregel

Probleem: UC05 past BR1 tot en met BR5 toe.
De opdrachtgever kan regels toevoegen of wijzigen.

Alternatieven:

- Een operatie per regel in OWE.
  OWE krijgt dan meer taken, en elke nieuwe regel wijzigt OWE.
- Alle regels in ControleerConsistentieHandler.
  Dan staat domeinlogica in de handler, en kunnen UC04 en UC11 de regels niet hergebruiken.

Keuze: een interface Consistentieregel, met een klasse per regel.

- ControleerConsistentieHandler loopt de lijst regels af en weet niet welke regels er zijn.
- Een nieuwe regel is een nieuwe klasse, zonder wijziging van bestaande code (Open/Closed
  Principle).
- BeheerPlanningHandler hergebruikt LesDraagtBijRegel (BR2) en ToetsdrukRegel (BR5) in stap 6
  van UC04 en UC11.
- ToetsdrukRegel heeft het maximum als attribuut, dus een andere grens vraagt geen nieuwe klasse.

Deze opzet lijkt op het Strategy pattern.

### K5 Documentsjabloon maakt de inhoud van het document

Probleem: ICDE scheidt inhoud en vorm (UC06).
De functioneel beheerder wil sjablonen aanpassen zonder programmeur (UC10).
Het bestand zelf maakt de documentserver (A2).

Alternatieven:

- OWE.genereer(sjabloon).
  OWE kent dan de opmaak, en dat is niet zijn taak (High Cohesion).
- Een generatorklasse per soort document.
  Een nieuwe soort document vraagt dan een programmeur.
- Documentsjabloon maakt ook het bestand.
  Dan roept een domeinklasse de documentserver aan, en is ze niet te testen zonder die server.

Keuze: Documentsjabloon maakt de inhoud, want het kent zijn onderdelen (Information Expert).
De interface Documentomzetter maakt van de inhoud een bestand.

- zoekOntbrekendeGegevens voert stap 4 uit.
  maakInhoud en Documentomzetter.zetOm voeren samen stap 5 uit.
- zoekOntbrekendeGegevens en maakInhoud krijgen de onderdelen die de ontwikkelaar in stap 3 koos.
  Een lege lijst betekent alle onderdelen van het sjabloon (flow 3A).
- maakInhoud geeft de inhoud als tekst terug, zonder opmaak.
- GenereerDocumentHandler geeft de inhoud, de opmaak van het sjabloon en het bestandstype aan
  zetOm.
- zetOm geeft de inhoud van een PDF- of Word-bestand terug, daarom byte[].
- Documentsjabloon kent OWE alleen als parameter: een dependency, geen associatie.

### K6 Hergebruik: verwijzing of kopie

Probleem: UC07 neemt een gedeeld onderdeel op in een OWE, als verwijzing of als kopie.
Een verwijzing toont altijd de actuele versie (BR6).
Een kopie hangt niet meer af van het origineel (flow 3A), en kan alleen van een les of
toetsmoment.
Hoe komt een kopie in de OWE?

Alternatieven:

- De gebruikersinterface vult het toevoegscherm met het origineel.
  Flow 3A heeft die stap niet: het systeem neemt de kopie zelf op, zonder invoer van de
  ontwikkelaar.
- Een abstracte operatie kopieerNaar op OWEOnderdeel.
  Die geeft bij Leeruitkomst en Beoordelingsdimensie een fout, en dat schendt het Liskov
  Substitution Principle.
  Een gekopieerde leeruitkomst heeft een EVL en een nieuw nummer nodig (BR9).
  Een gekopieerd criterium verliest zijn leeruitkomsten, terwijl het er minstens één toetst.

Keuze: een interface Kopieerbaar met de operatie kopieerNaar(planning), die Les en Toetsmoment
elk op hun eigen manier uitwerken (Polymorphism).

- Stap 2: HergebruikOnderdeelHandler.geefGedeeldeOnderdelen haalt de gedeelde onderdelen op die
  de OWE nog niet bevat (OWE.bevat).
- Stap 4: de polymorfe operatie OWEOnderdeel.hergebruikIn(owe) voegt het originele object toe aan
  de lijst hergebruikt van zijn soort, dus de OWE ziet elke wijziging meteen.
  Een leeruitkomst gaat naar OWE, een dimensie naar Rubric, een les of toetsmoment naar Planning.
  Zo test de handler de soort niet (Polymorphism).
- Flow 3A: HergebruikOnderdeelHandler.opnemenKopie controleert dat het onderdeel Kopieerbaar is,
  en roept kopieerNaar aan (S3).
- De kopie heeft geen criteria, want die horen bij de andere OWE.
  UC05 meldt dat (BR2, BR4), en de ontwikkelaar koppelt daarna eigen criteria.
- Flow 4A: OWERepository.zoekGedeeldOnderdeel vindt een verwijderd origineel niet, en de handler
  meldt dat.

### K7 De eigenaar maakt een onderdeel

Probleem: welke klasse maakt een nieuw onderdeel (GRASP Creator)?

Alternatief: de handler maakt het onderdeel en geeft het aan de eigenaar.
Dan kent de handler de constructors van het domein, en controleert de eigenaar zijn regels pas
achteraf.

Keuze: de klasse die het onderdeel bevat.

| Klasse | Maakt |
| --- | --- |
| Opleiding | OWE, met de eerste EVL |
| OWE | EVL, Rubric en Planning |
| Rubric | Beoordelingsdimensie met het eerste criterium |
| Planning | Les en Toetsmoment |
| EVL | Leeruitkomst |
| Beoordelingsdimensie | Beoordelingscriterium |

Gevolgen:

- Opleiding.maakOWE krijgt de gegevens van de eerste EVL mee, want BR8 eist minstens één EVL.
  Zo bestaat er geen OWE zonder EVL.
- Rubric.toevoegenDimensie krijgt de gegevens van het eerste criterium mee, want een dimensie
  bestaat uit minstens één criterium (BR10).
- Verwijderen weigert het laatste exemplaar.
  OWE.verwijderEVL weigert de laatste EVL (BR8) en een EVL met leeruitkomsten (BR9).
  Beoordelingsdimensie.verwijderCriterium weigert het laatste criterium (BR10).
- De handler krijgt bij een les of toetsmoment de criteriumcodes, niet de criteria zelf.
  Rubric.zoekCriteria zoekt ze op in de eigen en hergebruikte dimensies van de OWE.
  Een code van een andere OWE vindt Rubric niet, en dat geeft een fout.
  Zo dwingt het ontwerp BR11 en BR14 af.
- De private operatie Planning.controleerWeek controleert onderwijsweek, startweek en
  deadlineweek (BR11, BR14).

### K8 Conflicterende veldwijzigingen weigeren

Probleem: twee ontwikkelaars wijzigen hetzelfde veld van dezelfde OWE.
Zonder controle kan de tweede wijziging de eerste overschrijven.
Wijzigingen aan verschillende velden moeten wel mogelijk blijven.

Alternatieven:

- Een vergrendeling per veld.
  Deze vraagt om vrijgave of een vervaltijd wanneer iemand de applicatie verlaat.
- Een versienummer op de hele OWE.
  Dit weigert ook wijzigingen aan verschillende velden.

Keuze: de datalaag bewaart een wijziging alleen als het veld nog de oorspronkelijke waarde heeft.

- De applicatie stuurt het veld, de oorspronkelijke en de nieuwe waarde (OWERepository.wijzigVeld).
- De datalaag controleert en wijzigt in één UPDATE-opdracht.
  De WHERE-voorwaarde vergelijkt met IS NOT DISTINCT FROM, zodat de vergelijking ook werkt bij NULL.
- PostgreSQL voert elke UPDATE-opdracht op de nieuwste versie van de rij uit (MVCC).
  Van twee gelijktijdige wijzigingen aan hetzelfde veld slaagt dus alleen de eerste.
- Wijkt de waarde af, dan geeft wijzigVeld false terug.
  De gebruiker krijgt de nieuwste gegevens, en houdt de eigen invoer om te vergelijken.

Gevolg: een wijziging die daarna is teruggedraaid naar de oorspronkelijke waarde, ziet de controle
niet.

### K9 OWE splitsen in Rubric en Planning

Probleem: OWE had 19 operaties.
EVL's, rubric, lesplanning, toetsplanning, hergebruik en dekking stonden in één klasse.
Elke wijziging in een van die taken raakt OWE (lage cohesie).

Alternatieven:

- Alles in OWE laten.
  Dat volgt Information Expert, maar OWE wordt een god class.
- Gegevens en gedrag scheiden: OWE houdt de lijsten, een serviceklasse maakt en controleert de
  onderdelen.
  Dan bewaakt OWE zijn eigen gegevens niet meer (anemic domain model), en kent de service de
  lijsten van OWE.

Keuze: OWE splitsen naar taak, met het gedrag bij de gegevens.

- Rubric beheert de beoordelingsdimensies en zoekt criteria op (BR10).
- Planning beheert de lessen en toetsmomenten en controleert de weken (BR11, BR14).
- OWE houdt de EVL's en leeruitkomsten (BR8, BR9) en de dekking.
- Rubric en Planning hebben elk een eigen verwijder, bevat en zoekOnderdeel, voor de eigen en
  hergebruikte onderdelen in hun lijsten (Information Expert).
- OWE.verwijder, bevat en zoekOnderdeel doorzoeken de leeruitkomsten van OWE, en vragen daarna
  Rubric en Planning.
  OWE kent de lijsten van Rubric en Planning dus niet.
  verwijder en bevat geven bij Rubric en Planning een boolean terug.
  Zo weet OWE of het onderdeel gevonden is, zonder de soort te testen.
- OWE maakt Rubric en Planning en heeft er precies één van (Creator).

Rubric en Planning zijn Pure Fabrication: het domeinmodel kent ze niet.
De namen komen wel uit de casus: de rubric van een OWE en de toetsplanning.
OWE heeft nu 10 operaties, Rubric 8 en Planning 10.

Gevolg: het domeinmodel heeft één associatie hergebruikt naar OWEOnderdeel.
Het ontwerp splitst die in een lijst per soort, bij het deel dat die soort beheert.
OWEOnderdeel.hergebruikIn kiest de lijst, zodat geen klasse de soort test (K6).

## Sequence diagrams

### S1 Controle bij de gegevens

Probleem: waar staan de controles voor exceptional flows, zoals 4A in UC04?

Alternatief: de handler controleert alle invoer.
Dan kent de handler de regels van het domein en wordt hij een bloated controller.

Keuze: het object met de gegevens controleert ze (Information Expert).
Planning controleert de week, Rubric de criteria, Toetsmoment de volgorde van start- en
deadlineweek.
De handler controleert alleen of er iets te doen is, zoals 2A in UC05 en UC08.

### S2 Overtreding kent haar onderdelen

Probleem: UC04 en UC11 melden alleen overtredingen van het nieuwe onderdeel (6A).
Een regel controleert de hele OWE.

Alternatieven:

- Een tweede operatie `controleer(owe, onderdeel)` op elke regel.
  Dan heeft elke regel twee bijna gelijke operaties.
- De handler controleert BR2 zelf.
  Dan staat BR2 op twee plaatsen, en voor BR5 werkt het niet.

Keuze: Overtreding kent haar onderdelen en beantwoordt `betreft(onderdeel)`.
De handler filtert daarmee, en elke regel blijft op één plaats.
Een criterium is geen OWEOnderdeel, dus Overtreding kent voor BR3 en BR4 ook `0..1 criterium`.

### S3 Kopie via toevoegen

Probleem: een kopie (UC07, 3A) moet in de lijst van haar soort, en Planning controleert de week
(BR11, BR14).

Alternatief: Planning of de handler vraagt de kopie en test de soort.
Dan vervangt een switch op de soort het Polymorphism.

Keuze: `Kopieerbaar.kopieerNaar(planning)`.
Een Les roept `planning.toevoegenLes` aan, een Toetsmoment `planning.toevoegenToetsmoment`, zonder
criteria.
Zo controleert Planning de week zoals bij toevoegen.
