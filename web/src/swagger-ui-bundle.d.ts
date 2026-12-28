// Pattern: none, types for a library.
// Types for the browser bundle of Swagger UI, which swagger.ts imports.
// @types/swagger-ui-dist types only the package root, which also loads Node code.
declare module "swagger-ui-dist/swagger-ui-bundle.js" {
  import type { SwaggerUIBundle } from "swagger-ui-dist";

  const bundle: SwaggerUIBundle;
  export default bundle;
}
