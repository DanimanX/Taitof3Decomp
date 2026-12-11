/* ROM 0x02693E: step down player weapon/level counters and set timer at a4+0x98 */
#include "gl_auto.h"

int Gl_02693E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t b;
    uint16_t w;

    wr8(m, a4 + 0x0083u, 0u);                      /* 0x02693E clr.b $83(a4) */
    b = (uint8_t)(rd8(m, a4 + 0x0082u) - 1u);      /* 0x026942 subq.b #1,$82(a4) */
    wr8(m, a4 + 0x0082u, b);
    if ((int8_t)b < 0) {                           /* 0x026946 bpl.b $2694c */
        wr8(m, a4 + 0x0082u, 0u);                  /* 0x026948 clr.b $82(a4) */
    }
    w = (uint16_t)(rd16(m, a4 + 0x009Au) - 1u);    /* 0x02694C subq.w #1,$9a(a4) */
    wr16(m, a4 + 0x009Au, w);
    if ((int16_t)w < 0) {                          /* 0x026950 bpl.b $26956 */
        wr16(m, a4 + 0x009Au, 0u);                 /* 0x026952 clr.w $9a(a4) */
    }
    w = (uint16_t)((rd16(m, a5 - 0x7F0Au) & 0x003Fu) + 4u); /* 0x026956..0x02695E */
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x0098u, w);                      /* 0x026960 move.w d0,$98(a4) */

    r->a[7] = sp + 4u;                             /* 0x026964 bra.b $2693c (rts) */
    return 0;
}
