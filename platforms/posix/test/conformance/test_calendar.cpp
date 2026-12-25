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
#include "reference_gaps.h"

#include <limits.h>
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
		EXPECT_EQ(formatted("%F %H:%M %Z", value), "2026-07-01 02:00 CEST");
		EXPECT_GT(value.tm_isdst, 0);
		EXPECT_EQ(mktime(&value), summer);
		EXPECT_NE(daylight, 0);
		EXPECT_STREQ(tzname[0], "CET");
		EXPECT_STREQ(tzname[1], "CEST");
	}
}

TEST(Calendar, SummerTimeFollowsTheRule)
{
	// GIVEN: rules with weeks, with days counted in two ways, for the south, for the whole year and before midnight
	const char *const europe = "CET-1CEST,M3.5.0,M10.5.0/3", *const australia = "AEST-10AEDT,M10.1.0,M4.1.0/3";
	const char *const without_leap_day = "EST5EDT,J60/2,J300/2", *const with_leap_day = "EST5EDT,59/2,299/2";
	const char *const whole_year = "EST5EDT,0/0,J365/25";
	[[maybe_unused]] const char *const greenland = "<-02>2<-01>,M3.5.0/-1,M10.5.0/0";
	const struct {
		const char *rule;
		time_t time;
		const char *local;
	} samples[] {
		{europe, 1774745999, "2026-03-29 01:59:59 +0100 CET"},
		{europe, 1774746000, "2026-03-29 03:00:00 +0200 CEST"},
		{europe, 1792889999, "2026-10-25 02:59:59 +0200 CEST"},
		{europe, 1792890000, "2026-10-25 02:00:00 +0100 CET"},
		{australia, 1767225600, "2026-01-01 11:00:00 +1100 AEDT"},
		{australia, 1775318399, "2026-04-05 02:59:59 +1100 AEDT"},
		{australia, 1775318400, "2026-04-05 02:00:00 +1000 AEST"},
		{australia, 1791043200, "2026-10-04 03:00:00 +1100 AEDT"},
		{without_leap_day, 1709276399, "2024-03-01 01:59:59 -0500 EST"},
		{without_leap_day, 1709276400, "2024-03-01 03:00:00 -0400 EDT"},
		{with_leap_day, 1709189999, "2024-02-29 01:59:59 -0500 EST"},
		{with_leap_day, 1709190000, "2024-02-29 03:00:00 -0400 EDT"},
		{with_leap_day, 1772348400, "2026-03-01 03:00:00 -0400 EDT"},
#ifndef LACKS_HOURS_BEFORE_MIDNIGHT
		{greenland, 1774745999, "2026-03-28 22:59:59 -0200 -02"},
		{greenland, 1774746000, "2026-03-29 00:00:00 -0100 -01"},
#endif
#ifndef LACKS_SUMMER_TIME_AT_NEW_YEAR
		{whole_year, 1767225600, "2025-12-31 20:00:00 -0400 EDT"},
#endif
		{whole_year, 1768435200, "2026-01-14 20:00:00 -0400 EDT"},
		{whole_year, 1782864000, "2026-06-30 20:00:00 -0400 EDT"},
		{"<+0330>-3:30", 1782864000, "2026-07-01 03:30:00 +0330 +0330"},
		{"CET-1CEST-3,M3.5.0,M10.5.0/3", 1782864000, "2026-07-01 03:00:00 +0300 CEST"},
		{"EST5EDT", 1782864000, "2026-06-30 20:00:00 -0400 EDT"}, // without dates each system takes those of the United States
	};

	for (const auto &sample : samples) {
		SCOPED_TRACE(sample.rule);
		const TimeZone zone(sample.rule);
		tm value{};
		EXPECT_EQ(localtime_r(&sample.time, &value), &value);
		EXPECT_EQ(formatted("%F %T %z %Z", value), sample.local);

		// THEN: the way back is unique, because the date says whether summer time is in effect
		EXPECT_EQ(mktime(&value), sample.time);
	}

	// WHEN: a date in July claims to be in winter time
	// THEN: it is taken at its word, and then put right
	const TimeZone zone(europe);
	tm value = date(2026, 7, 1, 2);
	value.tm_isdst = 0;
	EXPECT_EQ(mktime(&value), 1782867600);
	EXPECT_EQ(value.tm_hour, 3);
	EXPECT_GT(value.tm_isdst, 0);

	// WHEN: a date does not say which of the two it is in
	// THEN: the rule decides, and in the hour that comes twice both answers are right
	value = date(2026, 7, 1, 2);
	EXPECT_EQ(mktime(&value), 1782864000);
	EXPECT_GT(value.tm_isdst, 0);
	value = date(2026, 10, 25, 2, 30);
	const time_t twice = mktime(&value);
	EXPECT_TRUE(twice == 1792888200 || twice == 1792891800) << twice;
}

