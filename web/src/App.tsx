// Pattern: uses Gateway.
// The menu, the logged-in user and the version around every screen.
import { useTranslation } from "react-i18next";
import { Link, NavLink, Route, Routes, useLocation, useMatch } from "react-router";

import { api } from "./api/client";
import type { User } from "./api/types";
import { type State, useApi } from "./api/useApi";
import { DarkModeButton } from "./components/DarkModeButton";
import { LanguageChoice } from "./components/LanguageChoice";
import { PageHeading } from "./components/PageHeading";
import { StatusMessage } from "./components/StatusMessage";
import { UserContext, useHasRole } from "./components/useHasRole";
import { useScrollToActive } from "./components/useScrollToActive";
import { ViewCoveragePage } from "./pages/ViewCoveragePage";
import { CourseUnitsPage } from "./pages/CourseUnitsPage";
import { CourseUnitPage } from "./pages/CourseUnitPage";
import { DocumentTemplatesPage } from "./pages/DocumentTemplatesPage";
import { programmeUrl } from "./pages/urls";

// useApi needs the same function on every render. Inside a component these would be new ones.
const loadStatus = () => api.GET("/api/status");
const loadUser = () => api.GET("/api/user");

// Logs out of ICDE and then of Pocket ID. The next visit asks for the passkey again.
const logoutUrl =
  "/oauth2/sign_out?rd=" + encodeURIComponent("https://auth.icde.nl/api/oidc/end-session");

export function App() {
  const { t } = useTranslation();
  const { state: user } = useApi(loadUser);

  return (
    <UserContext value={user}>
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
        <Login user={user} />
      </header>
      <main id="main" tabIndex={-1}>
        <Routes>
          <Route path="/" element={<CourseUnitsPage />} />
          <Route path="/coverage" element={<ViewCoveragePage />} />
          <Route path="/programmes/:programmeName/course-units" element={<CourseUnitsPage />} />
          <Route
            path="/programmes/:programmeName/course-units/:code/:tab?"
            element={<CourseUnitPage />}
          />
          <Route path="/programmes/:programmeName/coverage" element={<ViewCoveragePage />} />
          <Route path="/document-templates" element={<DocumentTemplatesPage />} />
          <Route path="*" element={<PageHeading>{t("This page does not exist.")}</PageHeading>} />
        </Routes>
      </main>
      <Version />
      <StatusMessage />
    </UserContext>
  );
}

function MainMenu() {
  const { t } = useTranslation();
  const { pathname } = useLocation();
  const navRef = useScrollToActive(pathname);
  const canViewCoverage = useHasRole(["programme-coordinator", "guest"]);
  const { programmeName, page } = useMatch("/programmes/:programmeName/:page/*")?.params ?? {};
  // The menu keeps the chosen programme.
  // Without one, these two addresses go to the first programme, see ProgrammeChoice.
  const courseUnitsUrl =
    programmeName === undefined ? "/" : programmeUrl(programmeName, "course-units");
  const coverageUrl =
    programmeName === undefined ? "/coverage" : programmeUrl(programmeName, "coverage");
  // The page of a course unit also belongs to this item of the menu.
  // A NavLink to "/" does not know that, so this item is a Link.
  const isCourseUnits = pathname === "/" || page === "course-units";

  return (
    <nav ref={navRef} aria-label={t("Main menu")}>
      <Link
        to={courseUnitsUrl}
        className={isCourseUnits ? "active" : ""}
        aria-current={isCourseUnits}
      >
        {t("Course units")}
      </Link>
      {canViewCoverage && <NavLink to={coverageUrl}>{t("Coverage")}</NavLink>}
      <NavLink to="/document-templates">{t("Document templates")}</NavLink>
    </nav>
  );
}

// This fails when the login has expired, and always with `docker compose up` on a laptop.
// See docs/login.md.
function Login({ user }: { user: State<User> }) {
  const { t } = useTranslation();

  if (user.kind === "loading") {
    return null;
  }
  if (user.kind === "failed") {
    return <span>{t("Not logged in")}</span>;
  }
  return (
    <span>
      {user.data.name} <a href={logoutUrl}>{t("log out")}</a>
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
