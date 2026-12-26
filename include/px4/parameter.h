/**
 * @file px4/parameter.h
 *
 * The name of a PX4 parameter together with its type. px4/parameters.hpp has one for
 * each parameter, generated from PX4's metadata.
 */

#pragma once

namespace px4
{

/** @tparam T float or int32_t */
template<typename T>
struct Parameter {
	const char *name;
};

} // namespace px4
