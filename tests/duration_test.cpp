#include<gtest/gtest.h>

#include "networking/duration.h"

TEST(convert_duration, convert_duration_check_default_value)
{
	duration dur(-1);
	int ms = dur.to_ms();
	EXPECT_EQ(ms, -1);

	duration dur1(0);
	int ms1 = dur1.to_ms();
	EXPECT_EQ(ms1, 0);
}

TEST(convert_duration, convert_duration_specify_values)
{
	duration dur(1.001);
	int ms = dur.to_ms();
	EXPECT_EQ(ms, 1001);

	duration dur1(1.003);
	int ms1 = dur1.to_ms();
	EXPECT_EQ(ms1, 1003);

	duration dur2(2.002);
	int ms2 = dur2.to_ms();
	EXPECT_EQ(ms2, 2002);
}