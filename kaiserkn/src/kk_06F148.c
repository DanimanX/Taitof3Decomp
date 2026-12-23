/* ROM 0x06F148: step through a zero-terminated two-character list.
 * Injected directly. The preceding slash and NUL belong to the list selected by $6F0CE. */
#include "kk_auto.h"

int Kk_06F148(const f3mem_t *m, f3regs_t *r)
{
    if (r->d[0] & 0x80u) /* 0x06F148..0x06F14A */
        r->d[0] = set_word(r->d[0], 0xFFFFu); /* 0x06F14E */
    r->a[3] += (int16_t)r->d[0]; /* 0x06F152 */
    if ((int32_t)r->a[3] < 0x0006F17A) { /* 0x06F154..0x06F15A */
        r->a[3] = 0x0006F17Au + 1u; /* 0x06F164..0x06F16C */
    } else if (!rd8(m, r->a[3])) { /* 0x06F15C..0x06F15E */
        r->a[3] = 0x0006F17Au; /* 0x06F170..0x06F176 */
    }
    wr8(m, r->a[4], rd8(m, r->a[3])); /* 0x06F160 */
    r->a[7] += 4u; /* 0x06F162 */
    return 0;
}
