#pragma once
#include <memory>

class ASTNode;
class LogicalPlan;
class StorageEngine;

class QueryPlanner {
public:
    explicit QueryPlanner(std::shared_ptr<StorageEngine> storage);
    std::unique_ptr<LogicalPlan> createPlan(const ASTNode& ast);

private:
    std::shared_ptr<StorageEngine> storage;
};