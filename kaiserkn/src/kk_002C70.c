/* ROM 0x002C70: populate a DMA slot at A0 (caller tail with saved A0/A1 on stack) and return to caller's caller. */
#include "kk_auto.h"

/* ROM 0x002CAE: advance A0 by 4 and store next non-zero DMA sequence ID (A5-0x16C) at (A0). */
static int sKk_002CAE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w = (uint16_t)(rd16(m, a5 - 0x016Cu) + 1u);         /* 0x002CB0..0x002CB4 */

    r->a[0] += 4u;                                                 /* 0x002CAE addq.l #$4,a0 */
    if (d1w == 0u) {                                               /* 0x002CB6 bne.b $2cba */
        /* 0x002CB8 (no capture reaches it yet, not counted) */
        r->d[1] = 1u;
    } else {
        r->d[1] = set_word(r->d[1], d1w);
    }
    wr16(m, a5 - 0x016Cu, (uint16_t)r->d[1]);                      /* 0x002CBA move.w d1,-$16c(a5) */
    wr16(m, r->a[0], (uint16_t)r->d[1]);                           /* 0x002CBE move.w d1,(a0) */
    r->a[7] += 4u;                                                 /* 0x002CC0 rts */
    return 0;
}

int Kk_002C70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0x0Au, rd32(m, sp + 0u));                    /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, sp + 4u));                    /* 0x002C78 move.l $4(a7),$e(a0) */

    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    sKk_002CAE(m, r);

    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[7] = sp + 4u;                                             /* 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
    return 0;
}
