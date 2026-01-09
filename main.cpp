#include <iostream>
#include <memory>
#include <csignal>

#include "server/db_server.h"
#include "storage/storage_engine.h"
#include "sql/sql_parser.h"
#include "planner/query_planner.h"
#include "executor/execution_engine.h"
#include "transaction/transaction_manager.h"
#include "concurrency/thread_pool.h"

std::atomic<bool> running{true};

void signalHandler(int) {
    running = false;
}

int main(int argc, char* argv[]) {
    //Turn off when ctrl + C is pressed
    std::signal(SIGINT, signalHandler);
    //Termination Signal, For normal use cases
    std::signal(SIGTERM, signalHandler);

    // --------------------------------------------------
    // Core system initialization
    // --------------------------------------------------
    auto storage_engine = std::make_shared<StorageEngine>("data/");
    auto transaction_manager = std::make_shared<TransactionManager>();
    auto execution_engine =
        std::make_shared<ExecutionEngine>(storage_engine, transaction_manager);
    auto query_planner =
        std::make_shared<QueryPlanner>(storage_engine);
    auto sql_parser =
        std::make_shared<SQLParser>();

    ThreadPool worker_pool(std::thread::hardware_concurrency());

    // --------------------------------------------------
    // Database server (TCP localhost)
    // --------------------------------------------------
    DBServer server(
        "127.0.0.1",
        54321, // DB listening port
        worker_pool,
        sql_parser,
        query_planner,
        execution_engine
    );

    std::cout << "MiniDB listening on 127.0.0.1:54321" << std::endl;

    // --------------------------------------------------
    // Main server loop
    // --------------------------------------------------
    server.start();

    while (running) {
        server.poll();  // accept & dispatch connections
    }

    // --------------------------------------------------
    // Graceful shutdown
    // --------------------------------------------------
    std::cout << "Shutting down MiniDB..." << std::endl;
    server.stop();
    worker_pool.shutdown();

    return 0;
}