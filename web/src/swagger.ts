// Shows the contract of the REST API with Swagger UI, at /swagger/.
import { SwaggerUIBundle } from "swagger-ui-dist";
import "swagger-ui-dist/swagger-ui.css";

// Vite copies the contract into the build and gives its URL.
import contract from "../../api/openapi.yaml?url&no-inline";

SwaggerUIBundle({ url: contract, dom_id: "#swagger-ui" });
