// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// UC10: the templates for documents, with the parts to show and the layout.
import { useState } from "react";
import { useTranslation } from "react-i18next";

import { api } from "../api/client";
import type { Change, DocumentTemplate } from "../api/types";
import { useApi } from "../api/useApi";
import { ActionButton } from "../components/ActionButton";
import { AddForm } from "../components/AddForm";
import { EditButton, EditHint } from "../components/EditButton";
import { EditableField } from "../components/EditableField";
import { Select, TextArea, TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { type DocumentKind, documentKinds, toOptions } from "../components/kinds";
import type { Role } from "../components/useHasRole";
import { Loaded } from "../components/Loaded";
import { PageHeading } from "../components/PageHeading";
import { Table } from "../components/Table";

const administrator: Role[] = ["functional-administrator"];
const loadTemplates = () => api.GET("/api/document-templates");

export function DocumentTemplatesPage() {
  const { t } = useTranslation();
  const { state, reload } = useApi(loadTemplates);
  const [isEditing, setIsEditing] = useState(false);

  return (
    <>
      <div className="heading">
        <PageHeading>{t("Document templates")}</PageHeading>
        <div className="actions">
          <AddTemplate onSaved={reload} />
          <EditButton roles={administrator} isEditing={isEditing} onChange={setIsEditing} />
        </div>
      </div>
      {isEditing && <EditHint roles={administrator} />}
      <Loaded state={state}>
        {(templates) => (
          <Table
            columns={[t("Name"), t("Kind of document"), t("Parts"), t("Layout")]}
            hasActions={isEditing}
            empty={t("There are no templates yet.")}
            rows={templates.map((template) => (
              <TemplateRow
                key={template.name}
                template={template}
                isEditing={isEditing}
                reload={reload}
              />
            ))}
          />
        )}
      </Loaded>
    </>
  );
}

interface TemplateRowProps {
  template: DocumentTemplate;
  isEditing: boolean;
  reload: () => Promise<void>;
}

function TemplateRow({ template, isEditing, reload }: TemplateRowProps) {
  const { t } = useTranslation();
  const params = { path: { templateName: template.name } };

  return (
    <tr>
      <td>{template.name}</td>
      <td>{t(documentKinds[template.documentKind])}</td>
      <td>{template.parts.join(", ")}</td>
      <td>
        <EditableField
          label={t("Layout")}
          field="layout"
          roles={administrator}
          value={template.layout}
          isEditing={isEditing}
          save={(body: Change) =>
            api.PATCH("/api/document-templates/{templateName}", { params, body })
          }
          onSaved={reload}
          onConflict={reload}
        />
      </td>
      {isEditing && (
        <td>
          <div className="actions">
            <ActionButton
              subject={template.name}
              confirm={t("Remove this template?")}
              roles={administrator}
              send={() => api.DELETE("/api/document-templates/{templateName}", { params })}
              onDone={reload}
            >
              {t("Remove")}
            </ActionButton>
          </div>
        </td>
      )}
    </tr>
  );
}

function AddTemplate({ onSaved }: { onSaved: () => Promise<void> }) {
  const { t } = useTranslation();
  const add = (form: FormValues) =>
    api.POST("/api/document-templates", {
      body: {
        name: form.text("name"),
        documentKind: form.text("documentKind") as DocumentKind,
        parts: form.lines("parts"),
        layout: form.text("layout"),
      },
    });

  return (
    <AddForm roles={administrator} title={t("Add a template")} send={add} onSaved={onSaved}>
      <TextField label={t("Name")} name="name" />
      <Select
        label={t("Kind of document")}
        name="documentKind"
        options={toOptions(documentKinds, t)}
      />
      <TextArea label={t("Parts, one per line, in the order of the document")} name="parts" />
      <TextArea label={t("Layout")} name="layout" />
    </AddForm>
  );
}
