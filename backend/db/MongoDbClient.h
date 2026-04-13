#pragma once

#include <mongocxx/client.hpp>
#include <mongocxx/database.hpp>
#include <mongocxx/instance.hpp>
#include <mongocxx/uri.hpp>

#include <string>

class MongoDbClient {
  public:
    MongoDbClient(const std::string &uri, const std::string &databaseName);

    mongocxx::database &database();
    const std::string &databaseName() const;

  private:
    mongocxx::instance instance_;
    mongocxx::client client_;
    mongocxx::database database_;
    std::string databaseName_;
};
