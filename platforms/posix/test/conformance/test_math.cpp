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
 * @file test_math.cpp
 *
 * The functions of <math.h> that PX4 calls, each with values that can be checked by hand.
 */

#include "conformance.h"

#include <float.h>
#include <math.h>

namespace
{

constexpr double kPi = 3.14159265358979323846;

/** The functions of <math.h> may differ in the last digits. */
void expect_close(double actual, double expected, const char *call)
{
	EXPECT_NEAR(actual, expected, fabs(expected) * 1e-15 * 8 + 1e-300) << call;
}

void expect_close(float actual, double expected, const char *call)
{
	EXPECT_NEAR(static_cast<double>(actual), expected, fabs(expected) * 1e-7 * 4 + 1e-40) << call;
}

} // namespace

#define EXPECT_CLOSE(call, expected) expect_close(call, expected, #call)

TEST(Math, Trigonometry)
{
	EXPECT_CLOSE(sin(kPi / 6), 0.5);
	EXPECT_CLOSE(cos(kPi / 3), 0.5);
	EXPECT_CLOSE(tan(kPi / 4), 1);
	EXPECT_CLOSE(asin(0.5), kPi / 6);
	EXPECT_CLOSE(acos(0.5), kPi / 3);
	EXPECT_CLOSE(atan(1.0), kPi / 4);
	EXPECT_CLOSE(atan2(1.0, -1.0), 3 * kPi / 4);
	EXPECT_CLOSE(atan2(-1.0, -1.0), -3 * kPi / 4);
	EXPECT_CLOSE(atan2(0.0, -1.0), kPi);
	EXPECT_CLOSE(tanh(0.5), 0.46211715726000975850);

	EXPECT_CLOSE(sinf(0.5f), 0.47942553860420300027);
	EXPECT_CLOSE(cosf(0.5f), 0.87758256189037271612);
	EXPECT_CLOSE(tanf(0.5f), 0.54630248984379051326);
	EXPECT_CLOSE(asinf(0.5f), kPi / 6);
	EXPECT_CLOSE(acosf(0.5f), kPi / 3);
	EXPECT_CLOSE(atanf(1.f), kPi / 4);
	EXPECT_CLOSE(atan2f(1.f, -1.f), 3 * kPi / 4);
	EXPECT_CLOSE(tanhf(0.5f), 0.46211715726000975850);
	EXPECT_TRUE(isnan(asin(2.0)));
	EXPECT_TRUE(isnan(acosf(-2.f)));
}

TEST(Math, PowersAndLogarithms)
{
	EXPECT_CLOSE(sqrt(2.0), 1.41421356237309504880);
	EXPECT_CLOSE(sqrtf(2.f), 1.41421356237309504880);
	EXPECT_CLOSE(cbrt(-27.0), -3);
	EXPECT_CLOSE(hypot(3.0, 4.0), 5);
	EXPECT_CLOSE(hypot(3e200, 4e200), 5e200);
	EXPECT_CLOSE(hypotf(3.f, 4.f), 5);
	EXPECT_CLOSE(pow(2.0, 0.5), 1.41421356237309504880);
	EXPECT_CLOSE(pow(-2.0, 3.0), -8);
	EXPECT_CLOSE(powf(2.f, 10.f), 1024);
	EXPECT_CLOSE(exp(1.0), 2.71828182845904523536);
	EXPECT_CLOSE(expf(1.f), 2.71828182845904523536);
	EXPECT_CLOSE(expm1f(1e-5f), 1.00000500001666670833e-5);
	EXPECT_CLOSE(log(10.0), 2.30258509299404568402);
	EXPECT_CLOSE(logf(10.f), 2.30258509299404568402);
	EXPECT_CLOSE(log2(8.0), 3);
	EXPECT_CLOSE(log10f(1000.f), 3);
	EXPECT_CLOSE(log1pf(1e-5f), 9.9999500003333308333e-6);
	EXPECT_TRUE(isnan(sqrt(-1.0)));
	EXPECT_TRUE(isinf(exp(1000.0)));
	EXPECT_TRUE(isinf(log(0.0)));
	EXPECT_CLOSE(y1(1.0), -0.78121282130028871655);
}

