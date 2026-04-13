#include "db/HostelRepository.h"

#include <bsoncxx/builder/basic/array.hpp>
#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>
#include <bsoncxx/oid.hpp>
#include <bsoncxx/types.hpp>
#include <mongocxx/exception/exception.hpp>
#include <mongocxx/options/find.hpp>
#include <mongocxx/options/index.hpp>

#include <map>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_array;
using bsoncxx::builder::basic::make_document;

namespace {

std::optional<bsoncxx::oid> tryMakeOid(const std::string &value) {
    try {
        return bsoncxx::oid{value};
    } catch (const std::exception &) {
        return std::nullopt;
    }
}

std::string readString(const bsoncxx::document::view &document, const std::string &key, const std::string &fallback = "") {
    const auto element = document[key];
    if (!element) {
        return fallback;
    }

    if (element.type() == bsoncxx::type::k_string) {
        return std::string(element.get_string().value);
    }
    if (element.type() == bsoncxx::type::k_oid) {
        return element.get_oid().value.to_string();
    }
    return fallback;
}

int readInt(const bsoncxx::document::view &document, const std::string &key, int fallback = 0) {
    const auto element = document[key];
    if (!element) {
        return fallback;
    }

    if (element.type() == bsoncxx::type::k_int32) {
        return element.get_int32().value;
    }
    if (element.type() == bsoncxx::type::k_int64) {
        return static_cast<int>(element.get_int64().value);
    }
    if (element.type() == bsoncxx::type::k_double) {
        return static_cast<int>(element.get_double().value);
    }
    return fallback;
}

double readDouble(const bsoncxx::document::view &document, const std::string &key, double fallback = 0.0) {
    const auto element = document[key];
    if (!element) {
        return fallback;
    }

    if (element.type() == bsoncxx::type::k_double) {
        return element.get_double().value;
    }
    if (element.type() == bsoncxx::type::k_int32) {
        return element.get_int32().value;
    }
    if (element.type() == bsoncxx::type::k_int64) {
        return static_cast<double>(element.get_int64().value);
    }
    return fallback;
}

AdminUser mapAdmin(const bsoncxx::document::view &document) {
    return {
        readString(document, "_id"),
        readString(document, "name"),
        readString(document, "email"),
        readString(document, "password_hash"),
        readString(document, "password_salt"),
    };
}

Student mapStudent(const bsoncxx::document::view &document) {
    Student student{
        readString(document, "_id"),
        readString(document, "name"),
        readString(document, "email"),
        readString(document, "phone"),
        readString(document, "course"),
        readInt(document, "year", 1),
        std::nullopt,
    };

    const auto roomElement = document["room_id"];
    if (roomElement && roomElement.type() == bsoncxx::type::k_string) {
        student.roomId = std::string(roomElement.get_string().value);
    }
    return student;
}

Room mapRoom(const bsoncxx::document::view &document) {
    return {
        readString(document, "_id"),
        readString(document, "room_number"),
        readInt(document, "capacity", 0),
        readInt(document, "occupied", 0),
        readString(document, "type"),
    };
}

Fee mapFee(const bsoncxx::document::view &document) {
    return {
        readString(document, "_id"),
        readString(document, "student_id"),
        readDouble(document, "amount", 0.0),
        readString(document, "due_date"),
        readString(document, "status"),
    };
}

}  // namespace

HostelRepository::HostelRepository(mongocxx::database &database) : database_(database) {}

void HostelRepository::ensureIndexes() {
    mongocxx::options::index uniqueIndex;
    uniqueIndex.unique(true);

    database_["admins"].create_index(make_document(kvp("email", 1)), uniqueIndex);
    database_["students"].create_index(make_document(kvp("email", 1)), uniqueIndex);
    database_["rooms"].create_index(make_document(kvp("room_number", 1)), uniqueIndex);
    database_["fees"].create_index(make_document(kvp("student_id", 1)));
}

std::optional<AdminUser> HostelRepository::findAdminByEmail(const std::string &email) {
    const auto result = database_["admins"].find_one(make_document(kvp("email", email)));
    if (!result.has_value()) {
        return std::nullopt;
    }
    return mapAdmin(result->view());
}

AdminUser HostelRepository::createAdmin(const AdminUser &admin) {
    const auto result = database_["admins"].insert_one(make_document(
        kvp("name", admin.name),
        kvp("email", admin.email),
        kvp("password_hash", admin.passwordHash),
        kvp("password_salt", admin.passwordSalt)));

    AdminUser created = admin;
    created.id = result->inserted_id().get_oid().value.to_string();
    return created;
}

std::string HostelRepository::createStudent(const Student &student) {
    const auto result = database_["students"].insert_one(make_document(
        kvp("name", student.name),
        kvp("email", student.email),
        kvp("phone", student.phone),
        kvp("course", student.course),
        kvp("year", student.year)));
    return result->inserted_id().get_oid().value.to_string();
}

std::vector<Student> HostelRepository::getStudents() {
    mongocxx::options::find options;
    options.sort(make_document(kvp("name", 1)));

    std::vector<Student> students;
    auto cursor = database_["students"].find(make_document(), options);
    for (const auto &item : cursor) {
        students.push_back(mapStudent(item));
    }
    return students;
}

std::optional<Student> HostelRepository::getStudentById(const std::string &studentId) {
    const auto oid = tryMakeOid(studentId);
    if (!oid.has_value()) {
        return std::nullopt;
    }

    const auto result = database_["students"].find_one(make_document(kvp("_id", *oid)));
    if (!result.has_value()) {
        return std::nullopt;
    }
    return mapStudent(result->view());
}

