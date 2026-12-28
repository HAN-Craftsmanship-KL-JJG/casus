// Pattern: none, a React component for the layout.
// A list to choose the language of the screens from, behind an icon.
// It is a real <select>, so the keyboard and a phone work without extra code.
import { useTranslation } from "react-i18next";

import { languages, storageKey } from "../language/i18n";
import { GlobeIcon } from "./icons";

export function LanguageChoice() {
  const { t, i18n } = useTranslation();

  return (
    <div className="icon-button icon-select">
      <GlobeIcon />
      <select
        title={t("Language")}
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
    </div>
  );
}
