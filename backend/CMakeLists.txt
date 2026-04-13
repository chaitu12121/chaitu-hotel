cmake_minimum_required(VERSION 3.18)
project(hostel_backend LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Drogon CONFIG REQUIRED)
find_package(mongocxx CONFIG REQUIRED)
find_package(bsoncxx CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)

if(TARGET mongo::mongocxx_shared)
    set(MONGOCXX_TARGET mongo::mongocxx_shared)
elseif(TARGET mongo::mongocxx_static)
    set(MONGOCXX_TARGET mongo::mongocxx_static)
else()
    message(FATAL_ERROR "mongocxx target not found")
endif()

if(TARGET mongo::bsoncxx_shared)
    set(BSONCXX_TARGET mongo::bsoncxx_shared)
elseif(TARGET mongo::bsoncxx_static)
    set(BSONCXX_TARGET mongo::bsoncxx_static)
else()
    message(FATAL_ERROR "bsoncxx target not found")
endif()

file(GLOB_RECURSE HOSTEL_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/config/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/controllers/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/db/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/filters/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/services/*.cpp"
)
list(REMOVE_ITEM HOSTEL_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/db/MongoConnectionTest.cpp")

add_executable(hostel_backend ${HOSTEL_SOURCES})
target_include_directories(hostel_backend PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(hostel_backend PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)

target_link_libraries(hostel_backend
    PRIVATE
        Drogon::Drogon
        ${MONGOCXX_TARGET}
        ${BSONCXX_TARGET}
        nlohmann_json::nlohmann_json
        OpenSSL::Crypto
)

add_executable(mongo_connection_test
    "${CMAKE_CURRENT_SOURCE_DIR}/db/MongoConnectionTest.cpp"
)
target_include_directories(mongo_connection_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(mongo_connection_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
target_link_libraries(mongo_connection_test
    PRIVATE
        ${MONGOCXX_TARGET}
        ${BSONCXX_TARGET}
)
