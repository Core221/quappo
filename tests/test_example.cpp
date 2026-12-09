
#include <gtest/gtest.h>

TEST(QuappoTests, BasicTest)
{
    EXPECT_EQ(1 + 1, 2);
}

TEST(QuappoTests, StringTest)
{
    EXPECT_STREQ("Quappo", "Quappo");
}
