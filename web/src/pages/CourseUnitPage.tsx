// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// One course unit. The page loads it and passes it to the open tab.
// The tabs do not know each other (Low Coupling).
import { type ComponentType, useCallback, useState } from "react";
import { useTranslation } from "react-i18next";
import { Link, useNavigate, useParams } from "react-router";

import { api } from "../api/client";
import type { Change, CourseUnit } from "../api/types";
import { useApi } from "../api/useApi";
import { ActionButton } from "../components/ActionButton";
import { EditButton, EditHint } from "../components/EditButton";
import { EditableField } from "../components/EditableField";
import { Loaded } from "../components/Loaded";
import { PageHeading } from "../components/PageHeading";
import { useScrollToActive } from "../components/useScrollToActive";
import type { Text } from "../language/i18n";
import { AssessmentsTab } from "../tabs/AssessmentsTab";
import { CheckConsistencyTab } from "../tabs/CheckConsistencyTab";
import { ConsistencyCount } from "../tabs/ConsistencyCount";
import { GenerateDocumentTab } from "../tabs/GenerateDocumentTab";
import { LearningOutcomesTab } from "../tabs/LearningOutcomesTab";
import { LessonsTab } from "../tabs/LessonsTab";
import { ReusePartTab } from "../tabs/ReusePartTab";
import { RubricTab } from "../tabs/RubricTab";
import type { TabProps } from "../tabs/tab";
import { courseUnitUrl, programmeUrl } from "./urls";

interface TabItem {
  path: string;
  title: Text;
  Tab: ComponentType<TabProps>;
  // Shown after the title.
  Badge?: ComponentType<{ courseUnit: CourseUnit }>;
}

// A new tab needs one line here and no change in the other tabs (Open/Closed Principle).
const tabs: TabItem[] = [
  { path: "learning-outcomes", title: "Learning outcomes", Tab: LearningOutcomesTab },
  { path: "rubric", title: "Rubric", Tab: RubricTab },
  { path: "assessments", title: "Assessments", Tab: AssessmentsTab },
  { path: "lessons", title: "Lessons", Tab: LessonsTab },
  { path: "reuse", title: "Reuse", Tab: ReusePartTab },
  { path: "consistency", title: "Consistency", Tab: CheckConsistencyTab, Badge: ConsistencyCount },
  { path: "document", title: "Document", Tab: GenerateDocumentTab },
];

export function CourseUnitPage() {
  const { t } = useTranslation();
  // The route always has a programme and a code. The type of useParams does not know that.
  const { programmeName = "", code = "", tab } = useParams();
  const load = useCallback(
    () => api.GET("/api/course-units/{code}", { params: { path: { code } } }),
    [code],
  );
  const { state, reload } = useApi(load);
  // The page keeps this, so the fields stay unlocked when the user opens another tab.
  const [isEditing, setIsEditing] = useState(false);
  const active = tabs.find(({ path }) => path === tab) ?? tabs[0];

  return (
    <>
      {/* Without a course unit there is no other heading, for example for an unknown code. */}
      {state.kind === "failed" && <PageHeading>{code}</PageHeading>}
      <Loaded state={state}>
        {(courseUnit) => (
          <>
            <CourseUnitHeading
              programmeName={programmeName}
              courseUnit={courseUnit}
              reload={reload}
              isEditing={isEditing}
              onEdit={setIsEditing}
              tabTitle={t(active.title)}
            />
            <Tabs programmeName={programmeName} courseUnit={courseUnit} active={active} />
            <active.Tab courseUnit={courseUnit} isEditing={isEditing} reload={reload} />
          </>
        )}
      </Loaded>
    </>
  );
}

interface TabsProps {
  programmeName: string;
  courseUnit: CourseUnit;
  active: TabItem;
}

function Tabs({ programmeName, courseUnit, active }: TabsProps) {
  const { t } = useTranslation();
  const navRef = useScrollToActive(active.path);

  return (
    <nav ref={navRef} className="tabs" aria-label={t("Parts of the course unit")}>
      {tabs.map((item) => (
        <Link
          key={item.path}
          to={`${courseUnitUrl(programmeName, courseUnit.code)}/${item.path}`}
          className={item === active ? "active" : ""}
          aria-current={item === active}
        >
          {t(item.title)}
          {item.Badge !== undefined && <item.Badge courseUnit={courseUnit} />}
        </Link>
      ))}
    </nav>
  );
}

type CourseUnitHeadingProps = TabProps & {
  programmeName: string;
  onEdit: (isEditing: boolean) => void;
  tabTitle: string;
};

function CourseUnitHeading({
  programmeName,
  courseUnit,
  isEditing,
  reload,
  onEdit,
  tabTitle,
}: CourseUnitHeadingProps) {
  const { t } = useTranslation();
  const navigate = useNavigate();
  const params = { path: { code: courseUnit.code } };

  return (
    <>
      <p className="label">
        {t("Programme")}:{" "}
        <Link to={programmeUrl(programmeName, "course-units")}>{programmeName}</Link>
      </p>
      <div className={isEditing ? "heading sticky" : "heading"}>
        <PageHeading part={tabTitle}>{`${courseUnit.code} · ${courseUnit.name}`}</PageHeading>
        <div className="actions">
          <EditButton
            roles={["course-developer", "programme-coordinator"]}
            isEditing={isEditing}
            onChange={onEdit}
          />
          <ActionButton
            subject={courseUnit.code}
            confirm={t("Remove {{code}} with all its parts?", { code: courseUnit.code })}
            send={() => api.DELETE("/api/course-units/{code}", { params })}
            onDone={() => navigate(programmeUrl(programmeName, "course-units"))}
          >
            {t("Remove")}
          </ActionButton>
        </div>
      </div>
      {isEditing && <EditHint />}
      <CourseUnitFields courseUnit={courseUnit} isEditing={isEditing} reload={reload} />
    </>
  );
}

function CourseUnitFields({ courseUnit, isEditing, reload }: TabProps) {
  const { t } = useTranslation();
  const params = { path: { code: courseUnit.code } };
  const editing = {
    isEditing,
    save: (body: Change) => api.PATCH("/api/course-units/{code}", { params, body }),
    onSaved: reload,
    onConflict: reload,
  };

  return (
    <dl className="summary">
      {/* The heading has the name too, so style.css hides this one until it is a field. */}
      <div className="name">
        <dt>{t("Name")}</dt>
        <dd>
          <EditableField label={t("Name")} field="name" value={courseUnit.name} {...editing} />
        </dd>
      </div>
      <div>
        <dt>{t("Credits")}</dt>
        <dd>
          <EditableField
            label={t("Credits")}
            field="credits"
            value={courseUnit.credits}
            {...editing}
          />
        </dd>
      </div>
      <div>
        <dt>{t("Number of weeks")}</dt>
        <dd>
          <EditableField
            label={t("Number of weeks")}
            field="numberOfWeeks"
            value={courseUnit.numberOfWeeks}
            {...editing}
          />
        </dd>
      </div>
    </dl>
  );
}
