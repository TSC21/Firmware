/****************************************************************************
 *
 *   Copyright (c) 2026 PX4 Development Team. All rights reserved.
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

/**
 * @file queue.h
 *
 * <sys/queue.h>, a header of the BSDs that Linux and macOS have as well: lists whose links are inside
 * the elements. In every macro, `field` is the member of an element that has the links.
 *
 *  - SLIST: one link, new elements at the front
 *  - LIST: an element can be removed without the head
 *  - STAILQ: one link, new elements at both ends
 *  - TAILQ: both
 */

#pragma once

#include <stddef.h>

// One link to the next element

#define SLIST_HEAD(name, type) struct name { struct type *slh_first; }
#define SLIST_HEAD_INITIALIZER(head) { NULL }
#define SLIST_ENTRY(type) struct { struct type *sle_next; }
#define SLIST_INIT(head) do { (head)->slh_first = NULL; } while (0)
#define SLIST_EMPTY(head) ((head)->slh_first == NULL)
#define SLIST_FIRST(head) ((head)->slh_first)
#define SLIST_NEXT(element, field) ((element)->field.sle_next)
#define SLIST_FOREACH(element, head, field) \
	for ((element) = SLIST_FIRST(head); (element); (element) = SLIST_NEXT(element, field))

#define SLIST_INSERT_HEAD(head, element, field) do { \
		SLIST_NEXT(element, field) = SLIST_FIRST(head); \
		SLIST_FIRST(head) = (element); \
	} while (0)

#define SLIST_INSERT_AFTER(place, element, field) do { \
		SLIST_NEXT(element, field) = SLIST_NEXT(place, field); \
		SLIST_NEXT(place, field) = (element); \
	} while (0)

#define SLIST_REMOVE_HEAD(head, field) do { SLIST_FIRST(head) = SLIST_NEXT(SLIST_FIRST(head), field); } while (0)

#define SLIST_REMOVE(head, element, type, field) do { \
		struct type **slist_link = &SLIST_FIRST(head); \
		while (*slist_link != (element)) { slist_link = &SLIST_NEXT(*slist_link, field); } \
		*slist_link = SLIST_NEXT(element, field); \
	} while (0)

// A link to the next element, and to the link that leads here

#define LIST_HEAD(name, type) struct name { struct type *lh_first; }
#define LIST_HEAD_INITIALIZER(head) { NULL }
#define LIST_ENTRY(type) struct { struct type *le_next; struct type **le_prev; }
#define LIST_INIT(head) do { (head)->lh_first = NULL; } while (0)
#define LIST_EMPTY(head) ((head)->lh_first == NULL)
#define LIST_FIRST(head) ((head)->lh_first)
#define LIST_NEXT(element, field) ((element)->field.le_next)
#define LIST_FOREACH(element, head, field) \
	for ((element) = LIST_FIRST(head); (element); (element) = LIST_NEXT(element, field))

// Puts an element where a link leads to now
#define PX4_POSIX_LIST_INSERT(link, element, field) do { \
		if (((element)->field.le_next = *(link)) != NULL) { \
			(element)->field.le_next->field.le_prev = &(element)->field.le_next; \
		} \
		(element)->field.le_prev = (link); \
		*(element)->field.le_prev = (element); \
	} while (0)

#define LIST_INSERT_HEAD(head, element, field) PX4_POSIX_LIST_INSERT(&(head)->lh_first, element, field)
#define LIST_INSERT_AFTER(place, element, field) PX4_POSIX_LIST_INSERT(&(place)->field.le_next, element, field)

#define LIST_INSERT_BEFORE(place, element, field) do { \
		(element)->field.le_prev = (place)->field.le_prev; \
		(element)->field.le_next = (place); \
		*(place)->field.le_prev = (element); \
		(place)->field.le_prev = &(element)->field.le_next; \
	} while (0)

#define LIST_REMOVE(element, field) do { \
		if ((element)->field.le_next != NULL) { \
			(element)->field.le_next->field.le_prev = (element)->field.le_prev; \
		} \
		*(element)->field.le_prev = (element)->field.le_next; \
	} while (0)

// One link to the next element, and one from the head to the last link

#define STAILQ_HEAD(name, type) struct name { struct type *stqh_first; struct type **stqh_last; }
#define STAILQ_HEAD_INITIALIZER(head) { NULL, &(head).stqh_first }
#define STAILQ_ENTRY(type) struct { struct type *stqe_next; }
#define STAILQ_INIT(head) do { (head)->stqh_first = NULL; (head)->stqh_last = &(head)->stqh_first; } while (0)
#define STAILQ_EMPTY(head) ((head)->stqh_first == NULL)
#define STAILQ_FIRST(head) ((head)->stqh_first)
#define STAILQ_NEXT(element, field) ((element)->field.stqe_next)
#define STAILQ_FOREACH(element, head, field) \
	for ((element) = STAILQ_FIRST(head); (element); (element) = STAILQ_NEXT(element, field))

