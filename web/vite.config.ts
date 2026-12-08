import react from "@vitejs/plugin-react";
import { defineConfig } from "vite";

export default defineConfig({
  plugins: [react()],
  build: {
    // Swagger UI comes as one bundle of 1.8 MB that cannot be split.
    // Only the page /swagger/ loads it.
    chunkSizeWarningLimit: 2000,
    rolldownOptions: {
      // Two pages: the app, and Swagger UI at /swagger/.
      input: ["index.html", "swagger/index.html"],
    },
  },
  server: {
    // `npm run dev` passes API calls on to the stack from `docker compose up`.
    proxy: { "/api": "http://localhost:8080" },
    // Swagger UI reads the contract from api/.
    fs: { allow: [".", "../api/openapi.yaml"] },
  },
});
