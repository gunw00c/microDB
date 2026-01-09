#pragma once

#include <memory>
#include <string>

class ThreadPool;
class SQLParser;
class QueryPlanner;
class ExecutionEngine;

class DBServer {
public:
    DBServer(
        const std::string& host,
        int port,
        ThreadPool& workers,
        std::shared_ptr<SQLParser> parser,
        std::shared_ptr<QueryPlanner> planner,
        std::shared_ptr<ExecutionEngine> executor
    );

    void start();
    void poll();
    void stop();

private:
    int listen_fd;
    ThreadPool& workers;

    std::shared_ptr<SQLParser> parser;
    std::shared_ptr<QueryPlanner> planner;
    std::shared_ptr<ExecutionEngine> executor;

    void handleClient(int client_fd);
};