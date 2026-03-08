#include "textstats/stats.h"

#include <cctype>
#include <sstream>

namespace textstats {

std::vector<std::string> split_words(const std::string& input) {
    std::vector<std::string> words;
    std::istringstream stream(input);
    std::string word;
    while (stream >> word) {
        words.push_back(word);
    }
    return words;
}

Stats analyze_text(const std::string& input) {
    Stats stats {};

    stats.chars = static_cast<int>(input.size());

    if (!input.empty()) {
        stats.lines = 1;
        for (char ch : input) {
            if (ch == '\n') {
                ++stats.lines;
            }
        }
    }

    stats.words = static_cast<int>(split_words(input).size());
    return stats;
}

std::string join_arguments(int argc, char** argv) {
    std::string output;
    for (int i = 1; i < argc; ++i) {
        if (i > 1) {
            output += ' ';
        }
        output += argv[i];
    }
    return output;
}

} // namespace textstats
