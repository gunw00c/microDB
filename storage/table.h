#pragma once
#include "schema.h"
#include <fstream>
#include <string>
#include <vector>

class Table {
public:
    Table(const std::string& name,
          const Schema& schema,
          const std::string& file_path);

    void insertRow(const std::vector<std::string>& values);
    bool nextRow(std::vector<std::string>& out);

    void resetScan();

private:
    std::string name;
    Schema schema;
    std::string file_path;

    std::ifstream scan_stream;

    void writeHeader();
    void readHeader();
};