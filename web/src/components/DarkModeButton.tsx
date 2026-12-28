// Pattern: none, a React component for the layout.
// A button that switches between light and dark mode.
import { useEffect, useState, useSyncExternalStore } from "react";
import { useTranslation } from "react-i18next";

import { MoonIcon, SunIcon } from "./icons";

const storageKey = "colorScheme";
const deviceIsDark = window.matchMedia("(prefers-color-scheme: dark)");

export function DarkModeButton() {
  const { t } = useTranslation();
  const [choice, setChoice] = useState(() => localStorage.getItem(storageKey));
  // Without a choice, the setting of the device counts, also when it changes at sunset.
  const deviceScheme = useSyncExternalStore(subscribe, getDeviceScheme);
  const isDark = (choice ?? deviceScheme) === "dark";

  // style.css has both colours in light-dark(), and the browser picks one from this property.
  useEffect(() => {
    document.documentElement.style.colorScheme = choice ?? "";
  }, [choice]);

  function toggle() {
    const newChoice = isDark ? "light" : "dark";
    localStorage.setItem(storageKey, newChoice);
    setChoice(newChoice);
  }

  // The icon shows the mode that a click gives.
  // The name stays the same, because a screen reader reads aria-pressed as on or off.
  return (
    <button
      type="button"
      className="icon-button"
      title={t("Dark mode")}
      aria-label={t("Dark mode")}
      aria-pressed={isDark}
      onClick={toggle}
    >
      {isDark ? <SunIcon /> : <MoonIcon />}
    </button>
  );
}

function subscribe(onChange: () => void) {
  deviceIsDark.addEventListener("change", onChange);
  return () => {
    deviceIsDark.removeEventListener("change", onChange);
  };
}

function getDeviceScheme() {
  return deviceIsDark.matches ? "dark" : "light";
}
