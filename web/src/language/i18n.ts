// Pattern: none, settings for the translations with react-i18next.
// The English text in the code is also the key of its translation.
// The code then stays readable, and English needs no file of its own.
import i18n from "i18next";
import LanguageDetector from "i18next-browser-languagedetector";
import { initReactI18next } from "react-i18next";

import german from "./de-DE.json";
import french from "./fr-FR.json";
import dutch from "./nl-NL.json";

// The Dutch file decides which texts exist.
// The compiler checks that the other files have the same ones.
type Translations = typeof dutch;
export type Text = keyof Translations;

const translations: Record<string, { translation: Translations }> = {
  "nl-NL": { translation: dutch },
  "de-DE": { translation: german },
  "fr-FR": { translation: french },
};

// The names are in the language itself, so users recognise their own.
// The tags have a region (BCP 47), because dates and numbers differ per region.
export const languages = [
  { tag: "en-GB", name: "English" },
  { tag: "nl-NL", name: "Nederlands" },
  { tag: "de-DE", name: "Deutsch" },
  { tag: "fr-FR", name: "Français" },
];

// The place in localStorage for the choice of the user.
export const storageKey = "language";

// This makes a text without a translation a type error in `t`.
declare module "i18next" {
  interface CustomTypeOptions {
    resources: { translation: Translations };
    keySeparator: false;
    nsSeparator: false;
  }
}

// A screen reader needs the language to pronounce the texts.
i18n.on("languageChanged", (tag) => {
  document.documentElement.lang = tag;
});

void i18n
  .use(LanguageDetector)
  .use(initReactI18next)
  .init({
    resources: translations,
    supportedLngs: languages.map(({ tag }) => tag),
    fallbackLng: "en-GB",
    // The choice of the user comes first, then the languages of the browser.
    // Without caches, only a choice is stored, and not the language that the browser gave.
    detection: {
      order: ["localStorage", "navigator"],
      lookupLocalStorage: storageKey,
      caches: [],
    },
    // The keys are sentences. Without this, i18next splits them at each "." and ":".
    keySeparator: false,
    nsSeparator: false,
    // React already escapes the values.
    interpolation: { escapeValue: false },
  });

export default i18n;
