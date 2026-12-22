/* ROM 0x03960A: projectile-watch loop; if either projectile slot has bit 7 at +1 set, set A2+0x58=1 when (A2+1)&3 != 0, call Kk_02A770, and yield via 0x02A8A2 -> 0x000A86; else exit to 0x038EBA. */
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

int Kk_03960A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03963Cu: goto L_03963C;
    default: goto L_03960A;
    }

L_03960A:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x03960A tst.w ([$2c, a3], $1); 0x039612 bmi.b $39620 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x038EBAu); /* 0x039614 tst.w ([$30, a3], $1); 0x03961C bpl.w $38eba */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x039620 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x039624 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x039628 beq.b $39630 */
        wr16(m, r->a[2] + 0x58u, 1u);                                  /* 0x03962A move.w #$1, $58(a2) */
    }
    push_long(m, r, 0x039636u);                                        /* 0x039630 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03963Cu);                                        /* 0x039636 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03963C:
    goto L_03960A;                                                     /* 0x03963C bra.b $3960a */
}
