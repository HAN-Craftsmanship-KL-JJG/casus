# Oplossingsstrategie

Dit hoofdstuk vat de belangrijkste keuzes samen.
Het hoofdstuk [Ontwerpkeuzes](09-design-choices.md#ontwerpkeuzes) geeft per keuze de alternatieven.

| Doel | Aanpak | Keuze |
| --- | --- | --- |
| Elke regel op één plaats, voor alle gebruikers en latere koppelingen | Een eigen applicatie- en domeinlaag op de applicatieserver | A1 |
| De build bewaakt de structuur | Een library per laag, met vaste afhankelijkheden | A4 |
| Zwaar werk met documenten hindert de rest niet | Een aparte documentserver achter de interface Documentomzetter | A2 |
| Regels toevoegen zonder bestaande klassen te wijzigen | Een klasse per consistentieregel achter één interface | K4 |
| Inhoud en vorm gescheiden | Documentsjabloon maakt de inhoud, de opmaak is data | K5 |
| Onderdelen delen tussen OWE's | Een verwijzing naar hetzelfde onderdeel, of een kopie | K6 |
| Samenwerken zonder versieconflicten | De database weigert een wijziging aan een veld dat intussen is gewijzigd | K8 |
| Een OWE blijft overzichtelijk | OWE delegeert aan Rubric en Planning | K9 |

Het domein volgt het Domain Model pattern: de regels staan in de klassen die de gegevens hebben.
De GRASP-patterns verdelen de verantwoordelijkheden over die klassen.
