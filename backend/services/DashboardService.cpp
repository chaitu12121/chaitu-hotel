#include "services/DashboardService.h"

DashboardService::DashboardService(HostelRepository &repository) : repository_(repository) {}

DashboardMetrics DashboardService::getMetrics() {
    return repository_.getDashboardMetrics();
}
