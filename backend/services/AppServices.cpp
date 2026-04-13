#include "services/AppServices.h"

AppServices &AppServices::instance() {
    static AppServices services;
    return services;
}

void AppServices::init(const AppConfig &config) {
    config_ = config;
    mongoDbClient_ = std::make_unique<MongoDbClient>(config.mongo.uri, config.mongo.databaseName);
    repository_ = std::make_unique<HostelRepository>(mongoDbClient_->database());
    repository_->ensureIndexes();

    passwordService_ = std::make_unique<PasswordService>();
    jwtService_ = std::make_unique<JwtService>(config.jwt);
    authService_ = std::make_unique<AuthService>(config.adminSeed, *repository_, *passwordService_, *jwtService_);
    authService_->seedAdmin();

    studentService_ = std::make_unique<StudentService>(*repository_);
    roomService_ = std::make_unique<RoomService>(*repository_);
    allocationService_ = std::make_unique<AllocationService>(*repository_);
    feeService_ = std::make_unique<FeeService>(*repository_);
    dashboardService_ = std::make_unique<DashboardService>(*repository_);
}

const AppConfig &AppServices::config() const {
    return config_;
}

AuthService &AppServices::authService() const {
    return *authService_;
}

StudentService &AppServices::studentService() const {
    return *studentService_;
}

RoomService &AppServices::roomService() const {
    return *roomService_;
}

AllocationService &AppServices::allocationService() const {
    return *allocationService_;
}

FeeService &AppServices::feeService() const {
    return *feeService_;
}

DashboardService &AppServices::dashboardService() const {
    return *dashboardService_;
}
