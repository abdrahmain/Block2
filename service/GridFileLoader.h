#pragma once

#include <stdexcept>
#include <string>
#include <vector>

class GridFileLoadError : public std::runtime_error {
public:
    explicit GridFileLoadError(const std::string &message)
        : std::runtime_error(message) {}
};

class GridFileLoader {
public:
    static std::vector<std::vector<bool>> load(const std::string &path);
};
