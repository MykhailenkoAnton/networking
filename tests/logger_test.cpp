#include<gtest/gtest.h>

#include "logger/log.h"

TEST(ValidLogVerbocity, CheckValidLogVerbocity)
{
	static_assert(IsValidVerbocityLevel<verbocity_level::error>);
	static_assert(IsValidVerbocityLevel<verbocity_level::info>);
	static_assert(IsValidVerbocityLevel<verbocity_level::warning>);
	static_assert(IsValidVerbocityLevel<verbocity_level::critical>);
}