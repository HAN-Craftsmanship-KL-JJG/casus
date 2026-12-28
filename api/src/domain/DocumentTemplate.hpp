// Pattern: Domain Model, Information Expert for the content of a document (K5).

#ifndef API_DOMAIN_DOCUMENTTEMPLATE_HPP
#define API_DOMAIN_DOCUMENTTEMPLATE_HPP

#include <memory>
#include <string>
#include <vector>

#include "DocumentKind.hpp"

namespace icde::domain {

class CourseUnit;

// The fields of a document template, see CriterionData for the
// reason of this struct.
struct DocumentTemplateData {
    std::string name;
    DocumentKind documentKind{};
    // The parts of the document, in the order of the document, such as
    // "learning outcomes".
    // DocumentTemplate.cpp has the list of all parts.
    std::vector<std::string> parts;
    // The layout, as Typst code such as `#set text(size: 11pt)`.
    std::string layout;
};

// Makes the content of a document from a course unit, without
// layout (design choice K5).
// The document template does this, because it knows which parts the document
// has (Information Expert). A course unit then needs no knowledge of
// documents (High Cohesion).
class DocumentTemplate {
public:
    // Throws when the name is empty, or when the list parts is empty or has a
    // part that does not exist.
    explicit DocumentTemplate(DocumentTemplateData data);

    // May be empty: the document then has the standard layout of Typst.
    // Nothing checks the Typst code. The documentserver runs it, apart from
    // all data (design choice A2).
    void changeLayout(const std::string& layout);

    // Both operations use all parts of the template when the list
    // parts is empty (flow 3A).
    [[nodiscard]] std::vector<std::string> findMissingData(
        const CourseUnit& courseUnit,
        const std::vector<std::string>& parts
    ) const;

    [[nodiscard]] std::string createContent(
        const CourseUnit& courseUnit,
        const std::vector<std::string>& parts
    ) const;

    [[nodiscard]] const std::string& name() const;
    [[nodiscard]] DocumentKind documentKind() const;
    [[nodiscard]] const std::vector<std::string>& parts() const;
    [[nodiscard]] const std::string& layout() const;

private:
    std::string name_;
    DocumentKind documentKind_{};
    std::vector<std::string> parts_;
    std::string layout_;

    [[nodiscard]] std::vector<std::string> choose(
        const std::vector<std::string>& parts
    ) const;
};

// A short name, so a declaration fits on one line.
using DocumentTemplatePtr = std::shared_ptr<DocumentTemplate>;

} // namespace icde::domain

#endif // API_DOMAIN_DOCUMENTTEMPLATE_HPP
