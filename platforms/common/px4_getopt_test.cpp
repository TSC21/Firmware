/*
 * Copyright (c) 2026 PX4 Development Team. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <gtest/gtest.h>

#include <vector>

#include <px4_platform_common/getopt.h>

class GetoptTest : public ::testing::Test
{
public:
	int next(const char *options)
	{
		return px4_getopt(_argv.size() - 1, const_cast<char **>(_argv.data()), options, &_index, &_argument);
	}

	void expectArguments(const std::vector<const char *> &expected)
	{
		ASSERT_EQ(_argv.size(), expected.size());

		for (size_t i = 0; i < expected.size(); i++) {
			EXPECT_STREQ(_argv[i], expected[i]) << "argv[" << i << "]";
		}
	}

	std::vector<const char *> _argv;
	int _index{1};
	const char *_argument{nullptr};
};

TEST_F(GetoptTest, OptionsBetweenArguments)
{
	// GIVEN: options after and between other arguments
	_argv = {"module", "start", "-d", "/dev/ttyS1", "now", "-f", "-t", "-5", "here", nullptr};

	// WHEN: they are parsed
	// THEN: all options are found
	EXPECT_EQ(next("d:ft:"), 'd');
	EXPECT_STREQ(_argument, "/dev/ttyS1");
	EXPECT_EQ(next("d:ft:"), 'f');
	EXPECT_EQ(next("d:ft:"), 't');
	EXPECT_STREQ(_argument, "-5");
	EXPECT_EQ(next("d:ft:"), -1);

	// THEN: the other arguments follow in their order
	EXPECT_EQ(_index, 6);
	expectArguments({"module", "-d", "/dev/ttyS1", "-f", "-t", "-5", "start", "now", "here", nullptr});
}

TEST_F(GetoptTest, UnknownOption)
{
	// GIVEN: an option that the module does not have
	_argv = {"module", "start", "-f", "-x", nullptr};

	// WHEN: the options are parsed
	// THEN: it is reported and argv does not change
	EXPECT_EQ(next("d:f"), '?');
	expectArguments({"module", "start", "-f", "-x", nullptr});
}

TEST_F(GetoptTest, MissingOptionArgument)
{
	// GIVEN: an option without its argument
	_argv = {"module", "start", "-f", "-d", nullptr};

	// WHEN: the options are parsed
	// THEN: it is reported and argv does not change
	EXPECT_EQ(next("d:f"), '?');
	expectArguments({"module", "start", "-f", "-d", nullptr});
}
