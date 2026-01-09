#include "table.h"
#include <stdexcept>
#include <cstdint>

Table::Table(const std::string& name,
             const Schema& schema,
             const std::string& file_path)
    : name(name), schema(schema), file_path(file_path)
{
    std::ifstream in(file_path, std::ios::binary);
    if (!in.good()) {
        writeHeader();
    }
}

void Table::writeHeader() {
    std::ofstream out(file_path, std::ios::binary);
    uint32_t col_count = schema.columns.size();
    out.write(reinterpret_cast<char*>(&col_count), sizeof(col_count));

    for (auto& col : schema.columns) {
        uint32_t name_len = col.name.size();
        out.write(reinterpret_cast<char*>(&name_len), sizeof(name_len));
        out.write(col.name.data(), name_len);

        uint32_t type = static_cast<uint32_t>(col.type);
        out.write(reinterpret_cast<char*>(&type), sizeof(type));
    }
}

void Table::insertRow(const std::vector<std::string>& values) {
    if (values.size() != schema.columns.size()) {
        throw std::runtime_error("Schema mismatch");
    }

    std::ofstream out(file_path, std::ios::binary | std::ios::app);

    for (size_t i = 0; i < values.size(); i++) {
        if (schema.columns[i].type == ColumnType::INT) {
            int v = std::stoi(values[i]);
            out.write(reinterpret_cast<char*>(&v), sizeof(v));
        } else {
            uint32_t len = values[i].size();
            out.write(reinterpret_cast<char*>(&len), sizeof(len));
            out.write(values[i].data(), len);
        }
    }
}

void Table::resetScan() {
    scan_stream.close();
    scan_stream.open(file_path, std::ios::binary);
    readHeader();
}

void Table::readHeader() {
    uint32_t col_count;
    scan_stream.read(reinterpret_cast<char*>(&col_count), sizeof(col_count));

    for (uint32_t i = 0; i < col_count; i++) {
        uint32_t name_len;
        scan_stream.read(reinterpret_cast<char*>(&name_len), sizeof(name_len));
        scan_stream.ignore(name_len + sizeof(uint32_t));
    }
}

bool Table::nextRow(std::vector<std::string>& out) {
    if (!scan_stream.good()) return false;

    out.clear();

    for (auto& col : schema.columns) {
        if (col.type == ColumnType::INT) {
            int v;
            if (!scan_stream.read(reinterpret_cast<char*>(&v), sizeof(v)))
                return false;
            out.push_back(std::to_string(v));
        } else {
            uint32_t len;
            if (!scan_stream.read(reinterpret_cast<char*>(&len), sizeof(len)))
                return false;
            std::string s(len, '\0');
            scan_stream.read(&s[0], len);
            out.push_back(s);
        }
    }

    return true;
}