// Pattern: Gateway, the only way to the REST API.
// This also gives the stub one place to step in.
// The types come from api/openapi.yaml. A path or field that is not in there stops the build.
import createClient from "openapi-fetch";

import type { paths } from "./schema";

export const api = createClient<paths>();
