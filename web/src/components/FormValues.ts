// Pattern: none, a helper class for forms.
// Reads the fields of a form by name, as the types in the contract.
// FormData itself gives only text.
export class FormValues {
  private readonly data: FormData;

  constructor(form: HTMLFormElement) {
    this.data = new FormData(form);
  }

  text(name: string): string {
    const value = this.data.get(name);
    return typeof value === "string" ? value.trim() : "";
  }

  number(name: string): number {
    return Number(this.text(name));
  }

  // The checked boxes with this name.
  list(name: string): string[] {
    return this.data.getAll(name).filter((value) => typeof value === "string");
  }

  // The lines of a text area, without the empty ones.
  lines(name: string): string[] {
    return this.text(name)
      .split("\n")
      .map((line) => line.trim())
      .filter((line) => line !== "");
  }
}
