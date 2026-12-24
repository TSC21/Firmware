/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
 *
 *   Redistribution and use in source and binary forms, with or without
 *   modification, are permitted provided that the following conditions
 *   are met:
 *
 *   1. Redistributions of source code must retain the above copyright
 *      notice, this list of conditions and the following disclaimer.
 *   2. Redistributions in binary form must reproduce the above copyright
 *      notice, this list of conditions and the following disclaimer in
 *      the documentation and/or other materials provided with the
 *      distribution.
 *   3. Neither the name PX4 nor the names of its contributors may be
 *      used to endorse or promote products derived from this software
 *      without specific prior written permission.
 *
 *   THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 *   "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 *   LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 *   FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 *   COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 *   INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 *   BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 *   OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 *   AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 *   LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 *   ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 *   POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

/**
 * @file test_calendar.cpp
 *
 * Dates and times of day, and their text.
 */

#include "conformance.h"
#include "known_limits.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <thread>

namespace
{

/** Sets the time zone for the time of a scope. */
class TimeZone
{
public:
	explicit TimeZone(const char *rule)
	{
		const char *const saved = getenv("TZ");
		_had_one = saved != nullptr;
		_saved = saved ? saved : "";
		EXPECT_EQ(setenv("TZ", rule, 1), 0);
		tzset();
	}

	~TimeZone()
	{
		_had_one ? setenv("TZ", _saved.c_str(), 1) : unsetenv("TZ");
		tzset();
	}

private:
	bool _had_one;
	std::string _saved;
};

tm date(int year, int month, int day, int hour = 0, int minute = 0, int second = 0)
{
	tm value{};
	value.tm_year = year - 1900;
	value.tm_mon = month - 1;
	value.tm_mday = day;
	value.tm_hour = hour;
	value.tm_min = minute;
	value.tm_sec = second;
	value.tm_isdst = -1;
	return value;
}

std::string formatted(const char *format, const tm &value)
{
	char text[200] {};
	strftime(text, sizeof(text), format, &value);
	return text;
}

} // namespace

TEST(Calendar, SecondsBecomeDatesAndBack)
{
	const struct {
		long long seconds;
		const char *text;
		int weekday, yearday;
	} moments[] {
		{0, "1970-01-01 00:00:00", 4, 0},
		{951782400, "2000-02-29 00:00:00", 2, 59},
		{1798761599, "2026-12-31 23:59:59", 4, 364},
		// The first seconds that 32 bits do not hold, with and without a sign
		{2147483648, "2038-01-19 03:14:08", 2, 18},
		{4294967296, "2106-02-07 06:28:16", 0, 37},
		{-1, "1969-12-31 23:59:59", 3, 364},
		{-2208988800, "1900-01-01 00:00:00", 1, 0},
	};

	for (const auto &moment : moments) {
		SCOPED_TRACE(moment.text);
		const time_t seconds = static_cast<time_t>(moment.seconds);
		tm value{};
		EXPECT_EQ(gmtime_r(&seconds, &value), &value);
		EXPECT_EQ(formatted("%Y-%m-%d %H:%M:%S", value), moment.text);
		EXPECT_EQ(value.tm_wday, moment.weekday);
		EXPECT_EQ(value.tm_yday, moment.yearday);
		EXPECT_EQ(value.tm_isdst, 0);
		EXPECT_EQ(timegm(&value), seconds);

		// THEN: the older function says the same, in memory of its own
		const tm *const shared = gmtime(&seconds);
		ASSERT_NE(shared, nullptr);
		EXPECT_EQ(shared->tm_year, value.tm_year);
		EXPECT_EQ(shared->tm_sec, value.tm_sec);
	}
}

TEST(Calendar, LocalTimeFollowsTheZone)
{
	const time_t winter = 1767225600, summer = 1782864000; // 2026-01-01 and 2026-07-01, 00:00 UTC
	tm value{};
	{
		const TimeZone zone("UTC0");
		EXPECT_EQ(localtime_r(&winter, &value), &value);
		EXPECT_EQ(formatted("%F %T %z %Z", value), "2026-01-01 00:00:00 +0000 UTC");
		EXPECT_EQ(timezone, 0);
	}
	{
		// WHEN: the zone is five and a half hours ahead
		const TimeZone zone("XYZ-5:30");
		EXPECT_EQ(localtime_r(&winter, &value), &value);
		EXPECT_EQ(formatted("%F %T %z", value), "2026-01-01 05:30:00 +0530");
		EXPECT_EQ(mktime(&value), winter);
		EXPECT_EQ(timezone, -19800);
		EXPECT_EQ(localtime(&winter)->tm_hour, 5);
	}
	{
		// WHEN: the zone has a summer time from the last Sunday of March to that of October
		const TimeZone zone("CET-1CEST,M3.5.0,M10.5.0/3");
		EXPECT_EQ(localtime_r(&winter, &value), &value);
		EXPECT_EQ(formatted("%F %H:%M", value), "2026-01-01 01:00");
		EXPECT_EQ(value.tm_isdst, 0);
		EXPECT_EQ(localtime_r(&summer, &value), &value);

		if (applies(conformance::limits::time_zones)) {
			return;
		}

		EXPECT_EQ(formatted("%F %H:%M %Z", value), "2026-07-01 02:00 CEST");
		EXPECT_GT(value.tm_isdst, 0);
		EXPECT_EQ(mktime(&value), summer);
		EXPECT_NE(daylight, 0);
		EXPECT_STREQ(tzname[0], "CET");
		EXPECT_STREQ(tzname[1], "CEST");
	}
}

