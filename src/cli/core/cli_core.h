#pragma once
#include <string>
#include <vector>
#include <map>

namespace gdo::cli::core {

class CLI {
public:
    CLI(int argc, char* argv[]);
    int run();

    void print_usage() const;
    void print_version() const;

private:
    int argc_;
    char** argv_;
    std::vector<std::string> args_;
    std::map<std::string, std::string> options_;

    bool parse_args();
    std::string get_option(const std::string& key, const std::string& default_val = "") const;
};

} // namespace gdo::cli::core
