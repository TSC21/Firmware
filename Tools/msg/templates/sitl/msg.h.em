@###############################################
@# EmPy template: a uORB message for programs that PX4 SITL is part of (px4/sitl.h).
@# The struct is the one of templates/uorb/msg.h.em, without the headers of PX4 and
@# with the comments of the .msg file, where units and frames are.
@#
@# Context: see px_generate_uorb_topic_files.py --headers
@###############################################
@{
import os
import re
import genmsg.msgs
from px_generate_uorb_topic_helper import * # this is in Tools/msg

struct_name = name_snake_case + '_s'
sorted_fields = sorted(spec.parsed_fields(), key=sizeof_field_type, reverse=True)
struct_size, padding_end_size = add_padding_bytes(sorted_fields, search_path)

def snake(base_type):
    return re.sub(r'(?<!^)(?=[A-Z])', '_', genmsg.names.package_resource_name(base_type)[1]).lower()

nested = []
for field in spec.parsed_fields():
    if not field.is_builtin and snake(field.base_type) not in nested:
        nested.append(snake(field.base_type))

comments = {}
for line in spec.text.split('\n'):
    match = re.match(r'^\s*[\w/]+(?:\[\d*\])?\s+(\w+)\s*(?:=[^#]*)?#\s*(.*\S)\s*$', line)
    if match:
        comments[match.group(1)] = match.group(2).replace('*/', '').rstrip('\\')

def comment(name):
    return ' ///< ' + comments[name] if name in comments else ''

fields_text = ''.join('%s %s;' % (convert_type(field.type), field.name) for field in sorted_fields)
}@
// Generated from msg/@(os.path.relpath(file_name_in, os.path.commonpath([os.path.abspath(p) for paths in search_path.values() for p in paths if os.path.isabs(p)] or ['/'])) if os.path.isabs(file_name_in) else file_name_in)
#pragma once

#include <px4/topic.h>
@[for name in nested]@
#include <px4/topics/@(name).h>
@[end for]@

PX4_MESSAGES_BEGIN

struct @(struct_name) {
@[for field in sorted_fields]@
@{
base, is_array, length = genmsg.msgs.parse_type(field.type)
c_type = type_map[base] if base in type_map else 'struct ' + snake(base) + '_s'
}@
	@(c_type) @(field.name)@('[%d]' % length if is_array else '');@(comment(field.name))
@[end for]@
@[if spec.constants]@
#ifdef __cplusplus

@[for constant in spec.constants]@
	static constexpr @(type_map[constant.type]) @(constant.name) = @(int(constant.val));@(comment(constant.name))
@[end for]@
#endif
@[end if]@
};

PX4_MESSAGES_END

@[if spec.constants]@
#ifndef __cplusplus
@[for constant in spec.constants]@
#define @(name_snake_case.upper())_@(constant.name) @(int(constant.val))
@[end for]@
#endif

@[end if]@
#define PX4_FIELDS_@(name_snake_case) "@(name_snake_case):@(fields_text)"@(''.join(' "\\n" PX4_FIELDS_' + name for name in nested))

@[for topic in topics]@
PX4_TOPIC(@(topic), @(struct_name), @(struct_size), @(get_message_hash(spec.parsed_fields(), search_path))u, PX4_FIELDS_@(name_snake_case))
@[end for]@
