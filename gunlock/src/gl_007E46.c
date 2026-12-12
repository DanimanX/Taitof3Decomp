/* ROM 0x007E46: Test the service switch and print its diagnostic before the first task wait. */
#include "gl_auto.h"

int Gl_007E46(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x4A0002u) & 2u) {                      /* 0x007E46..0x007E4E */
        r->pc = rd32(m, r->a[7]);                      /* 0x007E50 */
        r->a[7] += 4;
        return 0;
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x200u;        /* 0x007E52 */
    r->a[0] = 0x61C228u;                               /* 0x007E56 */
    push_long(m, r, 0x007E62u);                        /* 0x007E5C */
    /* 0x001D58..0x001D70: Print the inline string and align the return PC. */
    r->a[1] = rd32(m, r->a[7]);                        /* 0x001D58 */
    for (;;) {
        uint8_t c = rd8(m, r->a[1]++);                 /* 0x001D5A */
        r->d[1] = (r->d[1] & ~255u) | c;
        if (!c) break;                                 /* 0x001D5C */
        wr16(m, r->a[0], r->d[1]);                     /* 0x001D5E */
        r->a[0] += 0x80u;                              /* 0x001D60..0x001D64 */
    }
    r->d[0] = (r->a[1]+1u) & ~1u;                      /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                         /* 0x001D6E */
    r->a[7] += 4;                                      /* 0x001D70 */
    /* DATA 0x007E62-0x007E77: SERVICE SWITCH ERROR, NUL and padding. */
    wr8(m, r->a[5]-0x5CE0u, 0xFFu);                    /* 0x007E78 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xB3u;         /* 0x007E7C */
    r->a[4] = 0x007ECAu;                               /* 0x007E80 */
    unsigned switches = ~rd8(m, 0x4A0002u) & 0x12u;    /* 0x007E84..0x007E8C */
    r->d[6] = (r->d[6] & ~255u) | switches;
    push_word(m, r, 1);                                /* 0x007E90 */
    push_long(m, r, 0x007E9Au);                        /* 0x007E94 */
    r->pc = 0x0014F2u;
    return 0;
}
