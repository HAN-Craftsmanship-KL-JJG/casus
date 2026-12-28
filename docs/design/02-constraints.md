# Randvoorwaarden

Dit hoofdstuk noemt wat vastligt voordat het ontwerp begint.
Het ontwerp kiest alleen binnen deze grenzen.

## Uit de casus

| Randvoorwaarde | Gevolg voor het ontwerp |
| --- | --- |
| Het resultaat is een prototype dat aantoont dat de belangrijkste requirements te realiseren zijn | Koppelingen met andere systemen vallen buiten het prototype |
| Op termijn koppelt ICDE met Brightspace en Osiris | Een koppeling roept dezelfde systeemoperaties aan als de gebruikersinterface |
| ICDE is flexibel in formaten en uitbreidbaar, zodat het HAN-breed inzetbaar is | Regels en documentformaten zijn uit te breiden zonder bestaande klassen te wijzigen |

## Techniek

De docenten hebben de taal, de frameworks en de libraries goedgekeurd.

| Randvoorwaarde | Reden |
| --- | --- |
| C++20 met Clang, CMake en vcpkg | Het team kent C++ |
| Drogon als webframework | Routing, JSON en een PostgreSQL-client in één library |
| PostgreSQL als database | Drogon ondersteunt PostgreSQL het best |
| React met TypeScript voor de gebruikersinterface | Veel gebruikt en goed te leren |
| Pandoc en Typst voor PDF- en Word-bestanden | Sjablonen zijn te wijzigen terwijl ICDE draait (UC10) |
| Het prototype werkt hetzelfde op macOS en Windows | Het team ontwikkelt op beide |

## Conventies

- De diagrammen gebruiken standaard UML, getekend in PlantUML.
- Klassen, operaties en paden van de API gebruiken de Nederlandse namen uit het domeinmodel.
- Datums en tijden staan in ISO 8601, een UUID in kleine letters zonder accolades.
