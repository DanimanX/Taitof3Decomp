/* ROM 0x03BE0E: CPU fighter AI wait loop: return to 0x03B6E0 if both ([$2C,A3],$1) and ([$30,A3],$1) are non-negative, else clear A2+0x58 if (A2+1)&3, update status via Kk_02A770, and yield 1 frame via 0x02A8A2/0x000A86. */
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

int Kk_03BE0E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03BE3Eu: goto L_03BE3E;
    default: goto L_03BE0E;
    }

L_03BE0E:
    if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x2Cu) + 1u) >= 0) {        /* 0x03BE0E tst.w ([$2c, a3], $1); 0x03BE16 bmi.b $3be24 */
        if ((int16_t)rd16(m, rd32(m, r->a[3] + 0x30u) + 1u) >= 0) return leave(r, 0x03B6E0u); /* 0x03BE18 tst.w ([$30, a3], $1); 0x03BE20 bpl.w $3b6e0 */
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[2] + 1u);          /* 0x03BE24 move.b $1(a2), d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 3u);       /* 0x03BE28 andi.b #$3, d0 */
    if ((uint8_t)r->d[0] != 0u) {                                      /* 0x03BE2C beq.b $3be32 */
        wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x03BE2E clr.w $58(a2) */
    }
    push_long(m, r, 0x03BE38u);                                        /* 0x03BE32 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03BE3Eu);                                        /* 0x03BE38 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03BE3E:
    goto L_03BE0E;                                                     /* 0x03BE3E bra.b $3be0e */
}
