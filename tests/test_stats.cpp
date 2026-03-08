#include "textstats/stats.h"

#include <cstdlib>
#include <iostream>
#include <string>

namespace {

void expect(bool condition, const std::string& message) {
    if (!condition) {
        std::cerr << "Test failed: " << message << '\n';
        std::exit(1);
    }
}

} // namespace

int main() {
    {
        const auto stats = textstats::analyze_text("hello github actions");
        expect(stats.lines == 1, "single line count");
        expect(stats.words == 3, "single line word count");
        expect(stats.chars == 20, "single line char count");
    }

    {
        const auto stats = textstats::analyze_text("one two\nthree");
        expect(stats.lines == 2, "multi-line count");
        expect(stats.words == 3, "multi-line word count");
    }

    {
        const auto report = textstats::format_report({2, 5, 12});
        expect(report == "lines: 2\nwords: 5\nchars: 12\n", "formatted report");
    }

    std::cout << "All tests passed\n";
    return 0;
}
