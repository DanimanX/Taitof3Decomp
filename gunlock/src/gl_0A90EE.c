/* ROM 0x0A90EE: attract-sequence scrolling graphic loop (calls 0x0B562A, Gl_02EC78, yields via Gl_0014F2). */
#include "gl_auto.h"

/* ROM 0x0B562A: conditional sound command dispatch (early exit when disabled). */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0B563E.. (no capture reaches it yet, not counted) */
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

int Gl_0A90EE(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_word(r->d[0], 0x0040u);               /* 0x0A90EE */
    r->d[1] = set_word(r->d[1], 0x0020u);               /* 0x0A90F2 */
    r->d[2] = set_word(r->d[2], 0x0114u);               /* 0x0A90F6 */
    r->d[3] = set_word(r->d[3], 0x0120u);               /* 0x0A90FA */
    r->d[5] = set_word(r->d[5], 0x0006u);               /* 0x0A90FE */
    r->a[0] = 0x000C64F6u;                              /* 0x0A9102 */
    r->d[6] = 0x00000027u;                              /* 0x0A9108 */

    push_word(m, r, 0x0036u);                           /* 0x0A910A */
    push_long(m, r, 0x000A9114u);                       /* 0x0A910E */
    if (sGl_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                      /* 0x0A9114 */

    push_long(m, r, 0x000A911Cu);                       /* 0x0A9116 jsr $2ec78.l */
    if (Gl_02EC78(m, r) < 0)
        return -1;

    r->d[7] = 7u & rd16(m, 0x0040F04Cu);                /* 0x0A911C..0x0A911E */
    if (r->d[7] == 0u) {                                /* 0x0A9124 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u)); /* 0x0A9128 */
    }
    push_word(m, r, 1u);                                /* 0x0A912A */
    push_long(m, r, 0x000A9134u);                       /* 0x0A912E jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A9134u)                           /* yielded to scheduler */
        return 0;

    /* 0x0A9134..0x0A916E (no capture reaches past yield, not counted) */
    return -1;
}
