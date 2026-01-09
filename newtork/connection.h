#pragma once

#include <string>

class Connection {
public:
    explicit Connection(int fd);

    std::string readMessage();
    void writeResult(const std::string& result);
    void writeError(const std::string& error);

    bool isOpen() const;
    void close();

private:
    int fd;
};