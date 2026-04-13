#include "services/AllocationService.h"

#include "models/Room.h"
#include "models/Student.h"
#include "services/AppException.h"
#include "services/ValidationUtils.h"

#include <optional>
#include <string>

AllocationService::AllocationService(HostelRepository &repository) : repository_(repository) {}

nlohmann::json AllocationService::allocateRoom(const nlohmann::json &payload) {
    const auto studentId = validation::requireString(payload, "student_id");
    const auto roomId = validation::requireString(payload, "room_id");

    const std::optional<Student> studentRecord = repository_.getStudentById(studentId);
    if (!studentRecord.has_value()) {
        throw AppException(404, "Student not found");
    }
    const Student &student = *studentRecord;
    if (student.roomId.has_value()) {
        throw AppException(409, "Student is already assigned to a room");
    }

    const std::optional<Room> roomRecord = repository_.getRoomById(roomId);
    if (!roomRecord.has_value()) {
        throw AppException(404, "Room not found");
    }
    const Room &room = *roomRecord;

    if (!repository_.tryOccupyRoom(roomId)) {
        throw AppException(409, "Room is fully occupied");
    }

    if (!repository_.assignRoomToStudent(studentId, roomId)) {
        repository_.releaseRoomOccupancy(roomId);
        throw AppException(500, "Unable to assign the room");
    }

    const std::optional<Student> updatedStudent = repository_.getStudentById(studentId);
    const std::optional<Room> updatedRoom = repository_.getRoomById(roomId);
    return {
        {"student", updatedStudent.has_value() ? updatedStudent->toJson() : student.toJson()},
        {"room", updatedRoom.has_value() ? updatedRoom->toJson() : room.toJson()},
    };
}
