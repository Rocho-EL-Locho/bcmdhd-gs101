/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Pixel 6 / postmarketOS: adaptations of bcmdhd (written for Linux 6.18)
 * to Linux 7.3. Pulled into every translation unit with "-include"
 * (Kbuild). Local, not for upstream.
 */
#ifndef _PMOS_COMPAT_H_
#define _PMOS_COMPAT_H_

#include <linux/preempt.h>
#include <linux/string.h>
#include <linux/types.h>

/*
 * strncpy() is gone in 7.x. Same semantics as before: at most n
 * characters, pad the rest with 0, no guaranteed termination.
 */
static inline char *pmos_strncpy(char *dst, const char *src, size_t n)
{
	size_t i;

	for (i = 0; i < n && src[i]; i++)
		dst[i] = src[i];
	for (; i < n; i++)
		dst[i] = '\0';
	return dst;
}
#define strncpy(d, s, n) pmos_strncpy((d), (s), (n))

/* in_irq() was removed, its successor is in_hardirq() */
#ifndef in_irq
#define in_irq() in_hardirq()
#endif

#endif /* _PMOS_COMPAT_H_ */
