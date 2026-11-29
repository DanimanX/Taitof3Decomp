/* ROM 0x0A4010: pad/mask-driven object set-up pass.  Bit 0 of the mask byte at
 * A5-0x6105 (0x401EFB) spawns a descriptor (flag 0, payload A5-0x7E4, word
 * A5-0x6102+1) through 0x0004D2, bit 1 spawns a second one (flag 1, payload
 * A5+0xF8); then the fixed chain 0x003200 -> 0x0A429C -> 0x004E38 -> 0x006D96
 * runs and the routine returns.
 *
 *   0A4010  btst.b #0,-$6105(a5) ; 0A4016 beq.b 0A4032
 *   0A4018  D1.w = word(A5-0x6102) + 1 ; 0A401E D0 = long(A5-0x7E4)
 *   0A4022  push.w D1 ; push.l D0 ; push.b #0 ; jsr $4d2.l ; A7 += 8
 *   0A4032  btst.b #1,-$6105(a5) ; 0A4038 beq.b 0A4054
 *   0A403A  D1.w = word(A5-0x6102) + 1 ; 0A4040 D0 = long(A5+0xF8)
 *   0A4044  push.w D1 ; push.l D0 ; push.b #1 ; jsr $4d2.l ; A7 += 8
 *   0A4054  jsr $3200.l ; 0A405A bsr.w 0A429C ; 0A405E jsr $4e38.w
 *   0A4062  jsr $6d96.w ; 0A4066 rts
 *
 * Segment analysis (elvactr/work/SEGMENT_HOWTO.md): the whole call tree
 * 0A4010 -> {0004D2 -> 00077C/000722 -> 0007A6, 003200 -> 002E8C,
 * 004E38 -> 004F82/00508A, 006D96 -> 006C0E/006C66/006CA2/006CDE/006D3A/
 * 006EAE -> 006F3A, 0A429C} holds no TRAP #4/#5 and no jmp: the only trap is
 * the TRAP #2 inside 0x0A429C, which just drops task bits from A5-0x7D0C and
 * returns (Ea_0A429C models it), so there is exactly ONE segment: entry -> the
 * rts at 0A4066.  The old 20-pair capture crossed two VBlanks mid-call (pre
 * frame 0D19, post 0D1B) only because the routine is long (two 0x800-long
 * playfield clears), which test_fn discards; the segment captures here are
 * taken with F3_NOIRQ=1 (VBlank masked from entry to the post dump) and
 * F3_EXITPC=1, so each pair is entry (PC 0A4010) -> the return address pushed
 * on the stack (PC 0105B8), same frame:
 *   fn_0A4010_bit0  20 pairs, live mask (bit 0 only)      -> D0=1, D1=77770001
 *   fn_0A4010_b     20 pairs, F3_POKE8=401EFB=03 (both)    -> D0=1 or 0
 * The two sets are merged into fn_0A4010 (40 pairs, gfx/spr/dpram compared),
 * so both descriptor branches are exercised.  Both leave D1.w = 1
 * (word(A5-0x6102) + 1) and A7 = entry SP + 4.
 *
 * Nothing is saved or restored here, so D0/D1/A0 after the return are whatever
 * the callees left (0x0004D2's 0x77C ring writer leaves D0=1, A0=0x400000).
 * Every callee pops its own return address; the final rts pops the caller's
 * PC, so A7 ends at entry SP + 4 and r->pc is that popped value. */
#include "ea_auto.h"

int Ea_0A4010(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];

    /* 0x0A4010 btst.b #0,-$6105(a5) ; 0x0A4016 beq.b 0x0A4032 */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {
        /* 0x0A4018 move.w -$6102(a5),d1 ; 0x0A401C addq.w #1,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(rd16(m, a5 - 0x6102u) + 1u);
        r->d[0] = rd32(m, a5 - 0x07E4u);                /* 0x0A401E move.l -$7e4(a5),d0 */
        push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0A4022 move.w d1,-(a7) */
        push_long(m, r, r->d[0]);                       /* 0x0A4024 move.l d0,-(a7) */
        /* 0x0A4026 move.b #0,-(a7): a byte predecrement drops A7 by two and
         * puts the byte in the high half of the word at the new SP. */
        r->a[7] -= 2u;
        wr8(m, r->a[7], 0x00u);
        push_long(m, r, 0x000A4030u);                   /* 0x0A402A jsr $4d2.l */
        Ea_0004D2(m, r);                                /* pops that return address */
        r->a[7] += 8u;                                  /* 0x0A4030 addq.l #8,a7 */
    }

    /* 0x0A4032 btst.b #1,-$6105(a5) ; 0x0A4038 beq.b 0x0A4054 */
    a5 = r->a[5];                                       /* the ROM re-reads A5 */
    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {
        /* 0x0A403A move.w -$6102(a5),d1 ; 0x0A403E addq.w #1,d1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u)
                | (uint32_t)(uint16_t)(rd16(m, a5 - 0x6102u) + 1u);
        r->d[0] = rd32(m, a5 + 0x00F8u);                /* 0x0A4040 move.l $f8(a5),d0 */
        push_word(m, r, (uint16_t)(r->d[1] & 0xFFFFu)); /* 0x0A4044 move.w d1,-(a7) */
        push_long(m, r, r->d[0]);                       /* 0x0A4046 move.l d0,-(a7) */
        r->a[7] -= 2u;                                  /* 0x0A4048 move.b #1,-(a7) */
        wr8(m, r->a[7], 0x01u);
        push_long(m, r, 0x000A4052u);                   /* 0x0A404C jsr $4d2.l */
        Ea_0004D2(m, r);
        r->a[7] += 8u;                                  /* 0x0A4052 addq.l #8,a7 */
    }

    push_long(m, r, 0x000A405Au);                       /* 0x0A4054 jsr $3200.l */
    Ea_003200(m, r);
    push_long(m, r, 0x000A405Eu);                       /* 0x0A405A bsr.w 0x0A429C */
    Ea_0A429C(m, r);
    push_long(m, r, 0x000A4062u);                       /* 0x0A405E jsr $4e38.w */
    Ea_004E38(m, r);
    push_long(m, r, 0x000A4066u);                       /* 0x0A4062 jsr $6d96.w */
    Ea_006D96(m, r);

    /* 0x0A4066 rts: pop the caller's PC */
    r->pc = rd32(m, sp);
    r->a[7] = sp + 4u;
    return 0;
}
