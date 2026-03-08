#include "textstats/stats.h"

#include <fmt/format.h>

namespace textstats {

std::string format_report(const Stats& stats) {
    return fmt::format(
        "lines: {}\nwords: {}\nchars: {}\n",
        stats.lines,
        stats.words,
        stats.chars
    );
}

} // namespace textstats
