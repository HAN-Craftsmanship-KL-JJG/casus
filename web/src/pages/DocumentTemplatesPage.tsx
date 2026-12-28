// Pattern: uses Gateway, and Optimistic Offline Lock through EditableField.
// UC10: the templates for documents, with the parts to show and the layout.
import { api } from "../api/client";
import type { Change, DocumentTemplate } from "../api/types";
import { useApi } from "../api/useApi";
import { AddForm } from "../components/AddForm";
import { EditableField } from "../components/EditableField";
import { Select, TextArea, TextField } from "../components/fields";
import type { FormValues } from "../components/FormValues";
import { type DocumentKind, documentKinds, toOptions } from "../components/kinds";
import { Loaded } from "../components/Loaded";
import { Table } from "../components/Table";

const loadTemplates = () => api.GET("/api/document-templates");

export function DocumentTemplatesPage() {
  const { state, reload } = useApi(loadTemplates);

  return (
    <>
      <h1>Document templates</h1>
      <Loaded state={state}>
        {(templates) => (
          <Table
            columns={["Name", "Kind of document", "Parts", "Layout"]}
            empty="There are no templates yet."
            rows={templates.map((template) => (
              <TemplateRow key={template.name} template={template} reload={reload} />
            ))}
          />
        )}
      </Loaded>
      <AddTemplate onSaved={reload} />
    </>
  );
}

interface TemplateRowProps {
  template: DocumentTemplate;
  reload: () => Promise<void>;
}

function TemplateRow({ template, reload }: TemplateRowProps) {
  const params = { path: { templateName: template.name } };

  return (
    <tr>
      <td>{template.name}</td>
      <td>{documentKinds[template.documentKind]}</td>
      <td>{template.parts.join(", ")}</td>
      <td>
        <EditableField
          label="Layout"
          field="layout"
          value={template.layout}
          save={(body: Change) =>
            api.PATCH("/api/document-templates/{templateName}", { params, body })
          }
          onSaved={reload}
          onConflict={reload}
        />
      </td>
    </tr>
  );
}

function AddTemplate({ onSaved }: { onSaved: () => Promise<void> }) {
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
    <AddForm title="Add a template" send={add} onSaved={onSaved}>
      <TextField label="Name" name="name" />
      <Select label="Kind of document" name="documentKind" options={toOptions(documentKinds)} />
      <TextArea label="Parts, one per line, in the order of the document" name="parts" />
      <TextArea label="Layout" name="layout" />
    </AddForm>
  );
}
