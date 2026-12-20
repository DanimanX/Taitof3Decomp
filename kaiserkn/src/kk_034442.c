/* ROM 0x034442: branch on opponent A3+0x3C sign: if negative, clear A2+0x58, update A2+0x67 via Kk_02A770, and yield via 0x02A8A2; else set A2+0x58=1 and yield via 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

static int sKk_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_034442(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];

    switch (r->pc) {
    case 0x00034442u:
        goto L_034442;
    default:
        /* 0x034458..0x034460, 0x034470..0x0344EC (no capture reaches it yet, not counted) */
        return -1;
    }

L_034442:
    if ((int32_t)rd32(m, a3 + 0x3Cu) < 0) {                        /* 0x034442..0x034446 tst.l $3c(a3) ; bpl.b $34464 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x034448 clr.w $58(a2) */
        push_long(m, r, 0x00034452u);                              /* 0x03444C jsr $2a770.l */
        if (Kk_02A770(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x00034458u);                              /* 0x034452 jsr $2a8a2.l */
        return sKk_02A8A2_yield(m, r);
    }

    wr16(m, a2 + 0x58u, 1u);                                       /* 0x034464 move.w #$1,$58(a2) */
    push_long(m, r, 0x00034470u);                                  /* 0x03446A jsr $2a8a2.l */
    return sKk_02A8A2_yield(m, r);
}
