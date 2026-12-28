// Pattern: none, a React component for the layout.
// The fields of a form. `name` is the name of the field in the contract.
import { useTranslation } from "react-i18next";

interface FieldProps {
  label: string;
  name: string;
}

interface Option {
  value: string;
  text: string;
}

export function TextField({ label, name }: FieldProps) {
  return (
    <label>
      {label}
      <input name={name} required />
    </label>
  );
}

export function NumberField({ label, name }: FieldProps) {
  return (
    <label>
      {label}
      <input name={name} type="number" required />
    </label>
  );
}

export function TextArea({ label, name, required = true }: FieldProps & { required?: boolean }) {
  return (
    <label>
      {label}
      <textarea name={name} rows={2} required={required} />
    </label>
  );
}

export function Select({ label, name, options }: FieldProps & { options: Option[] }) {
  return (
    <label>
      {label}
      <select name={name}>
        {options.map(({ value, text }) => (
          <option key={value} value={value}>
            {text}
          </option>
        ))}
      </select>
    </label>
  );
}

export function CheckboxGroup({ label, name, options }: FieldProps & { options: Option[] }) {
  const { t } = useTranslation();

  return (
    <fieldset>
      <legend>{label}</legend>
      {options.length === 0 && <p>{t("There is nothing to choose from yet.")}</p>}
      {options.map(({ value, text }) => (
        <label key={value} className="checkbox">
          <input type="checkbox" name={name} value={value} />
          {text}
        </label>
      ))}
    </fieldset>
  );
}
