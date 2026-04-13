#pragma once

#include "db/HostelRepository.h"
#include "models/DashboardMetrics.h"

class DashboardService {
  public:
    explicit DashboardService(HostelRepository &repository);

    DashboardMetrics getMetrics();

  private:
    HostelRepository &repository_;
};
