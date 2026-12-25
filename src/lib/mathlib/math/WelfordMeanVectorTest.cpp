/****************************************************************************
 *
 *   Copyright (C) 2021 PX4 Development Team. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 * 3. Neither the name PX4 nor the names of its contributors may be
 *    used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

#include <gtest/gtest.h>
#include <random>
#include <lib/matrix/matrix/math.hpp>
#include "WelfordMeanVector.hpp"

using namespace math;
using matrix::Vector3f;

TEST(WelfordMeanVectorTest, NoisySignal)
{
	const float std_dev = 3.f;
	std::normal_distribution<float> standard_normal_distribution{0.f, std_dev};
	std::default_random_engine random_generator{}; // Pseudo-random generator with constant seed
	random_generator.seed(42);
	WelfordMeanVector<float, 3> welford{};
	const int count = 1000;
	double sum = 0.;
	double sum_of_squares = 0.;

	for (int i = 0; i < count; i++) {
		const float noisy_value = standard_normal_distribution(random_generator);
		welford.update(Vector3f(noisy_value, noisy_value - 1.f, noisy_value + 1.f));
		sum += (double)noisy_value;
		sum_of_squares += (double)noisy_value * (double)noisy_value;
	}

	EXPECT_TRUE(welford.valid());

	// Compare with these samples and not with the distribution, whose variance is 0.4 (1 sigma) away from that of 1000 samples
	const double mean = sum / count;
	const double var = (sum_of_squares - count * mean * mean) / (count - 1);

	for (int i = 0; i < 3; i++) {
		EXPECT_NEAR(welford.mean()(i), mean + (i == 1 ? -1. : i == 2 ? 1. : 0.), 1e-3);
		EXPECT_NEAR(welford.variance()(i), var, 1e-2);
	}
}
