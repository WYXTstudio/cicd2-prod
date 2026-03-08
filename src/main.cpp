#include "textstats/stats.h"

#include <iostream>

int main(int argc, char** argv) {
    const std::string input = textstats::join_arguments(argc, argv);

    if (input.empty()) {
        std::cerr << "Usage: textstats <text>\n";
        return 1;
    }

    const textstats::Stats stats = textstats::analyze_text(input);
    std::cout << textstats::format_report(stats);
    return 0;
}
