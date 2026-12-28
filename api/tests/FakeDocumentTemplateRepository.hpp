// Pattern: Service Stub, takes the place of a Repository.

#ifndef API_TESTS_FAKEDOCUMENTTEMPLATEREPOSITORY_HPP
#define API_TESTS_FAKEDOCUMENTTEMPLATEREPOSITORY_HPP

#include <algorithm>
#include <memory>
#include <string>
#include <vector>

#include "DocumentKind.hpp"
#include "DocumentTemplate.hpp"
#include "DocumentTemplateRepository.hpp"

namespace icde::tests {

// A DocumentTemplateRepository in memory, so a unit test needs no database.
// It starts with the template Lessons.
class FakeDocumentTemplateRepository
    : public domain::DocumentTemplateRepository {
public:
    [[nodiscard]] domain::DocumentTemplatePtr find(
        const std::string& name
    ) const override {
        const auto found =
            std::ranges::find_if(templates_, [&name](const auto& item) {
                return item->name() == name;
            });
        return found == templates_.end() ? nullptr : *found;
    }

    [[nodiscard]] std::vector<domain::DocumentTemplatePtr>
    findAll() const override {
        return templates_;
    }

    void save(const domain::DocumentTemplate& documentTemplate) override {
        templates_.push_back(
            std::make_shared<domain::DocumentTemplate>(documentTemplate)
        );
    }

    // Only compares: the handler already changed the same object.
    [[nodiscard]] bool changeLayout(
        const std::string& /*name*/,
        const std::string& oldLayout,
        const std::string& /*newLayout*/
    ) override {
        return oldLayout == storedLayout;
    }

    void remove(const domain::DocumentTemplate& documentTemplate) override {
        std::erase_if(templates_, [&documentTemplate](const auto& item) {
            return item->name() == documentTemplate.name();
        });
    }

    static constexpr const char* storedLayout = "#set text(size: 11pt)";

private:
    std::vector<domain::DocumentTemplatePtr> templates_{
        std::make_shared<domain::DocumentTemplate>(domain::DocumentTemplateData{
            .name = "Lessons",
            .documentKind = domain::DocumentKind::COURSE_UNIT_DESCRIPTION,
            .parts = {"lessons"},
            .layout = storedLayout,
        }),
    };
};

} // namespace icde::tests

#endif // API_TESTS_FAKEDOCUMENTTEMPLATEREPOSITORY_HPP
