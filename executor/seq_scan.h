#pragma once
#include "executor/operator.h"
#include "storage/table.h"
#include <memory>

class SeqScan : public Operator {
public:
    explicit SeqScan(std::shared_ptr<Table> table);

    void Open() override;
    bool Next(std::vector<std::string>& out_row) override;
    void Close() override;

private:
    std::shared_ptr<Table> table;
};