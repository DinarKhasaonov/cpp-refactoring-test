#include <array>
#include <stdexcept>
#include <string>

using namespace std;

namespace {
    template <typename T>
    void CheckRange(T value, T min, T max, const char* what) {
        if (value < min) {
            throw domain_error(string(what) + " is too small");
        }
        if (value > max) {
            throw domain_error(string(what) + " is too big");
        }
    }

    bool IsLeapYear(int year) noexcept {
        return (year % 4 == 0) && ((year % 100 != 0) || (year % 400 == 0));
    }
}

void CheckDateTimeValidity(const DateTime& dt) {
    CheckRange(dt.year,   1, 9999, "year");
    CheckRange(dt.month,  1, 12,   "month");

    constexpr array<int, 12> month_lengths_common = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const int max_day = month_lengths_common[dt.month - 1] + (dt.month == 2 && IsLeapYear(dt.year) ? 1 : 0);
    CheckRange(dt.day,    1, max_day, "day");

    CheckRange(dt.hour,   0, 23, "hour");
    CheckRange(dt.minute, 0, 59, "minute");
    CheckRange(dt.second, 0, 59, "second");
}
