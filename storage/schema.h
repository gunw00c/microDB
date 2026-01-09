#pragma once
#include <string>
#include <vector>

enum class ColumnType {
    INT,
    STRING
};

struct Column {
    std::string name;
    ColumnType type;
};

struct Schema {
    std::vector<Column> columns;
};