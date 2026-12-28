// Pattern: none, a React component for the layout.
// A list to choose the language of the screens from.
import { useTranslation } from "react-i18next";

import { languages, storageKey } from "../language/i18n";

export function LanguageChoice() {
  const { t, i18n } = useTranslation();

  return (
    <select
      aria-label={t("Language")}
      value={i18n.resolvedLanguage}
      onChange={(event) => {
        localStorage.setItem(storageKey, event.target.value);
        void i18n.changeLanguage(event.target.value);
      }}
    >
      {languages.map(({ tag, name }) => (
        <option key={tag} value={tag} lang={tag}>
          {name}
        </option>
      ))}
    </select>
  );
}
