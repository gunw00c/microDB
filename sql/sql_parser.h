#pragma once
#include <memory>
#include <string>

class ASTNode;

class SQLParser {
public:
    std::unique_ptr<ASTNode> parse(const std::string& sql);
};