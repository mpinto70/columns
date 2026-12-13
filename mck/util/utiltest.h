#pragma once

#include <gtest/gtest.h>

#include <memory>
#include <source_location>
#include <string>
#include <vector>

namespace mck {
std::string create_message(std::source_location local = std::source_location::current());

template <typename T>
void check_comparison(
      const std::vector<T>& ts,
      std::source_location local = std::source_location::current()) {
    const auto msg = create_message(local);
    EXPECT_NE(ts.size(), 0u) << msg;
    for (size_t i = 0; i < ts.size(); ++i) {
        for (size_t j = 0; j < ts.size(); ++j) {
            SCOPED_TRACE(msg + " " + std::to_string(i) + "/" + std::to_string(j));
            if (i == j) {
                EXPECT_EQ(ts[i], ts[j]);
            } else {
                EXPECT_NE(ts[i], ts[j]);
            }
        }
    }
}

template <typename T>
void check_comparison(
      const std::vector<std::shared_ptr<const T>>& pts,
      std::source_location local = std::source_location::current()) {
    const auto msg = create_message(local);
    EXPECT_NE(pts.size(), 0u) << msg;
    for (size_t i = 0; i < pts.size(); ++i) {
        for (size_t j = 0; j < pts.size(); ++j) {
            SCOPED_TRACE(msg + " " + std::to_string(i) + "/" + std::to_string(j));
            if (i == j) {
                EXPECT_EQ(*pts[i], *pts[j]);
            } else {
                EXPECT_NE(*pts[i], *pts[j]);
            }
        }
    }
}

template <typename T>
void check_comparison(
      const std::vector<std::shared_ptr<T>>& pts,
      std::source_location local = std::source_location::current()) {
    const auto msg = create_message(local);
    EXPECT_NE(pts.size(), 0u) << msg;
    for (size_t i = 0; i < pts.size(); ++i) {
        for (size_t j = 0; j < pts.size(); ++j) {
            SCOPED_TRACE(msg + " " + std::to_string(i) + "/" + std::to_string(j));
            if (i == j) {
                EXPECT_EQ(*pts[i], *pts[j]);
            } else {
                EXPECT_NE(*pts[i], *pts[j]);
            }
        }
    }
}

template <typename T>
void check_total_ordering(
      const std::vector<T>& ts,
      std::source_location local = std::source_location::current()) {
    const auto msg = create_message(local);
    EXPECT_NE(ts.size(), 0u) << msg;
    for (size_t i = 0; i < ts.size(); ++i) {
        for (size_t j = 0; j < ts.size(); ++j) {
            SCOPED_TRACE(msg + " " + std::to_string(i) + "/" + std::to_string(j));
            if (i == j) {
                EXPECT_EQ(ts[i], ts[j]);
            } else if (i < j) {
                EXPECT_LT(ts[i], ts[j]);
            } else {
                EXPECT_LT(ts[j], ts[i]);
            }
        }
    }
}

template <typename T>
void check_assignment(
      const T& t1,
      const T& t2,
      std::source_location local = std::source_location::current()) {
    SCOPED_TRACE(create_message(local));
    EXPECT_TRUE(not(t1 == t2));

    T r1 = t1;
    T r2 = t2;

    EXPECT_EQ(t1, r1);
    EXPECT_EQ(t2, r2);

    EXPECT_NE(t1, r2);
    EXPECT_NE(t2, r1);

    r1 = t2;
    r2 = t1;

    EXPECT_EQ(t1, r2);
    EXPECT_EQ(t2, r1);

    EXPECT_NE(t1, r1);
    EXPECT_NE(t2, r2);
}
} // namespace mck
