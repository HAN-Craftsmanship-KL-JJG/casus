// Pattern: none, settings for the build.

import react from "@vitejs/plugin-react";
import { defineConfig } from "vite";

export default defineConfig({
  plugins: [react()],
  build: {
    // The first versions that know light-dark() in style.css.
    // For older browsers, Vite rewrites it to a media query that only follows the device,
    // and then DarkModeButton changes nothing.
    cssTarget: ["chrome123", "edge123", "firefox120", "safari17.5"],
    // Swagger UI comes as one bundle of 1.8 MB that cannot be split.
    // Only the page /swagger/ loads it.
    chunkSizeWarningLimit: 2000,
    rolldownOptions: {
      // Two pages: the app, and Swagger UI at /swagger/.
      input: ["index.html", "swagger/index.html"],
    },
  },
  server: {
    // `npm run dev` passes API calls on to port 8080 on this laptop.
    // There is no login on a laptop, so these headers stand in for the proxy. See docs/login.md.
    proxy: {
      "/api": {
        target: "http://localhost:8080",
        headers: {
          "X-Auth-Request-User": "00000000-0000-0000-0000-000000000000",
          "X-Auth-Request-Email": "developer@icde.nl",
          "X-Auth-Request-Preferred-Username": "developer",
          // All roles, so every screen works. Remove a role to see what another user sees.
          "X-Auth-Request-Groups":
            "course-developer,programme-coordinator,functional-administrator",
        },
      },
    },
    // Swagger UI reads the contract from api/.
    fs: { allow: [".", "../api/openapi.yaml"] },
  },
});
