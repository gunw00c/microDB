#include "executor/seq_scan.h"

SeqScan::SeqScan(std::shared_ptr<Table> table)
    : table(std::move(table)) {}

void SeqScan::Open() {
    table->resetScan();
}

bool SeqScan::Next(std::vector<std::string>& out_row) {
    return table->nextRow(out_row);
}

void SeqScan::Close() {
    // No-op for now
}