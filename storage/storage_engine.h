#pragma once
#include "table.h"
#include <memory>
#include <unordered_map>

class StorageEngine {
public:
    explicit StorageEngine(const std::string& data_dir);

    void createTable(const std::string& name,
                     const Schema& schema);

    void createTableFromCSV(const std::string& name,
                            const Schema& schema,
                            const std::string& csv_path);

    std::shared_ptr<Table> openTable(const std::string& name);

private:
    std::string data_dir;
    std::unordered_map<std::string, std::shared_ptr<Table>> tables;
};