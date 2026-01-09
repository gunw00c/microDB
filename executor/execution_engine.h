#pragma once
#include <memory>

class LogicalPlan;
class Transaction;
class StorageEngine;
class TransactionManager;

class ExecutionEngine {
public:
    ExecutionEngine(
        std::shared_ptr<StorageEngine>,
        std::shared_ptr<TransactionManager>
    );

    std::shared_ptr<Transaction> beginTransaction();
    void commit(std::shared_ptr<Transaction>);
    void abort(std::shared_ptr<Transaction>);

    std::string execute(
        const LogicalPlan& plan,
        std::shared_ptr<Transaction> txn
    );

private:
    std::shared_ptr<StorageEngine> storage;
    std::shared_ptr<TransactionManager> txn_manager;
};