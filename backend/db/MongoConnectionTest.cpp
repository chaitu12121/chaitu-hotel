#include <bsoncxx/builder/basic/document.hpp>
#include <bsoncxx/builder/basic/kvp.hpp>
#include <bsoncxx/json.hpp>
#include <mongocxx/client.hpp>
#include <mongocxx/exception/exception.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>

#include <cstdlib>
#include <iostream>
#include <string>

using bsoncxx::builder::basic::kvp;
using bsoncxx::builder::basic::make_document;

int main(int argc, char *argv[]) {
    const char *envUri = std::getenv("MONGODB_URI");
    const std::string uri = argc > 1 ? argv[1] : (envUri != nullptr ? envUri : "");
    const std::string databaseName = argc > 2 ? argv[2] : "smart_hostel";

    if (uri.empty()) {
        std::cerr << "MongoDB URI not provided.\n";
        std::cerr << "Usage: mongo_connection_test \"mongodb+srv://username:password@cluster-url/smart_hostel\"\n";
        std::cerr << "Or set the MONGODB_URI environment variable.\n";
        return 1;
    }

    try {
        mongocxx::instance instance{};

        // Same Atlas connection idea, using braces to avoid the most-vexing-parse on MSVC.
        mongocxx::client conn{mongocxx::uri{uri}};

        auto adminDb = conn.database("admin");
        auto pingResult = adminDb.run_command(make_document(kvp("ping", 1)));

        std::cout << "MongoDB connection successful.\n";
        std::cout << "Ping response: " << bsoncxx::to_json(pingResult.view()) << "\n";
        std::cout << "Target database: " << databaseName << "\n";
        return 0;
    } catch (const mongocxx::exception &exception) {
        std::cerr << "MongoDB connection failed: " << exception.what() << "\n";
        return 2;
    } catch (const std::exception &exception) {
        std::cerr << "Unexpected error: " << exception.what() << "\n";
        return 3;
    }
}
