/* ROM 0x005A90: stop active BGM track stored at A5-0x5CE8 (1..14) via Gl_0B57D2 and clear A5-0x5CEA/A5-0x5CE8. */
#include "gl_auto.h"

int Gl_005A90(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x5CE8u);       /* 0x005A90 move.w -$5ce8(a5), d0 */

    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                            /* 0x005A94 beq.b $5ab0 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                          /* 0x005AB0 rts */
        return 0;
    }

    wr16(m, a5 - 0x5CEAu, 0u);                  /* 0x005A96 clr.w -$5cea(a5) */
    wr16(m, a5 - 0x5CE8u, 0u);                  /* 0x005A9A clr.w -$5ce8(a5) */
    if (d0w > 0x000Eu) {                        /* 0x005A9E..0x005AA2 cmpi.w #$e, d0 ; bhi.b $5ab0 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                          /* 0x005AB0 rts */
        return 0;
    }

    /* 0x005AA4  move.w $5a3c(pc, d0.w*2), -(a7) */
    push_word(m, r, rd16(m, 0x00005A3Cu + (uint32_t)(int32_t)(int16_t)d0w * 2u));
    push_long(m, r, 0x005AAEu);                 /* 0x005AA8 jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0)
        return -1;

    r->a[7] += 2u;                              /* 0x005AAE addq.l #$2, a7 */
    r->a[7] += 4u;                              /* 0x005AB0 rts */
    return 0;
}
