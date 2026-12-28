// Lints the frontend. Check: npm run lint
import eslint from "@eslint/js";
import react from "@eslint-react/eslint-plugin";
import jsxA11y from "eslint-plugin-jsx-a11y-x";
import reactHooks from "eslint-plugin-react-hooks";
import { defineConfig, globalIgnores } from "eslint/config";
import tseslint from "typescript-eslint";

export default defineConfig(
  globalIgnores(["dist", "src/api/schema.ts"]),
  eslint.configs.recommended,
  tseslint.configs.strictTypeChecked,
  tseslint.configs.stylisticTypeChecked,
  reactHooks.configs.flat.recommended,
  {
    languageOptions: {
      parserOptions: {
        // This file is not in tsconfig.json, so it gets a default project.
        projectService: { allowDefaultProject: ["eslint.config.js"] },
      },
    },
  },
  {
    // Checks React and accessibility, and keeps components short enough to read in one go.
    files: ["src/**/*.tsx"],
    extends: [react.configs["strict-type-checked"], jsxA11y.configs.strict],
    rules: {
      complexity: ["error", 8],
      curly: "error",
      eqeqeq: "error",
      "max-lines-per-function": ["error", { max: 60, skipBlankLines: true, skipComments: true }],
      "no-nested-ternary": "error",
    },
  },
);