// Puts an element where a link leads to now
#define PX4_POSIX_STAILQ_INSERT(head, link, element, field) do { \
		if (((element)->field.stqe_next = *(link)) == NULL) { \
			(head)->stqh_last = &(element)->field.stqe_next; \
		} \
		*(link) = (element); \
	} while (0)

#define STAILQ_INSERT_HEAD(head, element, field) PX4_POSIX_STAILQ_INSERT(head, &(head)->stqh_first, element, field)
#define STAILQ_INSERT_TAIL(head, element, field) do { \
		(element)->field.stqe_next = NULL; \
		*(head)->stqh_last = (element); \
		(head)->stqh_last = &(element)->field.stqe_next; \
	} while (0)
#define STAILQ_INSERT_AFTER(head, place, element, field) PX4_POSIX_STAILQ_INSERT(head, &(place)->field.stqe_next, element, field)

#define STAILQ_REMOVE_HEAD(head, field) do { \
		if (((head)->stqh_first = STAILQ_NEXT((head)->stqh_first, field)) == NULL) { \
			(head)->stqh_last = &(head)->stqh_first; \
		} \
	} while (0)

#define STAILQ_REMOVE(head, element, type, field) do { \
		struct type **stailq_link = &(head)->stqh_first; \
		while (*stailq_link != (element)) { stailq_link = &STAILQ_NEXT(*stailq_link, field); } \
		if ((*stailq_link = STAILQ_NEXT(element, field)) == NULL) { \
			(head)->stqh_last = stailq_link; \
		} \
	} while (0)

// Links in both directions, and one from the head to the last link

#define TAILQ_HEAD(name, type) struct name { struct type *tqh_first; struct type **tqh_last; }
#define TAILQ_HEAD_INITIALIZER(head) { NULL, &(head).tqh_first }
#define TAILQ_ENTRY(type) struct { struct type *tqe_next; struct type **tqe_prev; }
#define TAILQ_INIT(head) do { (head)->tqh_first = NULL; (head)->tqh_last = &(head)->tqh_first; } while (0)
#define TAILQ_EMPTY(head) ((head)->tqh_first == NULL)
#define TAILQ_FIRST(head) ((head)->tqh_first)
#define TAILQ_NEXT(element, field) ((element)->field.tqe_next)

// The links of a head and of an element have the same layout, so the previous "last link" is found through either
#define TAILQ_LAST(head, name) (*(((struct name *)((head)->tqh_last))->tqh_last))
#define TAILQ_PREV(element, name, field) (*(((struct name *)((element)->field.tqe_prev))->tqh_last))

#define TAILQ_FOREACH(element, head, field) \
	for ((element) = TAILQ_FIRST(head); (element); (element) = TAILQ_NEXT(element, field))
#define TAILQ_FOREACH_REVERSE(element, head, name, field) \
	for ((element) = TAILQ_LAST(head, name); (element); (element) = TAILQ_PREV(element, name, field))

// Puts an element where a link leads to now
#define PX4_POSIX_TAILQ_INSERT(head, link, element, field) do { \
		if (((element)->field.tqe_next = *(link)) != NULL) { \
			(element)->field.tqe_next->field.tqe_prev = &(element)->field.tqe_next; \
		} else { \
			(head)->tqh_last = &(element)->field.tqe_next; \
		} \
		(element)->field.tqe_prev = (link); \
		*(element)->field.tqe_prev = (element); \
	} while (0)

#define TAILQ_INSERT_HEAD(head, element, field) PX4_POSIX_TAILQ_INSERT(head, &(head)->tqh_first, element, field)
#define TAILQ_INSERT_AFTER(head, place, element, field) PX4_POSIX_TAILQ_INSERT(head, &(place)->field.tqe_next, element, field)

#define TAILQ_INSERT_TAIL(head, element, field) do { \
		(element)->field.tqe_next = NULL; \
		(element)->field.tqe_prev = (head)->tqh_last; \
		*(head)->tqh_last = (element); \
		(head)->tqh_last = &(element)->field.tqe_next; \
	} while (0)

#define TAILQ_INSERT_BEFORE(place, element, field) do { \
		(element)->field.tqe_prev = (place)->field.tqe_prev; \
		(element)->field.tqe_next = (place); \
		*(place)->field.tqe_prev = (element); \
		(place)->field.tqe_prev = &(element)->field.tqe_next; \
	} while (0)

#define TAILQ_REMOVE(head, element, field) do { \
		if ((element)->field.tqe_next != NULL) { \
			(element)->field.tqe_next->field.tqe_prev = (element)->field.tqe_prev; \
		} else { \
			(head)->tqh_last = (element)->field.tqe_prev; \
		} \
		*(element)->field.tqe_prev = (element)->field.tqe_next; \
	} while (0)
