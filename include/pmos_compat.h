/* SPDX-License-Identifier: GPL-2.0 */
/*
 * Pixel 6 / postmarketOS (Phase C.2): Anpassungen von bcmdhd (Stand Linux
 * 6.18) an Linux 7.3. Per „-include“ (Kbuild) in jeder Übersetzungseinheit.
 * Lokal, nicht für upstream.
 */
#ifndef _PMOS_COMPAT_H_
#define _PMOS_COMPAT_H_

#include <linux/preempt.h>
#include <linux/string.h>
#include <linux/types.h>

/*
 * strncpy() ist in 7.x entfernt. Gleiche Semantik wie früher: höchstens n
 * Zeichen, Rest mit 0 auffüllen, kein garantierter Abschluss.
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

/* in_irq() ist entfernt, Nachfolger in_hardirq() */
#ifndef in_irq
#define in_irq() in_hardirq()
#endif

#endif /* _PMOS_COMPAT_H_ */
