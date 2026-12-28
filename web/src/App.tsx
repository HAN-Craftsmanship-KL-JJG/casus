// Pattern: uses Gateway.
// The menu, the logged-in user and the version around every screen.
import { useTranslation } from "react-i18next";
import { Link, NavLink, Route, Routes, useLocation } from "react-router";

import { api } from "./api/client";
import { useApi } from "./api/useApi";
import { DarkModeButton } from "./components/DarkModeButton";
import { LanguageChoice } from "./components/LanguageChoice";
import { PageHeading } from "./components/PageHeading";
import { StatusMessage } from "./components/StatusMessage";
import { useScrollToActive } from "./components/useScrollToActive";
import { ViewCoveragePage } from "./pages/ViewCoveragePage";
import { CourseUnitsPage } from "./pages/CourseUnitsPage";
import { CourseUnitPage } from "./pages/CourseUnitPage";
import { DocumentTemplatesPage } from "./pages/DocumentTemplatesPage";

// useApi needs the same function on every render. Inside a component these would be new ones.
const loadStatus = () => api.GET("/api/status");
const loadUser = () => api.GET("/api/user");

// Logs out of ICDE and then of Pocket ID. The next visit asks for the passkey again.
const logoutUrl =
  "/oauth2/sign_out?rd=" + encodeURIComponent("https://auth.icde.nl/api/oidc/end-session");

export function App() {
  const { t } = useTranslation();

  return (
    <>
      <a href="#main" className="skip-link">
        {t("Skip the menu")}
      </a>
      <header>
        <strong>ICDE</strong>
        <MainMenu />
        <div className="settings">
          <LanguageChoice />
          <DarkModeButton />
        </div>
        <Login />
      </header>
      <main id="main" tabIndex={-1}>
        <Routes>
          <Route path="/" element={<CourseUnitsPage />} />
          <Route path="/course-units/:code/:tab?" element={<CourseUnitPage />} />
          <Route path="/coverage" element={<ViewCoveragePage />} />
          <Route path="/document-templates" element={<DocumentTemplatesPage />} />
          <Route path="*" element={<PageHeading>{t("This page does not exist.")}</PageHeading>} />
        </Routes>
      </main>
      <Version />
      <StatusMessage />
    </>
  );
}

function MainMenu() {
  const { t } = useTranslation();
  const { pathname } = useLocation();
  const navRef = useScrollToActive(pathname);
  // A course unit has its own path, but belongs to this item of the menu.
  // So this item is a Link, because a NavLink only knows its own path.
  const isCourseUnits = pathname === "/" || pathname.startsWith("/course-units/");

  return (
    <nav ref={navRef} aria-label={t("Main menu")}>
      <Link to="/" className={isCourseUnits ? "active" : ""} aria-current={isCourseUnits}>
        {t("Course units")}
      </Link>
      <NavLink to="/coverage">{t("Coverage")}</NavLink>
      <NavLink to="/document-templates">{t("Document templates")}</NavLink>
    </nav>
  );
}

// This fails when the login has expired, and always with `docker compose up` on a laptop.
// See docs/login.md.
function Login() {
  const { t } = useTranslation();
  const { state } = useApi(loadUser);

  if (state.kind === "loading") {
    return null;
  }
  if (state.kind === "failed") {
    return <span>{t("Not logged in")}</span>;
  }
  return (
    <span>
      {state.data.name} <a href={logoutUrl}>{t("log out")}</a>
    </span>
  );
}

function Version() {
  const { t } = useTranslation();
  const { state } = useApi(loadStatus);

  if (state.kind === "loading") {
    return null;
  }
  return (
    <footer>
      {state.kind === "loaded"
        ? `${state.data.name} ${state.data.version}`
        : t("The application server does not answer.")}
    </footer>
  );
}