TEST(Calendar, MktimePutsDatesInOrder)
{
	const TimeZone zone("UTC0");
	tm value = date(2026, 14, 33, 25, 61, 61);
	const time_t seconds = mktime(&value);
	EXPECT_EQ(formatted("%F %T", value), "2027-03-06 02:02:01");
	EXPECT_EQ(value.tm_wday, 6);
	EXPECT_EQ(value.tm_yday, 64);
	EXPECT_EQ(timegm(&value), seconds);
	const tm early = date(2026, 1, 1), late = date(2026, 1, 2);
	tm a = early, b = late;
	EXPECT_DOUBLE_EQ(difftime(mktime(&b), mktime(&a)), 86400);
	EXPECT_DOUBLE_EQ(difftime(mktime(&a), mktime(&b)), -86400);
}

TEST(Calendar, DatesHaveManyFormats)
{
	const TimeZone zone("UTC0");
	tm value = date(2026, 3, 5, 14, 7, 9);
	const time_t seconds = mktime(&value);
	const std::pair<const char *, std::string> formats[] {
		{"%a %A %b %B %h", "Thu Thursday Mar March Mar"}, {"%C %y %Y %d %e %j %m", "20 26 2026 05  5 064 03"}, {"%H %I %M %S %p", "14 02 07 09 PM"},
		{"%D %F %R %T %r", "03/05/26 2026-03-05 14:07 14:07:09 02:07:09 PM"}, {"%u %w %U %W %V %G %g", "4 4 09 09 10 2026 26"},
		{"%n%t%%", "\n\t%"}, {"%s", std::to_string(seconds)}, {"%c", "Thu Mar  5 14:07:09 2026"}, {"%x %X", "03/05/26 14:07:09"},
	};

	for (const auto &format : formats) {
		EXPECT_EQ(formatted(format.first, value), format.second) << format.first;
	}

	// THEN: a text that does not fit gives 0
	char text[11];
	EXPECT_EQ(strftime(text, sizeof(text), "%F", &value), 10u);
	EXPECT_EQ(strftime(text, 10, "%F", &value), 0u);

	EXPECT_STREQ(asctime(&value), "Thu Mar  5 14:07:09 2026\n");
	EXPECT_STREQ(ctime(&seconds), "Thu Mar  5 14:07:09 2026\n");
}

TEST(Calendar, TextBecomesADate)
{
	tm value{};
	const char *const text = "2026-03-05 14:07:09 rest";
	EXPECT_EQ(strptime(text, "%Y-%m-%d %H:%M:%S", &value), text + 19);
	EXPECT_EQ(formatted("%F %T", value), "2026-03-05 14:07:09");
	EXPECT_EQ(value.tm_wday, 4);
	EXPECT_EQ(value.tm_yday, 63);

	// THEN: names and numbers can have several forms
	const struct {
		const char *text, *format, *expected;
	} good[] {
		{"Thursday, 5 march 2026", "%A, %d %B %Y", "2026-03-05"}, {"mar 5 26", "%b %d %y", "2026-03-05"}, {"03/05/69", "%D", "1969-03-05"},
		{"  2026   064", "%Y%j", "2026"},
	};

	for (const auto &sample : good) {
		value = tm{};
		EXPECT_NE(strptime(sample.text, sample.format, &value), nullptr) << sample.text;
		EXPECT_EQ(formatted(strlen(sample.expected) == 4 ? "%Y" : "%F", value), sample.expected) << sample.text;
	}

	value = tm{};
	EXPECT_NE(strptime("02:30 PM", "%I:%M %p", &value), nullptr);
	EXPECT_EQ(value.tm_hour, 14);
	EXPECT_NE(strptime("12:00:01 AM", "%r", &value), nullptr);
	EXPECT_EQ(value.tm_hour, 0);

	for (const auto &wrong : {std::make_pair("2026-13-05", "%Y-%m-%d"), std::make_pair("25:00", "%H:%M"), std::make_pair("Mox", "%A"), std::make_pair("", "%d")}) {
		EXPECT_EQ(strptime(wrong.first, wrong.second, &value), nullptr) << wrong.first;
	}
}

TEST(Calendar, ThreadsDoNotDisturbEachOther)
{
	std::vector<std::thread> threads;

	for (int t = 0; t < 4; t++) {
		threads.emplace_back([t] {
			for (int i = 0; i < 2000; i++)
			{
				const time_t seconds = 86400LL * 365 * t + i;
				tm value{};
				gmtime_r(&seconds, &value);
				ASSERT_EQ(timegm(&value), seconds);
			}
		});
	}

	for (std::thread &thread : threads) {
		thread.join();
	}
}
