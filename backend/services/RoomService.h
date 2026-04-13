#pragma once

#include "db/HostelRepository.h"
#include "models/Room.h"

#include <nlohmann/json.hpp>

#include <string>
#include <vector>

class RoomService {
  public:
    explicit RoomService(HostelRepository &repository);

    nlohmann::json addRoom(const nlohmann::json &payload);
    std::vector<Room> getRooms();

  private:
    HostelRepository &repository_;
};
