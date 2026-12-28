// Pattern: none, starts Swagger UI.
// Shows the contract of the REST API with Swagger UI, at /swagger/.
// The browser bundle: the package root also loads Node code that Vite warns about.
import SwaggerUIBundle from "swagger-ui-dist/swagger-ui-bundle.js";
import "swagger-ui-dist/swagger-ui.css";

// Vite copies the contract into the build and gives its URL.
import contract from "../../api/openapi.yaml?url&no-inline";

SwaggerUIBundle({ url: contract, dom_id: "#swagger-ui" });
