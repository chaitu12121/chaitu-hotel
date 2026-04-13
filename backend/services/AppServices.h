#pragma once

#include "config/AppConfig.h"
#include "db/HostelRepository.h"
#include "db/MongoDbClient.h"
#include "services/AllocationService.h"
#include "services/AuthService.h"
#include "services/DashboardService.h"
#include "services/FeeService.h"
#include "services/JwtService.h"
#include "services/PasswordService.h"
#include "services/RoomService.h"
#include "services/StudentService.h"

#include <memory>

class AppServices {
  public:
    static AppServices &instance();

    void init(const AppConfig &config);

    const AppConfig &config() const;
    AuthService &authService() const;
    StudentService &studentService() const;
    RoomService &roomService() const;
    AllocationService &allocationService() const;
    FeeService &feeService() const;
    DashboardService &dashboardService() const;

  private:
    AppServices() = default;

    AppConfig config_;
    std::unique_ptr<MongoDbClient> mongoDbClient_;
    std::unique_ptr<HostelRepository> repository_;
    std::unique_ptr<PasswordService> passwordService_;
    std::unique_ptr<JwtService> jwtService_;
    std::unique_ptr<AuthService> authService_;
    std::unique_ptr<StudentService> studentService_;
    std::unique_ptr<RoomService> roomService_;
    std::unique_ptr<AllocationService> allocationService_;
    std::unique_ptr<FeeService> feeService_;
    std::unique_ptr<DashboardService> dashboardService_;
};
