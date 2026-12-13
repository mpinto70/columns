#include "util/Wait.h"

#include <gtest/gtest.h>

#include <chrono>

namespace util::tst {

namespace {
void check_wait(const size_t milli) {
    Wait::Clock::time_point after;

    Wait wait(std::chrono::milliseconds{ milli });
    Wait::Clock::time_point end = wait.end();
    wait.wait();
    after = Wait::Clock::now();
    EXPECT_LE(end, after) << milli;

    wait.reset();
    end = wait.end();
    wait.wait();
    after = Wait::Clock::now();
    EXPECT_LE(end, after) << milli;
}
} // namespace

TEST(WaitTest, wait) {
    for (size_t i = 0; i < 10; ++i) {
        check_wait(1);
        check_wait(10);
        check_wait(20);
        check_wait(30);
    }
}

namespace {
void check_end(const size_t milli) {
    Wait::Clock::time_point before = Wait::Clock::now();
    Wait wait(std::chrono::milliseconds{ milli });
    Wait::Clock::time_point end = before + std::chrono::milliseconds{ milli };
    EXPECT_LT(before, wait.end()) << milli;
    EXPECT_LE(end, wait.end()) << milli;

    before = Wait::Clock::now();
    wait.reset();
    end = before + std::chrono::milliseconds{ milli };
    EXPECT_LT(before, wait.end()) << milli;
    EXPECT_LE(end, wait.end()) << milli;
}
} // namespace

TEST(WaitTest, end) {
    for (size_t i = 0; i < 1000; ++i) {
        check_end(1);
        check_end(10);
        check_end(20);
        check_end(30);
    }
}
} // namespace util::tst
