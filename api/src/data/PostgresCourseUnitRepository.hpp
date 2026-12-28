// Pattern: Repository and Data Mapper, for course units.
// Pattern: Optimistic Offline Lock in changeField (K8).

#ifndef API_DATA_POSTGRESCOURSEUNITREPOSITORY_HPP
#define API_DATA_POSTGRESCOURSEUNITREPOSITORY_HPP

#include <drogon/orm/DbClient.h>

#include <string>
#include <vector>

#include "CourseUnit.hpp"
#include "CourseUnitPart.hpp"
#include "CourseUnitRepository.hpp"
#include "OutcomeUnit.hpp"

namespace icde::data {

// The CourseUnitRepository that stores course units in PostgreSQL.
// CourseUnitLoader reads them.
// A query blocks until PostgreSQL answers (design choice A3).
class PostgresCourseUnitRepository : public domain::CourseUnitRepository {
public:
    explicit PostgresCourseUnitRepository(drogon::orm::DbClientPtr database);

    [[nodiscard]] domain::CourseUnitPtr find(
        const std::string& code
    ) const override;

    [[nodiscard]] std::vector<domain::CourseUnitPtr> findAll() const override;

    [[nodiscard]] std::vector<domain::CourseUnitPartPtr>
    findSharedParts() const override;

    [[nodiscard]] domain::CourseUnitPartPtr findSharedPart(
        const std::string& partId
    ) const override;

    [[nodiscard]] bool isReused(const std::string& partId) const override;

    void save(const domain::CourseUnit& courseUnit) override;

    [[nodiscard]] bool changeField(
        const std::string& objectId,
        const std::string& field,
        const std::string& oldValue,
        const std::string& newValue
    ) override;

    void linkCriterion(
        const domain::Lesson& lesson,
        const domain::Criterion& criterion
    ) override;
    void unlinkCriterion(
        const domain::Lesson& lesson,
        const domain::Criterion& criterion
    ) override;
    void linkCriterion(
        const domain::Assessment& assessment,
        const domain::Criterion& criterion
    ) override;
    void unlinkCriterion(
        const domain::Assessment& assessment,
        const domain::Criterion& criterion
    ) override;
    void remove(const domain::CourseUnit& courseUnit) override;

    void removePart(const domain::CourseUnitPart& part) override;

    void removeReusedPart(
        const domain::CourseUnit& courseUnit,
        const domain::CourseUnitPart& part
    ) override;
    void removeCriterion(const domain::Criterion& criterion) override;
    void removeOutcomeUnit(const domain::OutcomeUnit& outcomeUnit) override;

private:
    drogon::orm::DbClientPtr database_;
};

} // namespace icde::data

#endif // API_DATA_POSTGRESCOURSEUNITREPOSITORY_HPP