bool HostelRepository::updateStudent(const std::string &studentId, const Student &student) {
    const auto oid = tryMakeOid(studentId);
    if (!oid.has_value()) {
        return false;
    }

    const auto result = database_["students"].update_one(
        make_document(kvp("_id", *oid)),
        make_document(kvp("$set",
                          make_document(kvp("name", student.name),
                                        kvp("email", student.email),
                                        kvp("phone", student.phone),
                                        kvp("course", student.course),
                                        kvp("year", student.year)))));
    return result && result->matched_count() > 0;
}

bool HostelRepository::deleteStudent(const std::string &studentId) {
    const auto oid = tryMakeOid(studentId);
    if (!oid.has_value()) {
        return false;
    }

    const auto result = database_["students"].delete_one(make_document(kvp("_id", *oid)));
    return result && result->deleted_count() > 0;
}

bool HostelRepository::assignRoomToStudent(const std::string &studentId, const std::string &roomId) {
    const auto oid = tryMakeOid(studentId);
    if (!oid.has_value()) {
        return false;
    }

    const auto result = database_["students"].update_one(
        make_document(kvp("_id", *oid)),
        make_document(kvp("$set", make_document(kvp("room_id", roomId)))));
    return result && result->matched_count() > 0;
}

bool HostelRepository::clearStudentRoom(const std::string &studentId) {
    const auto oid = tryMakeOid(studentId);
    if (!oid.has_value()) {
        return false;
    }

    const auto result = database_["students"].update_one(
        make_document(kvp("_id", *oid)),
        make_document(kvp("$unset", make_document(kvp("room_id", "")))));
    return result && result->matched_count() > 0;
}

std::string HostelRepository::createRoom(const Room &room) {
    const auto result = database_["rooms"].insert_one(make_document(
        kvp("room_number", room.roomNumber),
        kvp("capacity", room.capacity),
        kvp("occupied", room.occupied),
        kvp("type", room.type)));
    return result->inserted_id().get_oid().value.to_string();
}

std::vector<Room> HostelRepository::getRooms() {
    mongocxx::options::find options;
    options.sort(make_document(kvp("room_number", 1)));

    std::vector<Room> rooms;
    auto cursor = database_["rooms"].find(make_document(), options);
    for (const auto &item : cursor) {
        rooms.push_back(mapRoom(item));
    }
    return rooms;
}

std::optional<Room> HostelRepository::getRoomById(const std::string &roomId) {
    const auto oid = tryMakeOid(roomId);
    if (!oid.has_value()) {
        return std::nullopt;
    }

    const auto result = database_["rooms"].find_one(make_document(kvp("_id", *oid)));
    if (!result.has_value()) {
        return std::nullopt;
    }
    return mapRoom(result->view());
}

bool HostelRepository::tryOccupyRoom(const std::string &roomId) {
    const auto oid = tryMakeOid(roomId);
    if (!oid.has_value()) {
        return false;
    }

    const auto result = database_["rooms"].find_one_and_update(
        make_document(
            kvp("_id", *oid),
            kvp("$expr", make_document(kvp("$lt", make_array("$occupied", "$capacity"))))),
        make_document(kvp("$inc", make_document(kvp("occupied", 1)))));
    return result.has_value();
}

bool HostelRepository::releaseRoomOccupancy(const std::string &roomId) {
    const auto oid = tryMakeOid(roomId);
    if (!oid.has_value()) {
        return false;
    }

    const auto result = database_["rooms"].find_one_and_update(
        make_document(
            kvp("_id", *oid),
            kvp("occupied", make_document(kvp("$gt", 0)))),
        make_document(kvp("$inc", make_document(kvp("occupied", -1)))));
    return result.has_value();
}

std::string HostelRepository::createFee(const Fee &fee) {
    const auto result = database_["fees"].insert_one(make_document(
        kvp("student_id", fee.studentId),
        kvp("amount", fee.amount),
        kvp("due_date", fee.dueDate),
        kvp("status", fee.status)));
    return result->inserted_id().get_oid().value.to_string();
}

std::vector<Fee> HostelRepository::getFees() {
    mongocxx::options::find options;
    options.sort(make_document(kvp("due_date", -1)));

    std::vector<Fee> fees;
    auto cursor = database_["fees"].find(make_document(), options);
    for (const auto &item : cursor) {
        fees.push_back(mapFee(item));
    }
    return fees;
}

DashboardMetrics HostelRepository::getDashboardMetrics() {
    DashboardMetrics metrics;
    metrics.totalStudents = static_cast<long long>(database_["students"].count_documents(make_document()));
    metrics.totalRooms = static_cast<long long>(database_["rooms"].count_documents(make_document()));

    std::map<std::string, double> revenueByMonth;
    std::map<std::string, double> occupancyByType;
    std::map<std::string, double> feesByStatus;

    const auto rooms = getRooms();
    for (const auto &room : rooms) {
        if (room.occupied < room.capacity) {
            metrics.availableRooms += 1;
        }
        metrics.availableBeds += room.capacity - room.occupied;
        occupancyByType[room.type] += room.occupied;
    }

    const auto fees = getFees();
    for (const auto &fee : fees) {
        feesByStatus[fee.status] += 1.0;
        if (fee.status == "paid") {
            metrics.revenueCollected += fee.amount;
            const auto monthLabel = fee.dueDate.size() >= 7 ? fee.dueDate.substr(0, 7) : "Unknown";
            revenueByMonth[monthLabel] += fee.amount;
        }
    }

    for (const auto &[label, value] : revenueByMonth) {
        metrics.revenueByMonth.push_back({label, value});
    }
    for (const auto &[label, value] : occupancyByType) {
        metrics.occupancyByType.push_back({label, value});
    }
    for (const auto &[label, value] : feesByStatus) {
        metrics.feesByStatus.push_back({label, value});
    }

    return metrics;
}