TEST(Math, Rounding)
{
	// THEN: halves are rounded away from zero, whatever the mode of the processor is
	const struct {
		double value, down, up, nearest;
	} cases[] {{2.5, 2, 3, 3}, {-2.5, -3, -2, -3}, {0.4, 0, 1, 0}, {-0.6, -1, -0.0, -1}, {1e17, 1e17, 1e17, 1e17}};

	for (const auto &c : cases) {
		EXPECT_DOUBLE_EQ(floor(c.value), c.down);
		EXPECT_DOUBLE_EQ(ceil(c.value), c.up);
		EXPECT_DOUBLE_EQ(round(c.value), c.nearest);
		EXPECT_EQ(llround(c.value), static_cast<long long>(c.nearest));
		EXPECT_DOUBLE_EQ(static_cast<double>(roundl(c.value)), c.nearest);
	}

	EXPECT_FLOAT_EQ(floorf(-1.5f), -2);
	EXPECT_FLOAT_EQ(ceilf(1.2f), 2);
	EXPECT_FLOAT_EQ(roundf(2.5f), 3);
	EXPECT_FLOAT_EQ(truncf(-1.9f), -1);
	EXPECT_EQ(lround(-2.5), -3);
	EXPECT_EQ(lroundf(2.5f), 3);
}

TEST(Math, PartsOfNumbers)
{
	double whole = 0;
	EXPECT_DOUBLE_EQ(modf(-3.25, &whole), -0.25);
	EXPECT_DOUBLE_EQ(whole, -3);
	int exponent = 0;
	EXPECT_DOUBLE_EQ(frexp(10.0, &exponent), 0.625);
	EXPECT_EQ(exponent, 4);
	EXPECT_FLOAT_EQ(frexpf(0.75f, &exponent), 0.75f);
	EXPECT_EQ(exponent, 0);
	EXPECT_DOUBLE_EQ(ldexp(0.625, 4), 10);
	EXPECT_DOUBLE_EQ(fmod(-7.0, 3.0), -1);
	EXPECT_FLOAT_EQ(fmodf(7.5f, 2.f), 1.5f);
	EXPECT_DOUBLE_EQ(fabs(-2.0), 2);
	EXPECT_FLOAT_EQ(fabsf(-2.f), 2);
	EXPECT_DOUBLE_EQ(copysign(3.0, -0.0), -3);
	EXPECT_GT(nextafterf(1.f, 2.f), 1.f);
	EXPECT_FLOAT_EQ(nextafterf(1.f, 2.f) - 1.f, FLT_EPSILON);
	EXPECT_DOUBLE_EQ(fmax(1.0, 2.0), 2);
	EXPECT_DOUBLE_EQ(fmin(1.0, static_cast<double>(NAN)), 1);
	EXPECT_FLOAT_EQ(fmaxf(NAN, 2.f), 2);
	EXPECT_FLOAT_EQ(fminf(1.f, 2.f), 1);
}

TEST(Math, KindsOfNumbers)
{
	// The compiler must not know the values
	volatile double zero = 0;
	const double nothing = zero / zero, large = 1 / zero;
	EXPECT_TRUE(isnan(nothing));
	EXPECT_FALSE(isnan(large));
	EXPECT_TRUE(isinf(large));
	EXPECT_TRUE(isinf(-large));
	EXPECT_FALSE(isinf(nothing));
	EXPECT_TRUE(isfinite(1.0));
	EXPECT_FALSE(isfinite(large));
	EXPECT_FALSE(isfinite(nothing));
	EXPECT_TRUE(signbit(-0.0));
	EXPECT_FALSE(signbit(0.0));
	EXPECT_TRUE(isnan(NAN) && isinf(INFINITY));
	EXPECT_NEAR(M_PI, kPi, 1e-15);
	EXPECT_NEAR(M_PI_2, kPi / 2, 1e-15);
	EXPECT_NEAR(M_E, 2.71828182845904523536, 1e-15);
	EXPECT_NEAR(M_SQRT2, 1.41421356237309504880, 1e-15);
}
