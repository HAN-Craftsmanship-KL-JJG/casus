// Pattern: uses Gateway.
// UC06: a PDF or Word document of a course unit.
import { type SubmitEvent, useState } from "react";
import { useTranslation } from "react-i18next";

import { call } from "../api/call";
import { api } from "../api/client";
import type { DocumentTemplate } from "../api/types";
import { useApi } from "../api/useApi";
import { CheckboxGroup, Select } from "../components/fields";
import { FormValues } from "../components/FormValues";
import { Loaded } from "../components/Loaded";
import { Message } from "../components/Message";
import { Section } from "../components/Section";
import type { TabProps } from "./tab";

// The Accept header for each file extension.
const mediaTypes: Record<string, string> = {
  pdf: "application/pdf",
  docx: "application/vnd.openxmlformats-officedocument.wordprocessingml.document",
};

const fileTypes = [
  { value: "pdf", text: "PDF" },
  { value: "docx", text: "Word" },
];

const loadTemplates = () => api.GET("/api/document-templates");

export function GenerateDocumentTab({ courseUnit }: TabProps) {
  const { t } = useTranslation();
  const { state } = useApi(loadTemplates);

  return (
    <Section title={t("Generate a document")}>
      <Loaded state={state}>
        {(templates) =>
          templates.length === 0 ? (
            <p>{t("There are no templates yet.")}</p>
          ) : (
            <DocumentForm code={courseUnit.code} templates={templates} />
          )
        }
      </Loaded>
    </Section>
  );
}

interface DocumentFormProps {
  code: string;
  templates: DocumentTemplate[];
}

function DocumentForm({ code, templates }: DocumentFormProps) {
  const { t } = useTranslation();
  const [template, setTemplate] = useState(templates[0]);
  const [message, setMessage] = useState<string | null>(null);

  async function submit(event: SubmitEvent<HTMLFormElement>) {
    event.preventDefault();
    const form = new FormValues(event.currentTarget);
    const extension = form.text("fileType");

    const result = await call(
      api.POST("/api/course-units/{code}/documents", {
        params: { path: { code } },
        body: { templateName: template.name, parts: form.list("parts") },
        headers: { Accept: mediaTypes[extension] },
        parseAs: "blob",
      }),
    );
    if (!result.ok) {
      setMessage(result.message);
      return;
    }
    setMessage(null);
    download(result.data, `${code} ${template.name}.${extension}`);
  }

  return (
    <form onSubmit={(event) => void submit(event)}>
      <label>
        {t("Template")}
        <select
          value={template.name}
          onChange={(event) => {
            setTemplate(templates[event.target.selectedIndex]);
          }}
        >
          {templates.map(({ name }) => (
            <option key={name}>{name}</option>
          ))}
        </select>
      </label>
      {/* The key clears the checked boxes when the template changes. */}
      <CheckboxGroup
        key={template.name}
        label={t("Parts (no choice means all)")}
        name="parts"
        options={template.parts.map((part) => ({ value: part, text: part }))}
      />
      <Select label={t("File type")} name="fileType" options={fileTypes} />
      {message !== null && <Message>{message}</Message>}
      <button type="submit" className="primary">
        {t("Generate document")}
      </button>
    </form>
  );
}

// A script can only save a file by clicking a link to it.
function download(file: Blob, name: string) {
  const link = document.createElement("a");
  link.href = URL.createObjectURL(file);
  link.download = name;
  link.click();
  URL.revokeObjectURL(link.href);
}
