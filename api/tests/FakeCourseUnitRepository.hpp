// Pattern: Service Stub, takes the place of a Repository.

#ifndef API_TESTS_FAKECOURSEUNITREPOSITORY_HPP
#define API_TESTS_FAKECOURSEUNITREPOSITORY_HPP

#include <algorithm>
#include <iterator>
#include <string>
#include <utility>
#include <vector>

#include "Assessment.hpp"
#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"
#include "Criterion.hpp"
#include "Lesson.hpp"
#include "OutcomeUnit.hpp"

namespace icde::tests {

// A CourseUnitRepository in memory, so a unit test needs no database.
// It records the calls that change something, so a test can check them.
class FakeCourseUnitRepository : public domain::CourseUnitRepository {
public:
    explicit FakeCourseUnitRepository(
        std::vector<domain::CourseUnitPtr> courseUnits
    )
        : courseUnits_(std::move(courseUnits)) {}

    [[nodiscard]] domain::CourseUnitPtr find(
        const std::string& code
    ) const override {
        const auto found =
            std::ranges::find_if(courseUnits_, [&code](const auto& courseUnit) {
                return courseUnit->code() == code;
            });
        return found == courseUnits_.end() ? nullptr : *found;
    }

    [[nodiscard]] std::vector<domain::CourseUnitPtr> findAll() const override {
        return courseUnits_;
    }

    [[nodiscard]] std::vector<domain::CourseUnitPartPtr>
    findSharedParts() const override {
        std::vector<domain::CourseUnitPartPtr> shared;
        for (const auto& courseUnit : courseUnits_) {
            std::ranges::copy_if(
                courseUnit->listOwnParts(),
                std::back_inserter(shared),
                [](const auto& part) { return part->isShared(); }
            );
        }
        return shared;
    }

    [[nodiscard]] domain::CourseUnitPartPtr findSharedPart(
        const std::string& partId
    ) const override {
        for (const auto& part : findSharedParts()) {
            if (part->id() == partId) {
                return part;
            }
        }
        return nullptr;
    }

    [[nodiscard]] bool isReused(const std::string& partId) const override {
        return std::ranges::any_of(
            courseUnits_,
            [&partId](const auto& courseUnit) {
                return std::ranges::any_of(
                    courseUnit->listReusedParts(),
                    [&partId](const auto& item) { return item->id() == partId; }
                );
            }
        );
    }

    void save(const domain::CourseUnit& courseUnit) override {
        stored_.push_back(courseUnit.code());
    }

    [[nodiscard]] bool changeField(
        const std::string& objectId,
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    ) override {
        changes_.push_back(
            objectId + " " + field + " " + oldValue + " " + newValue
        );
        return changeFieldWorks_;
    }

    void linkCriterion(
        const domain::Lesson& lesson,
        const domain::Criterion& criterion
    ) override {
        changes_.push_back(lesson.id() + " link " + criterion.id());
    }

    void unlinkCriterion(
        const domain::Lesson& lesson,
        const domain::Criterion& criterion
    ) override {
        changes_.push_back(lesson.id() + " unlink " + criterion.id());
    }

    void linkCriterion(
        const domain::Assessment& assessment,
        const domain::Criterion& criterion
    ) override {
        changes_.push_back(assessment.id() + " link " + criterion.id());
    }

    void unlinkCriterion(
        const domain::Assessment& assessment,
        const domain::Criterion& criterion
    ) override {
        changes_.push_back(assessment.id() + " unlink " + criterion.id());
    }

    void remove(const domain::CourseUnit& courseUnit) override {
        deleted_.push_back(courseUnit.code());
    }

    void removePart(const domain::CourseUnitPart& part) override {
        deleted_.push_back(part.id());
    }

    void removeReusedPart(
        const domain::CourseUnit& courseUnit,
        const domain::CourseUnitPart& part
    ) override {
        deleted_.push_back(courseUnit.code() + " reuses " + part.id());
    }

    void removeCriterion(const domain::Criterion& criterion) override {
        deleted_.push_back(criterion.code());
    }

    void removeOutcomeUnit(const domain::OutcomeUnit& outcomeUnit) override {
        deleted_.push_back(outcomeUnit.name());
    }

    // Plays another user who changes each field first (K8).
    void makeChangeFieldFail() {
        changeFieldWorks_ = false;
    }

    [[nodiscard]] const std::vector<std::string>& stored() const {
        return stored_;
    }
    [[nodiscard]] const std::vector<std::string>& changes() const {
        return changes_;
    }
    [[nodiscard]] const std::vector<std::string>& deleted() const {
        return deleted_;
    }

private:
    bool changeFieldWorks_{true};
    std::vector<std::string> stored_;
    std::vector<std::string> changes_;
    std::vector<std::string> deleted_;
    std::vector<domain::CourseUnitPtr> courseUnits_;
};

} // namespace icde::tests

#endif // API_TESTS_FAKECOURSEUNITREPOSITORY_HPP
