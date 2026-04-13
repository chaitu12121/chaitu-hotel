#pragma once

#include <drogon/HttpController.h>

class StudentController : public drogon::HttpController<StudentController> {
  public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(StudentController::addStudent, "/addStudent", drogon::Post, "JwtFilter");
    ADD_METHOD_TO(StudentController::getStudents, "/students", drogon::Get, "JwtFilter");
    ADD_METHOD_TO(StudentController::updateStudent, "/updateStudent/{1}", drogon::Put, "JwtFilter");
    ADD_METHOD_TO(StudentController::deleteStudent, "/deleteStudent/{1}", drogon::Delete, "JwtFilter");
    METHOD_LIST_END

    void addStudent(const drogon::HttpRequestPtr &request,
                    std::function<void(const drogon::HttpResponsePtr &)> &&callback);
    void getStudents(const drogon::HttpRequestPtr &request,
                     std::function<void(const drogon::HttpResponsePtr &)> &&callback);
    void updateStudent(const drogon::HttpRequestPtr &request,
                       std::function<void(const drogon::HttpResponsePtr &)> &&callback,
                       const std::string &studentId);
    void deleteStudent(const drogon::HttpRequestPtr &request,
                       std::function<void(const drogon::HttpResponsePtr &)> &&callback,
                       const std::string &studentId);
};
