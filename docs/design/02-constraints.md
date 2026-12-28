# Constraints

This chapter lists what is fixed before the design starts.
The design chooses only within these limits.

## From the case

| Constraint | Consequence for the design |
| --- | --- |
| The result is a prototype that shows that the most important requirements can be met | Connections with other systems are outside the prototype |
| In time, ICDE connects with Brightspace and Osiris | A connection calls the same system operations as the user interface |
| ICDE is flexible in formats and extensible, so the whole HAN can use it | Rules and document formats can be added without changing existing classes |

## Technology

The teachers have approved the language, the frameworks and the libraries.

| Constraint | Reason |
| --- | --- |
| C++20 with Clang, CMake and vcpkg | The team knows C++ |
| Drogon as web framework | Routing, JSON and a PostgreSQL client in one library |
| PostgreSQL as database | Drogon supports PostgreSQL best |
| React with TypeScript for the user interface | Widely used and easy to learn |
| Pandoc and Typst for PDF and Word files | Templates can change while ICDE runs (UC10) |
| The prototype works the same on macOS and Windows | The team develops on both |

## Conventions

- The diagrams use standard UML, drawn in PlantUML.
- Classes, operations and paths of the API use the English names from the domain model.
  The [Glossary](12-glossary.md#dutch-terms) gives the Dutch term of the case for each name.
- Dates and times are in ISO 8601, a UUID is in lowercase without braces.
