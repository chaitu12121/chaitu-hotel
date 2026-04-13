#include "controllers/StudentController.h"

#include "controllers/ResponseUtils.h"
#include "services/AppServices.h"

void StudentController::addStudent(const drogon::HttpRequestPtr &request,
                                   std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
    try {
        const auto payload = response::requireJsonBody(request);
        const auto student = AppServices::instance().studentService().addStudent(payload);
        response::sendJson(std::move(callback), 201, true, "Student added successfully", student);
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}

void StudentController::getStudents(const drogon::HttpRequestPtr &,
                                    std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
    try {
        const auto students = AppServices::instance().studentService().getStudents();
        nlohmann::json payload = nlohmann::json::array();
        for (const auto &student : students) {
            payload.push_back(student.toJson());
        }
        response::sendJson(std::move(callback), 200, true, "Students fetched successfully", payload);
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}

void StudentController::updateStudent(const drogon::HttpRequestPtr &request,
                                      std::function<void(const drogon::HttpResponsePtr &)> &&callback,
                                      const std::string &studentId) {
    try {
        const auto payload = response::requireJsonBody(request);
        const auto student = AppServices::instance().studentService().updateStudent(studentId, payload);
        response::sendJson(std::move(callback), 200, true, "Student updated successfully", student);
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}

void StudentController::deleteStudent(const drogon::HttpRequestPtr &,
                                      std::function<void(const drogon::HttpResponsePtr &)> &&callback,
                                      const std::string &studentId) {
    try {
        AppServices::instance().studentService().deleteStudent(studentId);
        response::sendJson(std::move(callback), 200, true, "Student deleted successfully");
    } catch (const std::exception &exception) {
        response::handleException(std::move(callback), exception);
    }
}
