// The client for the REST API.
// Its types come from api/openapi.yaml: `npm run generate` writes them to schema.ts.
import createClient from "openapi-fetch";

import type { paths } from "./schema";

export const api = createClient<paths>();
