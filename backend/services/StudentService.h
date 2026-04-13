#pragma once

#include "db/HostelRepository.h"
#include "models/Student.h"

#include <nlohmann/json.hpp>

#include <string>
#include <vector>

class StudentService {
  public:
    explicit StudentService(HostelRepository &repository);

    nlohmann::json addStudent(const nlohmann::json &payload);
    std::vector<Student> getStudents();
    nlohmann::json updateStudent(const std::string &studentId, const nlohmann::json &payload);
    void deleteStudent(const std::string &studentId);

  private:
    HostelRepository &repository_;
};