TEST(Calendar, AZoneCanHaveTheNameOfAPlace)
{
	const TimeZone zone("Europe/Paris");
	const time_t summer = 1782864000;
	tm value{};
	EXPECT_EQ(localtime_r(&summer, &value), &value);

	if (applies(conformance::limits::time_zone_names)) {
		EXPECT_EQ(formatted("%F %H:%M %z", value), "2026-07-01 00:00 +0000");

	} else if (access("/usr/share/zoneinfo/Europe/Paris", R_OK) == 0) {
		EXPECT_EQ(formatted("%F %H:%M %z", value), "2026-07-01 02:00 +0200");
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
#ifndef LACKS_STRFTIME_WIDTHS
		{"%06Y %03C %06G %012F %010F", "002026 020 002026 002026-03-05 2026-03-05"},
#endif
#ifndef LACKS_STRFTIME_SIGN
		{"%+4Y %+6Y %+11F", "2026 +02026 +2026-03-05"},
#endif
	};

	for (const auto &format : formats) {
		EXPECT_EQ(formatted(format.first, value), format.second) << format.first;
	}

	// THEN: a text that does not fit gives 0
	char text[11];
	EXPECT_EQ(strftime(text, sizeof(text), "%F", &value), 10u);
	errno = 0;
	EXPECT_EQ(strftime(text, 10, "%F", &value), 0u);
#ifndef LACKS_STRFTIME_ERANGE
	EXPECT_EQ(errno, ERANGE);
#endif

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
		{"  2026   064", " %Y %j", "2026"},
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
	threads.reserve(4);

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

TEST(Calendar, TextHasManySpellings)
{
	const TimeZone zone("CET-1CEST,M3.5.0,M10.5.0/3");
	const struct {
		const char *text, *format;
		int year, month, day, hour, minute, second;
	} samples[] {
		{"Thu Mar  5 14:07:09 2026", "%c", 2026, 3, 5, 14, 7, 9}, {"2026-03-05", "%F", 2026, 3, 5, 0, 0, 0}, {"2026-3-5", "%F", 2026, 3, 5, 0, 0, 0},
		{"03/05/26 14:07:09", "%x %X", 2026, 3, 5, 14, 7, 9}, {"5.3.2026 14:07", "%d.%m.%Y %R", 2026, 3, 5, 14, 7, 0}, {"20 26 3 5", "%C %y %m %e", 2026, 3, 5, 0, 0, 0},
		{"20260305T140709", "%Y%m%dT%H%M%S", 2026, 3, 5, 14, 7, 9}, {"mar 5 2026%14:07:09", "%h%n%d%t%Y%%%T", 2026, 3, 5, 14, 7, 9}, {"4 2026-03-05", "%u %F", 2026, 3, 5, 0, 0, 0},
		{"4 2026-03-05", "%w %F", 2026, 3, 5, 0, 0, 0}, {"2026-03-05 14:07:09 CET", "%F %T %Z", 2026, 3, 5, 14, 7, 9}, {"2026", "%EY", 2026, 1, 1, 0, 0, 0}, {"05", "%Od", 1900, 1, 5, 0, 0, 0},
#ifndef LACKS_STRPTIME_WIDTHS
		{"+12026-3-5", "%+6Y-%m-%d", 12026, 3, 5, 0, 0, 0},
#endif
	};

	for (const auto &sample : samples) {
		SCOPED_TRACE(sample.text);
		tm value{};
		value.tm_mday = 1;
		EXPECT_STREQ(strptime(sample.text, sample.format, &value), "");
		EXPECT_EQ(value.tm_year + 1900, sample.year);
		EXPECT_EQ(value.tm_mon + 1, sample.month);
		EXPECT_EQ(value.tm_mday, sample.day);
		EXPECT_EQ(value.tm_hour, sample.hour);
		EXPECT_EQ(value.tm_min, sample.minute);
		EXPECT_EQ(value.tm_sec, sample.second);
	}

	// THEN: days of the week and of the year have their members
	tm value{};
	EXPECT_STREQ(strptime("7 064", "%u %j", &value), "");
	EXPECT_EQ(value.tm_wday, 0);
	EXPECT_EQ(value.tm_yday, 63);

#ifndef LACKS_STRPTIME_SUMMER
	EXPECT_STREQ(strptime("CEST", "%Z", &value), "");
	EXPECT_EQ(value.tm_isdst, 1);
	EXPECT_STREQ(strptime("CET", "%Z", &value), "");
	EXPECT_EQ(value.tm_isdst, 0);
#endif

	// THEN: these are read, and what becomes of their value is open
	for (const auto &other : {
		     std::make_pair("10", "%V"), std::make_pair("9", "%U"), std::make_pair("09", "%W"), std::make_pair("14:07 -0430", "%R %z"),
		     std::make_pair("1767225600", "%s"),
#ifndef LACKS_WEEK_BASED_YEARS
		     std::make_pair("26", "%g"), std::make_pair("2026", "%G"),
#endif
	     }) {
		value = tm{};
		EXPECT_STREQ(strptime(other.first, other.second, &value), "") << other.second;
	}

	for (const auto &wrong : {std::make_pair("2026-02", "%F"), std::make_pair("+1x", "%z"), std::make_pair("x", "%%"), std::make_pair("8", "%u"), std::make_pair("noon", "%p"), std::make_pair("Smarch", "%B")}) {
		EXPECT_EQ(strptime(wrong.first, wrong.second, &value), nullptr) << wrong.first;
	}
}

TEST(Calendar, FollowsTheZoneOfTheComputer)
{
	// GIVEN: no TZ
	unsetenv("TZ");
	tzset();
	EXPECT_STRNE(tzname[0], "");

	for (time_t time : {time_t{0}, time_t{1111276800}, time_t{1767225600}, time_t{1782864000}, time_t{4102444800}}) {
		tm local{}, utc{};
		ASSERT_EQ(localtime_r(&time, &local), &local);
		ASSERT_EQ(gmtime_r(&time, &utc), &utc);

		// THEN: no place is further than 14 hours from Greenwich, and the way back is right
		tm copy = local;
		EXPECT_LE(std::abs(difftime(timegm(&copy), time)), 14 * 3600);
		copy = local;
		EXPECT_EQ(mktime(&copy), time);
	}
}

TEST(Calendar, RefusesYearsThatDoNotFit)
{
	// GIVEN: a time whose year does not fit into an int
	const time_t far = static_cast<time_t>(1) << 60;
	tm value{};
	errno = 0;
	EXPECT_EQ(gmtime_r(&far, &value), nullptr);
	EXPECT_EQ(errno, EOVERFLOW);
	errno = 0;
	EXPECT_EQ(localtime_r(&far, &value), nullptr);
	EXPECT_EQ(errno, EOVERFLOW);

	// THEN: the month after the last one of the last year does not exist
	value = tm{};
	value.tm_year = INT_MAX;
	value.tm_mon = 12;
	value.tm_mday = 1;
	errno = 0;
	EXPECT_EQ(mktime(&value), -1);
#ifndef LACKS_MKTIME_EOVERFLOW
	EXPECT_EQ(errno, EOVERFLOW);
#endif
	EXPECT_EQ(timegm(&value), -1);
}

TEST(Calendar, ABrokenRuleBreaksNothing)
{
	for (const char *rule : {
		     "", "CET", "CET-", "C-1", "CET-1CEST,M3", "CET-1CEST,M3.5.0", "CET-1CEST,M3.5.0,M10.5.0/", "CET-1CEST,M13.5.0,M10.5.0",
		     "CET-1CEST,M3.6.0,M10.5.0", "CET-1CEST,M3.5.7,M10.5.0", "CET-1CEST,J366", "CET-1CEST,366,10", "CET-1CEST,M3.5.0,M10.5.0x", "<CET-1", "<C>1",
		     ":",
		     "CET-1:", "CET-1:2:3:4", "CET--1"
	     }) {
		// GIVEN: a value of TZ that is no rule. What it means is up to the system
		SCOPED_TRACE(rule);
		const TimeZone zone(rule);

		for (time_t time : {time_t{0}, time_t{1767225600}, time_t{1782864000}}) {
			// THEN: it means some zone that exists, and the way back is right
			tm local{};
			ASSERT_EQ(localtime_r(&time, &local), &local);
			tm copy = local;
			EXPECT_LE(std::abs(difftime(timegm(&copy), time)), 25 * 3600);
			EXPECT_EQ(mktime(&local), time);
		}
	}
}
