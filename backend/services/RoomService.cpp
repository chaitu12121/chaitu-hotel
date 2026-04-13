#include "services/RoomService.h"

#include "models/Room.h"
#include "services/AppException.h"
#include "services/ValidationUtils.h"

#include <exception>
#include <string>

namespace {
bool isDuplicateKeyError(const std::exception &exception) {
    return std::string(exception.what()).find("E11000") != std::string::npos;
}
}

RoomService::RoomService(HostelRepository &repository) : repository_(repository) {}

nlohmann::json RoomService::addRoom(const nlohmann::json &payload) {
    Room room;
    room.roomNumber = validation::requireString(payload, "room_number");
    room.capacity = validation::requireInt(payload, "capacity");
    room.type = validation::requireString(payload, "type");
    room.occupied = payload.contains("occupied") && payload["occupied"].is_number_integer()
                        ? payload["occupied"].get<int>()
                        : 0;

    if (room.capacity <= 0) {
        throw AppException(400, "Room capacity must be greater than zero");
    }
    if (room.occupied < 0 || room.occupied > room.capacity) {
        throw AppException(400, "Occupied count must be between 0 and capacity");
    }
    if (!validation::isAllowedValue(room.type, {"AC", "Non-AC"})) {
        throw AppException(400, "Room type must be AC or Non-AC");
    }

    try {
        room.id = repository_.createRoom(room);
    } catch (const std::exception &exception) {
        if (isDuplicateKeyError(exception)) {
            throw AppException(409, "A room with this number already exists");
        }
        throw;
    }

    return room.toJson();
}

std::vector<Room> RoomService::getRooms() {
    return repository_.getRooms();
}
