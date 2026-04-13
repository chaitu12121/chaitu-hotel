#pragma once

#include "db/HostelRepository.h"
#include "models/Fee.h"

#include <nlohmann/json.hpp>

#include <string>
#include <vector>

class FeeService {
  public:
    explicit FeeService(HostelRepository &repository);

    nlohmann::json addFee(const nlohmann::json &payload);
    std::vector<Fee> getFees();

  private:
    HostelRepository &repository_;
};
