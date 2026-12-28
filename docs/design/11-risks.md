# Risico's en technische schuld

Dit hoofdstuk controleert of het ontwerp consistent is met de requirements, en noemt de risico's
die het ontwerp bewust neemt.

## Consistentie met de requirements

De controle gaat in twee richtingen, zoals bij de
[validatie van het domeinmodel](08-concepts.md#validatie).
Elke use case, bedrijfsregel en eis heeft een klasse en een operatie.
Elke klasse en operatie dient een use case, regel of eis.

### Wat klopt

- Elke use case heeft een handler, zie de [traceerbaarheid](05-building-blocks.md#traceerbaarheid).
- Elke bedrijfsregel heeft een klasse die haar controleert.
  Acht regels staan ook in een sequence diagram.
- Elke systeemoperatie uit de SSD's is een operatie van een handler, met dezelfde naam en
  parameters.
- Elk sequence diagram gebruikt alleen operaties en associaties uit het klassendiagram, met
  getters en constructors als uitzondering.
- Handlers en repositories dienen de systeemoperaties.
  Overtreding en Dekking dienen UC05 en UC08.
  De datalaag weigert conflicterende veldwijzigingen via PostgreSQL (K8).
- Elke exceptional flow van de uitgewerkte use cases geeft een OngeldigeInvoerException.

### Inconsistenties

C2 is in deze versie verwerkt.
Van C1 is het inloggen gebouwd (A7), de controle van de rol volgt met de use cases.

#### C1 Het ontwerp kent geen gebruiker of rol

Probleem: elke use case eist een ingelogde gebruiker, en ICDE regelt het inloggen zelf.
Onderwijsontwikkelaar en opleidingscoördinator zijn aparte rollen.
UC08 en UC09 zijn alleen voor de opleidingscoördinator, UC10 alleen voor de functioneel beheerder.
Het ontwerp kent geen gebruiker of rol.

Alternatief: elke systeemoperatie krijgt de gebruiker als parameter.
Dan kan een client zich voordoen als een andere gebruiker.

Verbetering: Pocket ID en OAuth2 Proxy regelen het inloggen, vóór de webserver (A7).
De proxy geeft de gebruiker en diens groepen door in headers, die een client niet kan vervalsen.
De remote facade leest de gebruiker uit die headers en controleert de rol.
Een groep in Pocket ID is een rol.
Use cases van verschillende actoren delen geen handler (K1), dus dat is één controle per handler.

#### C2 Een kopie kan buiten de looptijd vallen

Probleem: UC07 flow 3A neemt een kopie op, maar de use case had geen flow voor een kopie die BR11
of BR14 overtreedt.
Een les in week 8 past niet in een OWE van 7 weken.
Het ontwerp gooit dan een OngeldigeInvoerException (SD opnemenKopie).

Alternatief: de kopie krijgt de laatste week van de eigen OWE.
Dan wijzigt het systeem gegevens zonder dat de ontwikkelaar het weet.

Verbetering: UC07 krijgt flow 3A2A, die de ongeldige week meldt.

## Risico's

| Risico | Gevolg | Maatregel |
| --- | --- | --- |
| Een endpoint roept toch een repository aan of stuurt SQL | De lagen lopen door elkaar | Een review controleert de twee regels die de build niet ziet (A5) |
| Productie en ontwikkeling delen één server en één doco-cd | Een fout op `develop` kan productie raken | Geaccepteerd voor een prototype |
