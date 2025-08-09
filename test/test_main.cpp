#include <gtest/gtest.h>

TEST(BasicTest, PassingTest) {
    EXPECT_EQ(2 + 2, 4);
}

TEST(BasicTest, TruthTest) {
    EXPECT_TRUE(true);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}