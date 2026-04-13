#pragma once

#include "db/HostelRepository.h"
#include "models/Room.h"
#include "models/Student.h"

#include <nlohmann/json.hpp>

class AllocationService {
  public:
    explicit AllocationService(HostelRepository &repository);

    nlohmann::json allocateRoom(const nlohmann::json &payload);

  private:
    HostelRepository &repository_;
};
