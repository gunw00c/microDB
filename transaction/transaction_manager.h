#pragma once
#include <memory>

class Transaction;

class TransactionManager {
public:
    std::shared_ptr<Transaction> begin();
    void commit(std::shared_ptr<Transaction>);
    void abort(std::shared_ptr<Transaction>);
};