#pragma once

#include "models/AdminUser.h"
#include "models/DashboardMetrics.h"
#include "models/Fee.h"
#include "models/Room.h"
#include "models/Student.h"

#include <mongocxx/database.hpp>

#include <optional>
#include <string>
#include <vector>

class HostelRepository {
  public:
    explicit HostelRepository(mongocxx::database &database);

    void ensureIndexes();

    std::optional<AdminUser> findAdminByEmail(const std::string &email);
    AdminUser createAdmin(const AdminUser &admin);

    std::string createStudent(const Student &student);
    std::vector<Student> getStudents();
    std::optional<Student> getStudentById(const std::string &studentId);
    bool updateStudent(const std::string &studentId, const Student &student);
    bool deleteStudent(const std::string &studentId);
    bool assignRoomToStudent(const std::string &studentId, const std::string &roomId);
    bool clearStudentRoom(const std::string &studentId);

    std::string createRoom(const Room &room);
    std::vector<Room> getRooms();
    std::optional<Room> getRoomById(const std::string &roomId);
    bool tryOccupyRoom(const std::string &roomId);
    bool releaseRoomOccupancy(const std::string &roomId);

    std::string createFee(const Fee &fee);
    std::vector<Fee> getFees();

    DashboardMetrics getDashboardMetrics();

  private:
    mongocxx::database &database_;
};
