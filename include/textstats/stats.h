#pragma once

#include <string>
#include <vector>

namespace textstats {

struct Stats {
    int lines {0};
    int words {0};
    int chars {0};
};

Stats analyze_text(const std::string& input);
std::string format_report(const Stats& stats);
std::string join_arguments(int argc, char** argv);
std::vector<std::string> split_words(const std::string& input);

} // namespace textstats
