#include "db/MongoDbClient.h"

MongoDbClient::MongoDbClient(const std::string &uri, const std::string &databaseName)
    : client_(mongocxx::uri{uri}), database_(client_[databaseName]), databaseName_(databaseName) {}

mongocxx::database &MongoDbClient::database() {
    return database_;
}

const std::string &MongoDbClient::databaseName() const {
    return databaseName_;
}
