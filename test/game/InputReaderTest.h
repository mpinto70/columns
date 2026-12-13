#pragma once

#include "../mck/game/InputReaderMock.h"

#include <gtest/gtest.h>

namespace game::tst {
using ::testing::StrictMock;

class InputReaderTest : public ::testing::Test {
protected:
    void SetUp() override;
    void TearDown() override;

    std::unique_ptr<mck::InputReaderMock> reader;
};
} // namespace game::tst
