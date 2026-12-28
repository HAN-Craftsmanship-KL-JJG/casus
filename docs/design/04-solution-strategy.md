# Solution strategy

This chapter summarises the most important choices.
The chapter [Design choices](09-design-choices.md#design-choices) gives the alternatives of each
choice.

| Goal | Approach | Choice |
| --- | --- | --- |
| Each rule in one place, for all users and later connections | A separate application and domain layer on the application server | A1 |
| The build guards the structure | A library per layer, with fixed dependencies | A4 |
| Heavy work with documents does not slow down the rest | A separate document server behind the interface DocumentConverter | A2 |
| Add rules without changing existing classes | A class per consistency rule behind one interface | K4 |
| Content and form separated | DocumentTemplate makes the content, the layout is data | K5 |
| Share parts between course units | A reference to the same part, or a copy | K6 |
| Working together without version conflicts | The database refuses a change to a field that has changed in the meantime | K8 |
| A course unit stays easy to understand | CourseUnit delegates to Rubric and Planning | K9 |

The domain follows the Domain Model pattern: the rules are in the classes that have the data.
The GRASP patterns divide the responsibilities over those classes.
