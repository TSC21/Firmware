/**
 * @file px4/topic.h
 *
 * What a program knows about a topic of PX4. The headers in px4/topics are
 * generated from PX4's message definitions (msg/) with these macros. They need
 * nothing else of PX4 and work in C and C++.
 */

#ifndef PX4_TOPIC_H
#define PX4_TOPIC_H

#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct px4_topic {
	const char *name; /**< such as "vehicle_attitude" */

	/**
	 * The fields as in a ULog file: "vehicle_attitude:uint64_t timestamp;float[4] q;...".
	 * Messages inside of the message follow, one in a line.
	 */
	const char *fields;

	/** PX4's hash over names and types of all fields. PX4 compares it when a program subscribes, so a changed definition does not go unnoticed */
	uint32_t hash;

	uint32_t size; /**< of the struct in bytes */
} px4_topic_t;

#ifdef __cplusplus
} // extern "C"

#include <type_traits>

namespace px4
{

/** A topic together with the type of its messages. px4::topic has one for each topic. */
template<typename MessageType>
struct Topic : px4_topic_t {
	using Message = MessageType;
	static_assert(std::is_trivially_copyable<MessageType>::value, "messages are copied as bytes");
};

} // namespace px4

#define PX4_MESSAGES_BEGIN namespace px4 {
#define PX4_MESSAGES_END }
#define PX4_TOPIC(name, type, size, hash, fields) \
	namespace px4 { namespace topic { \
	static_assert(sizeof(type) == (size), "the compiler lays out " #type " in another way than PX4"); \
	inline constexpr Topic<type> name{{#name, fields, hash, size}}; \
	} }

#else

#define PX4_MESSAGES_BEGIN
#define PX4_MESSAGES_END
#define PX4_TOPIC(name, type, size, hash, fields) \
	typedef char px4_size_of_##name[sizeof(struct type) == (size) ? 1 : -1]; \
	static const px4_topic_t px4_topic_##name = {#name, fields, hash, size};

#endif

#endif /* PX4_TOPIC_H */
