/* ROM 0x15DA7C: reset a task object at A4 -- toggle the flip bit at A4+0xAD,
 * install the motion script 0x15DACE, hand $4(A4) back to the object free
 * list (0x0A6954) and arm the shared object prologue at 0x003A4A:
 *
 *   15DA7C  bchg.b #$0,$AD(A4)
 *   15DA82  move.w #$FFF8,$52(A4)
 *   15DA88  bra.s  15DA90          (15DA8A move.w #8,$52(A4) is the other entry)
 *   15DA90  move.w #$8,$54(A4)
 *   15DA96  move.l #$15DACE,$1C(A4)
 *   15DA9E  lea $34(A4),A0 ; move.l A0,$20(A4)
 *   15DAA6  clr.w  $44(A4)
 *   15DAAA  jsr    0x0A6954        (unlink $4(A4) onto the free list)
 *   15DAB0  move.l #$0,$4(A4) ; move.w #$1,$4E(A4)
 *   15DABE  clr.w  $5E(A4) ; move.w #$0,$56(A4)
 *   15DAC8  jmp    0x003A4A        (its rts returns to our caller)
 *
 * Only A0/A1/A6 (prologue/leaf scratch) and Work RAM change; D0/D1 keep the
 * values 0x0A6954 leaves. */
#include "ea_auto.h"

/* 0x003A4A: install the five per-state entry points, point the object's tick
 * at 0x003A7A and refresh A4+0x20 / A0 with the state block at A4+0x34:
 *
 *   003A4A  move.l #$3A9A,$C(A4) ; move.l #$3AA0,$10(A4)
 *   003A52  move.l #$3AA6,$14(A4) ; move.l #$3AAC,$18(A4)
 *   003A6A  lea $34(A4),A0 ; move.l A0,$20(A4)
 *   003A72  lea $3A7A(PC),A6 ; move.l A6,(A4)
 *   003A78  rts */
static void ea_obj_prologue_3A4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    wr32(m, a4 + 0x0Cu, 0x00003A9Au);              /* 0x003A4A */
    wr32(m, a4 + 0x10u, 0x00003AA0u);              /* 0x003A52 */
    wr32(m, a4 + 0x14u, 0x00003AA6u);              /* 0x003A5A */
    wr32(m, a4 + 0x18u, 0x00003AACu);              /* 0x003A62 */

    a0 = a4 + 0x34u;                               /* 0x003A6A lea $34(A4),A0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x20u, a0);                       /* 0x003A6E move.l A0,$20(A4) */

    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea $3A7A(PC),A6 */
    wr32(m, a4, 0x00003A7Au);                      /* 0x003A76 move.l A6,(A4) */

    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

int Ea_15DA7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x15DA7C bchg.b #$0,$AD(A4) */
    wr8(m, a4 + 0xADu, (uint8_t)(rd8(m, a4 + 0xADu) ^ 0x01u));

    /* 0x15DA82 move.w #$FFF8,$52(A4) ; 0x15DA88 bra.s 0x15DA90 */
    wr16(m, a4 + 0x52u, 0xFFF8u);

    /* 0x15DA90 move.w #$8,$54(A4) */
    wr16(m, a4 + 0x54u, 0x0008u);

    /* 0x15DA96 move.l #$15DACE,$1C(A4) */
    wr32(m, a4 + 0x1Cu, 0x0015DACEu);

    /* 0x15DA9E lea $34(A4),A0 ; 0x15DAA2 move.l A0,$20(A4) */
    a0 = a4 + 0x34u;
    r->a[0] = a0;
    wr32(m, a4 + 0x20u, a0);

    /* 0x15DAA6 clr.w $44(A4) */
    wr16(m, a4 + 0x44u, 0u);

    /* 0x15DAAA jsr 0x0A6954 -- release $4(A4) to the free list */
    push_long(m, r, 0x0015DAB0u);
    Ea_0A6954(m, r);                               /* leaves D0 = old $4(A4) */

    /* 0x15DAB0 move.l #$0,$4(A4) ; 0x15DAB8 move.w #$1,$4E(A4) */
    wr32(m, a4 + 0x04u, 0u);
    wr16(m, a4 + 0x4Eu, 0x0001u);

    /* 0x15DABE clr.w $5E(A4) ; 0x15DAC2 move.w #$0,$56(A4) */
    wr16(m, a4 + 0x5Eu, 0u);
    wr16(m, a4 + 0x56u, 0u);

    /* 0x15DAC8 jmp 0x003A4A: tail jump, its rts pops our caller's PC */
    ea_obj_prologue_3A4A(m, r);
    return 0;
}
