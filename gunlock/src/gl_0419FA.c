/* ROM 0x0419FA: look up a word from one of two PC-relative tables indexed by
 * the word at 2(A2), selecting the table based on whether (A2) equals 1. */
#include "gl_auto.h"

int Gl_0419FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    /* 0x0419FA: move.w $2(a2), d5 */
    uint16_t idx = rd16(m, a2 + 2u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | idx;

    /* 0x0419FE: cmpi.w #$1, (a2) */
    uint16_t flag = rd16(m, a2);

    /* 0x041A02: beq.b $41a10 */
    if (flag == 1u) {
        /* 0x041A10: lea.l $41a1c(pc), a1  — table2 at 0x041A1C */
        r->a[1] = 0x041A1Cu;
        /* 0x041A16: move.w (a1, d5.w * 2), d5 */
        uint16_t v = rd16(m, r->a[1] + (uint32_t)(idx * 2u));
        r->d[5] = (r->d[5] & 0xFFFF0000u) | v;
    } else {
        /* 0x041A04: lea.l $41a2a(pc), a1  — table1 at 0x041A2A */
        r->a[1] = 0x041A2Au;
        /* 0x041A0A: move.w (a1, d5.w * 2), d5 */
        uint16_t v = rd16(m, r->a[1] + (uint32_t)(idx * 2u));
        r->d[5] = (r->d[5] & 0xFFFF0000u) | v;
    }

    /* 0x041A0E / 0x041A1A: rts */
    r->a[7] += 4u;
    return 0;
}
