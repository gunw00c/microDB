#include "storage_engine.h"
#include <fstream>
#include <sstream>

StorageEngine::StorageEngine(const std::string& data_dir)
    : data_dir(data_dir) {}

void StorageEngine::createTable(const std::string& name,
                                const Schema& schema) {
    std::string path = data_dir + "/" + name + ".tbl";
    tables[name] = std::make_shared<Table>(name, schema, path);
}

std::shared_ptr<Table> StorageEngine::openTable(const std::string& name) {
    return tables.at(name);
}

void StorageEngine::createTableFromCSV(const std::string& name,
                                       const Schema& schema,
                                       const std::string& csv_path) {
    createTable(name, schema);
    auto table = tables[name];

    std::ifstream csv(csv_path);
    std::string line;

    while (std::getline(csv, line)) {
        std::stringstream ss(line);
        std::string value;
        std::vector<std::string> row;

        while (std::getline(ss, value, ',')) {
            row.push_back(value);
        }
        table->insertRow(row);
    }
}