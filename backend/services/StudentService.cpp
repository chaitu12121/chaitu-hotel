#include "services/StudentService.h"

#include "models/Student.h"
#include "services/AppException.h"
#include "services/ValidationUtils.h"

#include <exception>
#include <mongocxx/exception/exception.hpp>

#include <string>

namespace {
bool isDuplicateKeyError(const std::exception &exception) {
    return std::string(exception.what()).find("E11000") != std::string::npos;
}
}

StudentService::StudentService(HostelRepository &repository) : repository_(repository) {}

nlohmann::json StudentService::addStudent(const nlohmann::json &payload) {
    Student student;
    student.name = validation::requireString(payload, "name");
    student.email = validation::requireString(payload, "email");
    student.phone = validation::requireString(payload, "phone");
    student.course = validation::requireString(payload, "course");
    student.year = validation::requireInt(payload, "year");

    if (!validation::isValidEmail(student.email)) {
        throw AppException(400, "Student email is invalid");
    }
    if (student.year < 1 || student.year > 8) {
        throw AppException(400, "Year must be between 1 and 8");
    }

    try {
        student.id = repository_.createStudent(student);
    } catch (const std::exception &exception) {
        if (isDuplicateKeyError(exception)) {
            throw AppException(409, "A student with this email already exists");
        }
        throw;
    }
    return student.toJson();
}

std::vector<Student> StudentService::getStudents() {
    return repository_.getStudents();
}

nlohmann::json StudentService::updateStudent(const std::string &studentId, const nlohmann::json &payload) {
    Student student;
    student.name = validation::requireString(payload, "name");
    student.email = validation::requireString(payload, "email");
    student.phone = validation::requireString(payload, "phone");
    student.course = validation::requireString(payload, "course");
    student.year = validation::requireInt(payload, "year");

    if (!validation::isValidEmail(student.email)) {
        throw AppException(400, "Student email is invalid");
    }
    if (student.year < 1 || student.year > 8) {
        throw AppException(400, "Year must be between 1 and 8");
    }

    try {
        if (!repository_.updateStudent(studentId, student)) {
            throw AppException(404, "Student not found");
        }
    } catch (const std::exception &exception) {
        if (isDuplicateKeyError(exception)) {
            throw AppException(409, "A student with this email already exists");
        }
        throw;
    }

    student.id = studentId;
    const auto existing = repository_.getStudentById(studentId);
    if (existing.has_value()) {
        student.roomId = existing->roomId;
    }
    return student.toJson();
}

void StudentService::deleteStudent(const std::string &studentId) {
    const auto existingStudent = repository_.getStudentById(studentId);
    if (!existingStudent.has_value()) {
        throw AppException(404, "Student not found");
    }

    if (!repository_.deleteStudent(studentId)) {
        throw AppException(500, "Unable to delete student");
    }

    if (existingStudent->roomId.has_value()) {
        repository_.releaseRoomOccupancy(*existingStudent->roomId);
    }
}
