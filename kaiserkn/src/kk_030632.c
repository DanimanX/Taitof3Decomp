/* ROM 0x030632: projectile-watch loop; if either projectile slot has bit 7 at +1 set, clear A2+0x58 when (A2+1)&3 != 0, call Kk_02A770, and yield via 0x02A8A2 -> 0x000A86; else exit to 0x02FDDE. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

int Kk_030632(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x030662u: goto L_030662;
    default: goto L_030632;
    }

L_030632:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x030632 tst.w ([$2c, a3], $1); 0x03063A bmi.b $30648 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x02FDDEu); /* 0x03063C tst.w ([$30, a3], $1); 0x030644 bpl.w $2fdde */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x030648 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x03064C andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x030650 beq.b $30656 */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x030652 clr.w $58(a2) */
    }
    push_long(m, r, 0x03065Cu);                                        /* 0x030656 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x030662u);                                        /* 0x03065C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_030662:
    goto L_030632;                                                     /* 0x030662 bra.b $30632 */
}
