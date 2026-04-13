#include "services/FeeService.h"

#include "models/Fee.h"
#include "services/AppException.h"
#include "services/ValidationUtils.h"

FeeService::FeeService(HostelRepository &repository) : repository_(repository) {}

nlohmann::json FeeService::addFee(const nlohmann::json &payload) {
    Fee fee;
    fee.studentId = validation::requireString(payload, "student_id");
    fee.amount = validation::requireDouble(payload, "amount");
    fee.dueDate = validation::requireString(payload, "due_date");
    fee.status = payload.contains("status") && payload["status"].is_string()
                     ? validation::normalizeLower(payload["status"].get<std::string>())
                     : "pending";

    if (!repository_.getStudentById(fee.studentId).has_value()) {
        throw AppException(404, "Student not found for this fee record");
    }
    if (fee.amount <= 0) {
        throw AppException(400, "Fee amount must be greater than zero");
    }
    if (!validation::isIsoDate(fee.dueDate)) {
        throw AppException(400, "due_date must use YYYY-MM-DD format");
    }
    if (!validation::isAllowedValue(fee.status, {"pending", "paid", "overdue"})) {
        throw AppException(400, "Fee status must be pending, paid, or overdue");
    }

    fee.id = repository_.createFee(fee);
    return fee.toJson();
}

std::vector<Fee> FeeService::getFees() {
    return repository_.getFees();
}
