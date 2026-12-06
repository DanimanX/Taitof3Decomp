/* ROM 0x044000: object init body (entered through the 0x01C4B0 table). Uses
 * the object in A6 and the stack argument block: +0x2A = the table index
 * (byte at 0x0440B0 and long at 0x044098 -> +0xE and +0x38), +0x28 = the byte
 * for +0x29, +0x1E -> +0x34, +0x15 -> +0x14, +0x1A -> +0x6, +0x16 -> +0xA.
 * Sets +0 = 0x8C (bits 5/6 of +1/+2), +0x2B = 1, +0x18 = 0x1212, +0x16 = 0,
 * +0x3E = 0xFFFF, +0x3C = 0, +4 = 0, +0x10 = 0, bumps the live-object count
 * A5+0x35A and runs 0x044D7C + 0x0431AE(A6).
 *
 * Entry 0x044000 is 0x24 bytes into the body that starts at 0x043FDC (the
 * 0x0000 at 0x043FFE is that prologue's `cmpa.l #0,A6` immediate), so the
 * epilogue at 0x044092 pops d0-d1/a0/a6 from the caller's stack; captured to
 * an explicit exit at 0x044096 (the rts) with A6 = a live object slot.
 * Fix (full-register check): that exit sits ON the rts, so SP stops after the
 * movem pop (entry + 0x10) and the return-address pop is not modelled. */
#include "bb_auto.h"

int Bb_044000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    uint16_t d0w;

    /* 0x044000 ori.b #$0,d0: d0 unchanged, Z = (d0.b == 0) */
    if ((r->d[0] & 0xFFu) == 0u)               /* 0x044004 beq.w 0x044092 */
        goto epilogue;
    wr16(m, a5 + 0x35Au, (uint16_t)(rd16(m, a5 + 0x35Au) + 1u)); /* 0x044008 */
    wr32(m, a6, 0u);                           /* 0x04400C move.l #$0,(a6) */
    wr8(m, a6, 0x8Cu);                         /* 0x044012 move.b #$8c,(a6) */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u)); /* 0x044016 bset.b #6 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x20u)); /* 0x04401C bset.b #5 */
    wr8(m, a6 + 0x2Bu, 1u);                    /* 0x044022 move.b #$1,$2b(a6) */
    d0w = rd16(m, sp + 0x2Au);                 /* 0x044028 move.w $2a(a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr8(m, a6 + 0x0Eu,
        rd8(m, 0x000440B0u + (uint32_t)(int32_t)(int16_t)d0w)); /* 0x04402C */
    wr16(m, a6 + 0x30u, d0w);                  /* 0x044036 move.w d0,$30(a6) */
    wr32(m, a6 + 0x38u, rd32(m, 0x00044098u + (uint32_t)(int32_t)(int16_t)d0w * 4u)); /* 0x04403A */
    d0w = rd16(m, sp + 0x28u);                 /* 0x044040 move.w $28(a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    wr8(m, a6 + 0x29u, (uint8_t)d0w);          /* 0x044044 move.b d0,$29(a6) */
    wr16(m, a6 + 4u, 0u);                      /* 0x044048 move.w #$0,$4(a6) */
    wr16(m, a6 + 0x10u, 0u);                   /* 0x04404E move.w #$0,$10(a6) */
    push_long(m, r, 0x00044058u);              /* 0x044054 bsr.w 0x044D7C */
    if (Bb_044D7C(m, r) < 0)
        return -1;
    wr16(m, a6 + 0x18u, 0x1212u);              /* 0x044058 move.w #$1212,$18(a6) */
    wr16(m, a6 + 0x16u, 0u);                   /* 0x04405E move.w #$0,$16(a6) */
    wr16(m, a6 + 0x3Eu, 0xFFFFu);              /* 0x044064 move.w #$ffff,$3e(a6) */
    wr16(m, a6 + 0x3Cu, 0u);                   /* 0x04406A move.w #$0,$3c(a6) */
    wr32(m, a6 + 0x34u, rd32(m, sp + 0x1Eu));  /* 0x044070 move.l $1e(a7),$34(a6) */
    wr8(m, a6 + 0x14u, rd8(m, sp + 0x15u));    /* 0x044076 move.b $15(a7),$14(a6) */
    push_long(m, r, a6);                       /* 0x04407C pea.l (a6) */
    push_long(m, r, 0x00044082u);              /* 0x04407E bsr.w 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x044082 adda.w #$4,a7 */
    wr32(m, a6 + 6u, rd32(m, sp + 0x1Au));     /* 0x044086 move.l $1a(a7),$6(a6) */
    wr32(m, a6 + 0x0Au, rd32(m, sp + 0x16u));  /* 0x04408C move.l $16(a7),$a(a6) */
epilogue:
    r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x044092 movem.l (a7)+,d0-d1/a0/a6 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    /* 0x044096 rts: the capture is aborted AT the rts (SP = entry + 0x10), so
     * the return-address pop is not modelled. */
    return 0;
}
