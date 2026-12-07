/* ROM 0x1550F4: the "controller hand-off" step of the object in A4: mirror the
 * inverted controller word $BA(A4) into the 0x3795(A5) byte pair, refresh the
 * 0x60 controller records (0x0A66EC), clear the controller's active flag and,
 * while $4A(A4) has not reached the limit $BC(A4), only re-run the visibility
 * test 0x14F392 before handing the object on through the 0x3AA0 slot chain
 * (0x14(a4) -> 0x18(a4) -> the per-object step, here 0x3AAC). The other branch
 * (inside the controller box) is the state/spawn path at 0x155184. */
#include "ea_auto.h"

/* bfextu (a0){d0:4},d0 at 0x0BDEAE: the bit offset is D0 = column * 4, so it reads nibble `col` of the row. */
#define EA_MAP_NIB(m, a0, col) ((uint32_t)((rd8((m), (a0) + ((uint32_t)(col) >> 1)) >> (((col) & 1u) ? 0u : 4u)) & 0x0Fu))

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

static int s_2f3a(const f3mem_t *m, f3regs_t *r);
static void s_a66ec(const f3mem_t *m, f3regs_t *r);
static void s_150b26(const f3mem_t *m, f3regs_t *r);
static void s_bde8c(const f3mem_t *m, f3regs_t *r);
static void s_bd516(const f3mem_t *m, f3regs_t *r);
static void s_14f392(const f3mem_t *m, f3regs_t *r);
static int s_3aac(const f3mem_t *m, f3regs_t *r);
static int s_jmp_slot(const f3mem_t *m, f3regs_t *r, uint32_t a4);

/* Low word of a data register: .w operations leave the upper half alone. */
static uint16_t word_of(uint32_t v)
{
    return (uint16_t)v;
}

/* cmp2.w (addr),Dn: signed bounds {lo.w at addr, hi.w at addr+2}; 1 = inside.
 * (The C flag of cmp2 is set when Dn < lo or Dn > hi, so bcs = outside.) */
static int inside_bounds(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr);
    int16_t hi = (int16_t)rd16(m, addr + 2u);
    return (int16_t)v >= lo && (int16_t)v <= hi;
}

/* 0x0A67CC: hit test of one 0x18-byte controller record in A0 against the probe
 * point (D0.W, D1.W). Sets the record flags at $10(A0), copies $12(A0) into
 * $1C(A2) and leaves D2.W = -1 on a hit. */
static void s_a67cc(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];

    /* 0x0A67CC clr.w d2 */
    r->d[2] = set_word(r->d[2], 0u);
    /* 0x0A67CE cmp2.w (a0),d0 ; 0x0A67D2 bcs.b $a6810 */
    if (!inside_bounds(m, a0, word_of(r->d[0])))
        goto L_A6810;
    /* 0x0A67D4 cmp2.w $4(a0),d1 ; 0x0A67DA bcs.b $a6810 */
    if (!inside_bounds(m, a0 + 0x04u, word_of(r->d[1])))
        goto L_A6810;
    /* 0x0A67DC bset.b #$2,$10(a0) ; 0x0A67E2 bclr.b #$0,$10(a0) ;
     * 0x0A67E8 bclr.b #$1,$10(a0) */
    wr8(m, a0 + 0x10u, (uint8_t)((rd8(m, a0 + 0x10u) | 0x04u) & (uint8_t)~0x03u));
    /* 0x0A67EE tst.w d4 ; 0x0A67F0 beq.b $a67f8 ; 0x0A67F2 bset.b #$3,$10(a0) */
    if (word_of(r->d[4]) != 0u)
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));
    /* 0x0A67F8 move.b $12(a0),$1c(a2) */
    wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));
    /* 0x0A67FE move.w #$ffff,d2 */
    r->d[2] = set_word(r->d[2], 0xFFFFu);
    /* 0x0A6802 tst.b $1(a2) ; 0x0A6806 beq.b $a680e ; 0x0A6808 bset.b #$1,$10(a0) */
    if (rd8(m, a2 + 0x01u) != 0u)
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u));
    return;                                             /* 0x0A680E rts */
L_A6810:
    /* 0x0A6810 cmp2.w $8(a0),d0 ; 0x0A6816 bcs.b $a6852 */
    if (!inside_bounds(m, a0 + 0x08u, word_of(r->d[0])))
        return;
    /* 0x0A6818 cmp2.w $c(a0),d1 ; 0x0A681E bcs.b $a6852 */
    if (!inside_bounds(m, a0 + 0x0Cu, word_of(r->d[1])))
        return;
    /* 0x0A6820 bset.b #$2,$10(a0) ; 0x0A6826 bset.b #$0,$10(a0) ;
     * 0x0A682C bclr.b #$1,$10(a0) */
    wr8(m, a0 + 0x10u, (uint8_t)((rd8(m, a0 + 0x10u) | 0x05u) & (uint8_t)~0x02u));
    /* 0x0A6832 tst.w d4 ; 0x0A6834 beq.b $a683c ; 0x0A6836 bset.b #$3,$10(a0) */
    if (word_of(r->d[4]) != 0u)
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));
    /* 0x0A683C move.b $12(a0),$1c(a2) ; 0x0A6842 move.w #$ffff,d2 */
    wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));
    r->d[2] = set_word(r->d[2], 0xFFFFu);
    /* 0x0A6846 tst.b $1(a2) ; 0x0A684A beq.b $a680e (rts) ;
     * 0x0A684C bset.b #$1,$10(a0) */
    if (rd8(m, a2 + 0x01u) != 0u)
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u));
    /* 0x0A6852 rts */
}

/* 0x0A6746: walk the 96 controller records at -0x1568(A5) (0x18 bytes each) and
 * probe them with 0x0A67CC, skipping the object in D3; the first hit (D2.W < 0)
 * latches the probe point into $14/$16(A0) and returns. */
static void s_a6746(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A6746 lea.l -$1568(a5),a0 */
    r->a[0] = r->a[5] - 0x1568u;
    /* 0x0A674A moveq #$5f,d7 */
    r->d[7] = 0x5Fu;
    for (;;) {
        /* 0x0A674C tst.b $13(a0) ; 0x0A6750 beq.w $a6762 */
        if (rd8(m, r->a[0] + 0x13u) != 0u) {
            /* 0x0A6754 cmp.l a0,d3 ; 0x0A6756 beq.w $a6762 */
            if (r->d[3] != r->a[0]) {
                /* 0x0A675A bsr.w $a67cc */
                push_long(m, r, 0x0A675Eu);
                s_a67cc(m, r);
                r->a[7] += 4u;                          /* 0x0A680E/0x0A6852 rts */
                /* 0x0A675E tst.w d2 ; 0x0A6760 blt.b $a676c */
                if ((int16_t)word_of(r->d[2]) < 0) {
                    /* 0x0A676C move.w d0,$14(a0) ; 0x0A6770 move.w d1,$16(a0) ;
                     * 0x0A6774 rts */
                    wr16(m, r->a[0] + 0x14u, word_of(r->d[0]));
                    wr16(m, r->a[0] + 0x16u, word_of(r->d[1]));
                    r->a[7] += 4u;
                    return;
                }
            }
        }
        /* 0x0A6762 lea.l $18(a0),a0 ; 0x0A6766 dbra d7,$a674c */
        r->a[0] += 0x18u;
        r->d[7] = set_word(r->d[7], (uint16_t)(word_of(r->d[7]) - 1u));
        if (word_of(r->d[7]) == 0xFFFFu)
            break;
    }
    /* 0x0A676A rts */
    r->a[7] += 4u;
}

/* 0x0A66EC: refresh every controller record against the probe point (D0.W,
 * D1.W), skipping the object at $4(A4) (D3); D4 = the "force" flag.
 * D2/D3/D7 are saved: only D0, D1, A0 and A2 survive. */
static void s_a66ec(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A66EC movem.l d2-d3/d7,-(a7) */
    push_long(m, r, r->d[7]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    /* 0x0A66F0 move.l $4(a4),d3 */
    r->d[3] = rd32(m, r->a[4] + 0x04u);
    /* 0x0A66F4 bsr.w $a6746 */
    push_long(m, r, 0x0A66F8u);
    s_a6746(m, r);
    /* 0x0A66F8 movem.l (a7)+,d2-d3/d7 ; 0x0A66FC rts */
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[3] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;
}

/* 0x150B26: on-screen test of the object against the bound pair at 0x150B52
 * (x) and 0x150B56 (y); D0 = 0 inside, D0 = 0xFFFFFFFF outside. The bound
 * words sit after the two cmp2 extension words (base = the displacement word:
 * 0x150B32 + 0x20 and 0x150B44 + 0x12). */
static void s_150b26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x150B26 move.w $46(a4),d0 ; 0x150B2A sub.w $1bc4(a5),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u)));
    /* 0x150B2E cmp2.w $150b52(pc),d0 ; 0x150B34 bcs.w $150b4e */
    if (!inside_bounds(m, 0x150B52u, word_of(r->d[0]))) {
        r->d[0] = 0xFFFFFFFFu;                          /* 0x150B4E moveq #$ff,d0 */
        r->a[7] += 4u;                                  /* 0x150B50 rts */
        return;
    }
    /* 0x150B38 move.w $4a(a4),d0 ; 0x150B3C sub.w $1bc6(a5),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u)));
    /* 0x150B40 cmp2.w $150b56(pc),d0 ; 0x150B46 bcs.w $150b4e */
    if (!inside_bounds(m, 0x150B56u, word_of(r->d[0]))) {
        r->d[0] = 0xFFFFFFFFu;                          /* 0x150B4E */
        r->a[7] += 4u;
        return;
    }
    r->d[0] = 0u;                                       /* 0x150B4A moveq #$0,d0 */
    r->a[7] += 4u;                                      /* 0x150B4C rts */
}

/* 0x0BDE8C: tile-grid probe. D0 = x, D1 = y; returns the 4-bit attribute of the
 * grid cell in D0 (or 0 outside the grid). */
static void s_bde8c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0BDE8C sub.w $9a6(a5),d1 ; 0x0BDE90 asr.w #$3,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(word_of(r->d[1]) - rd16(m, a5 + 0x09A6u)));
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)word_of(r->d[1]) >> 3));
    /* 0x0BDE92 cmp.w $9aa(a5),d1 ; 0x0BDE96 bcc.b $bdeb4 (unsigned) */
    if (word_of(r->d[1]) >= rd16(m, a5 + 0x09AAu)) {
        r->d[0] = 0u;                                   /* 0x0BDEB4 moveq #$0,d0 */
        r->a[7] += 4u;                                  /* 0x0BDEB6 rts */
        return;
    }
    /* 0x0BDE98 sub.w $9a4(a5),d0 ; 0x0BDE9C asr.w #$3,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(word_of(r->d[0]) - rd16(m, a5 + 0x09A4u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)word_of(r->d[0]) >> 3));
    /* 0x0BDE9E cmp.w $9a8(a5),d0 ; 0x0BDEA2 bcc.b $bdeb4 */
    if (word_of(r->d[0]) >= rd16(m, a5 + 0x09A8u)) {
        r->d[0] = 0u;
        r->a[7] += 4u;
        return;
    }
    /* 0x0BDEA4 ext.l d0 ; 0x0BDEA6 lsl.l #$2,d0 ;
     * 0x0BDEA8 movea.l ([$9a0,a5],d1.w*4),a0 (the row pointer comes from the
     * long table at $9a0(A5)) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)word_of(r->d[0]);
    r->d[0] = r->d[0] << 2;
    {
        uint32_t row = rd32(m, rd32(m, a5 + 0x09A0u)
                              + (uint32_t)(int32_t)(int16_t)word_of(r->d[1]) * 4u);
        r->a[0] = row;
        /* 0x0BDEAE bfextu (a0){0:4},d0: the top nibble of the byte at a0 */
        r->d[0] = EA_MAP_NIB(m, row, r->d[0] >> 2);
    }
    r->a[7] += 4u;                                      /* 0x0BDEB2 rts */
}

/* 0x0BD516: 2x1 pixel-plane probe. D0 = x, D1 = y; D0.W = 0xFFFF when the
 * bit is set at (x,y), else 0 (D0's upper half is untouched; the ext.w only
 * sign-extends the byte sne.b wrote). */
static void s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0BD516 sub.w $998(a5),d0 ; 0x0BD51A asr.w #$2,d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(word_of(r->d[0]) - rd16(m, a5 + 0x0998u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)word_of(r->d[0]) >> 2));
    /* 0x0BD51C cmp.w $99c(a5),d0 ; 0x0BD520 bcc.b $bd542 */
    if (word_of(r->d[0]) >= rd16(m, a5 + 0x099Cu)) {
        r->d[0] = 0u;                                   /* 0x0BD542 moveq #$0,d0 */
        r->a[7] += 4u;                                  /* 0x0BD544 rts */
        return;
    }
    /* 0x0BD522 sub.w $99a(a5),d1 ; 0x0BD526 asr.w #$1,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(word_of(r->d[1]) - rd16(m, a5 + 0x099Au)));
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)word_of(r->d[1]) >> 1));
    /* 0x0BD528 cmp.w $99e(a5),d1 ; 0x0BD52C bcc.b $bd542 */
    if (word_of(r->d[1]) >= rd16(m, a5 + 0x099Eu)) {
        r->d[0] = 0u;
        r->a[7] += 4u;
        return;
    }
    /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ;
     * 0x0BD534 adda.w (a0,d1.w*2),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)word_of(r->d[0]);
    {
        uint32_t a0 = rd32(m, a5 + 0x0994u);
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0
                                  + (uint32_t)(int32_t)(int16_t)word_of(r->d[1]) * 2u);
        r->a[0] = a0;
        /* 0x0BD538 bftst (a0){0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)((EA_MAP_BIT(m, a0, r->d[0])) ? 0xFFFFu : 0x0000u));
    }
    r->a[7] += 4u;                                      /* 0x0BD540 rts */
}

/* 0x002F3A: queue one sound command. The id is the word stack argument at
 * 0x1C(SP). Dropped while the sound lock byte -$7EB0(A5) is set or when the id
 * is negative/greater than the limit at 0x8334; otherwise the id indexes the
 * record-pointer table at -$7EB4(A5) and the record's type byte selects a
 * handler through the word table at 0x2F84, after which the command counter at
 * 0xC00480 doubles. The handler bodies themselves are not translated. */
static int s_2f3a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc = 0;

    /* 0x002F3A movem.l d0-d2/a0-a2,-(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x002F3E tst.b -$7eb0(a5) ; 0x002F42 bne.b $2f7e */
    if (rd8(m, a5 - 0x7EB0u) == 0u) {
        /* 0x002F44 move.w $1c(a7),d0 ; 0x002F48 bmi.b $2f7e */
        int16_t id = (int16_t)rd16(m, r->a[7] + 0x1Cu);
        /* 0x002F4A move.w $8334.l,d2 ; 0x002F50 cmp.w d2,d0 ; 0x002F52 bgt.b $2f7e */
        if (id >= 0 && id <= (int16_t)rd16(m, 0x00008334u)) {
            uint32_t a1 = 0xC00000u;                        /* 0x002F54 lea.l $c00000.l,a1 */
            /* 0x002F5A move.w $480(a1),d1 ; 0x002F5E lsr.w #$1,d1 */
            r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a1 + 0x0480u) >> 1));
            /* 0x002F60 movea.l -$7eb4(a5),a0 ; 0x002F64 movea.l (a0,d0.w*4),a0 */
            r->a[0] = rd32(m, rd32(m, a5 - 0x7EB4u) + (uint32_t)((int32_t)id * 4));
            /* 0x002F68 moveq #$0,d0 ; 0x002F6A move.b (a0)+,d0 */
            r->d[0] = 0u;
            r->d[0] = set_word(r->d[0], rd8(m, r->a[0]));
            r->a[0] += 1u;
            /* 0x002F6C move.w $2f84(pc,d0.w),d0 (word offsets based at 0x2F84) */
            r->d[0] = set_word(r->d[0],
                               rd16(m, 0x00002F84u
                                    + (uint32_t)(int32_t)(int16_t)word_of(r->d[0]) * 2u));
            /* 0x002F74 jsr $2f84(pc,d0.w) */
            switch (0x00002F84u + (uint32_t)(int32_t)(int16_t)word_of(r->d[0])) {
            case 0x3134u:
                break;              /* 0x3134 is a bare rts: nothing to play */
            default:
                rc = -1;            /* 0x2F8E/0x3024/0x307A/0x311E: not translated */
                break;
            }
            /* 0x002F78 add.w d1,d1 ; 0x002F7A move.w d1,$480(a1) */
            r->d[1] = set_word(r->d[1], (uint16_t)(word_of(r->d[1]) + word_of(r->d[1])));
            wr16(m, a1 + 0x0480u, word_of(r->d[1]));
        }
    }
    /* 0x002F7E movem.l (a7)+,d0-d2/a0-a2 ; 0x002F82 rts */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;
    return rc;
}

/* 0x14F392: set/clear the visibility bits of the object at A4 from its
 * position box; {1:1} of the byte at $5e(A4) is 0x40 (word mask 0x4000),
 * {2:1} is 0x20 (word mask 0x2000). */
static void s_14f392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, d0, d1 = r->d[1];

    /* 0x14F392 move.l $8(a4),d0 ; 0x14F396 ble.w $14f3f6 */
    d0 = rd32(m, a4 + 0x08u);
    r->d[0] = d0;
    if ((int32_t)d0 <= 0)
        goto L_14F3F6;
    /* 0x14F39A movea.l d0,a0 ; 0x14F39C move.w $4a(a4),d0 ;
     * 0x14F3A0 sub.w $1bc6(a5),d0 */
    a0 = d0;
    r->a[0] = a0;
    d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u)));
    /* 0x14F3A4 move.w (a0),d1 ; 0x14F3A6 addq.w #$1,d1 ; 0x14F3A8 asl.w #$4,d1 */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a0) + 1u));
    d1 = set_word(d1, (uint16_t)(word_of(d1) << 4));
    /* 0x14F3AA cmpi.w #$ff18,d0 ; 0x14F3AE blt.w $14f3f0 */
    if ((int16_t)word_of(d0) < (int16_t)0xFF18)
        goto L_14F3F0;
    /* 0x14F3B2 add.w d1,d0 ; 0x14F3B4 cmpi.w #$1d0,d0 ; 0x14F3B8 bgt.w $14f3f0 */
    d0 = set_word(d0, (uint16_t)(word_of(d0) + word_of(d1)));
    if ((int16_t)word_of(d0) > (int16_t)0x01D0)
        goto L_14F3F0;
    /* 0x14F3BC move.w $46(a4),d0 ; 0x14F3C0 sub.w $1bc4(a5),d0 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x46u) - rd16(m, a5 + 0x1BC4u)));
    /* 0x14F3C4 move.w $2(a0),d1 ; 0x14F3C8 addq.w #$1,d1 ; 0x14F3CA asl.w #$3,d1 */
    d1 = set_word(d1, (uint16_t)(rd16(m, a0 + 0x02u) + 1u));
    d1 = set_word(d1, (uint16_t)(word_of(d1) << 3));
    /* 0x14F3CC sub.w d1,d0 ; 0x14F3CE cmpi.w #$ff18,d0 ; 0x14F3D2 blt.w $14f3f0 */
    d0 = set_word(d0, (uint16_t)(word_of(d0) - word_of(d1)));
    if ((int16_t)word_of(d0) < (int16_t)0xFF18)
        goto L_14F3F0;
    /* 0x14F3D6 add.w d1,d0 ; 0x14F3D8 add.w d1,d0 ;
     * 0x14F3DA cmpi.w #$228,d0 ; 0x14F3DE bgt.w $14f3f0 */
    d0 = set_word(d0, (uint16_t)(word_of(d0) + word_of(d1)));
    d0 = set_word(d0, (uint16_t)(word_of(d0) + word_of(d1)));
    if ((int16_t)word_of(d0) > (int16_t)0x0228)
        goto L_14F3F0;
    /* 0x14F3E2 bfclr $5e(a4){1:1} ; 0x14F3E8 bfset $5e(a4){2:1} */
    wr16(m, a4 + 0x5Eu, (uint16_t)(rd16(m, a4 + 0x5Eu) & 0xBFFFu));
    wr16(m, a4 + 0x5Eu, (uint16_t)(rd16(m, a4 + 0x5Eu) | 0x2000u));
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x14F3EE bra.b $14f3f6 */
    return;
L_14F3F0:
    /* 0x14F3F0 bfset $5e(a4){1:1} */
    wr16(m, a4 + 0x5Eu, (uint16_t)(rd16(m, a4 + 0x5Eu) | 0x4000u));
L_14F3F6:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                      /* 0x14F3F6 rts */
}

/* 0x004856: copy the object's position/size box from A4 into the display record
 * at $4(A4) and stamp it valid ($13 = 1). */
static void s_4856(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, a0;

    /* 0x004856 move.l $4(a4),d0 ; 0x00485A beq.w $48f4 */
    d0 = rd32(m, a4 + 0x04u);
    r->d[0] = d0;
    if (d0 == 0u) {
        r->a[7] += 4u;                                  /* 0x0048F4 rts */
        return;
    }
    /* 0x00485E movea.l d0,a0 */
    a0 = d0;
    r->a[0] = a0;
    /* 0x004860 tst.w $ac(a4) ; 0x004864 bne.b $4876 */
    if (rd16(m, a4 + 0xACu) == 0u) {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x86u));       /* 0x004866 */
        d0 = set_word(d0, rd16(m, a4 + 0x70u));         /* 0x00486C */
        d1 = set_word(r->d[1], rd16(m, a4 + 0x7Au));    /* 0x004870 */
    } else {
        wr16(m, a4 + 0xA8u, rd16(m, a4 + 0x88u));       /* 0x004876 */
        d0 = set_word(d0, rd16(m, a4 + 0x72u));         /* 0x00487C */
        d1 = set_word(r->d[1], rd16(m, a4 + 0x7Cu));    /* 0x004880 */
    }
    wr16(m, a0 + 0x00u, word_of(d0));                   /* 0x004884 move.w d0,(a0) */
    d0 = set_word(d0, (uint16_t)(word_of(d0) + rd16(m, a4 + 0x76u)));
    wr16(m, a0 + 0x02u, word_of(d0));                   /* 0x00488A */
    d0 = set_word(d0, rd16(m, a4 + 0x74u));             /* 0x00488E */
    wr16(m, a0 + 0x04u, word_of(d0));                   /* 0x004892 */
    d0 = set_word(d0, (uint16_t)(word_of(d0) + rd16(m, a4 + 0x78u)));
    wr16(m, a0 + 0x06u, word_of(d0));                   /* 0x00489A */
    wr16(m, a0 + 0x08u, word_of(d1));                   /* 0x00489E */
    d1 = set_word(d1, (uint16_t)(word_of(d1) + rd16(m, a4 + 0x80u)));
    wr16(m, a0 + 0x0Au, word_of(d1));                   /* 0x0048A6 */
    d0 = set_word(d0, rd16(m, a4 + 0x7Eu));             /* 0x0048AA */
    wr16(m, a0 + 0x0Cu, word_of(d0));                   /* 0x0048AE */
    d0 = set_word(d0, (uint16_t)(word_of(d0) + rd16(m, a4 + 0x82u)));
    wr16(m, a0 + 0x0Eu, word_of(d0));                   /* 0x0048B6 */
    /* 0x0048BA move.w $8a(a4),$aa(a4) */
    wr16(m, a4 + 0xAAu, rd16(m, a4 + 0x8Au));
    /* 0x0048C0..0x0048CC: camera-relative offset added to both box ends */
    d0 = set_word(d0, rd16(m, a4 + 0x46u));
    d1 = set_word(d1, rd16(m, a4 + 0x4Au));
    d0 = set_word(d0, (uint16_t)(word_of(d0) + rd16(m, a4 + 0x52u)));
    d1 = set_word(d1, (uint16_t)(word_of(d1) + rd16(m, a4 + 0x54u)));
    wr16(m, a0 + 0x00u, (uint16_t)(rd16(m, a0 + 0x00u) + word_of(d0)));
    wr16(m, a0 + 0x02u, (uint16_t)(rd16(m, a0 + 0x02u) + word_of(d0)));
    wr16(m, a0 + 0x04u, (uint16_t)(rd16(m, a0 + 0x04u) + word_of(d1)));
    wr16(m, a0 + 0x06u, (uint16_t)(rd16(m, a0 + 0x06u) + word_of(d1)));
    wr16(m, a0 + 0x08u, (uint16_t)(rd16(m, a0 + 0x08u) + word_of(d0)));
    wr16(m, a0 + 0x0Au, (uint16_t)(rd16(m, a0 + 0x0Au) + word_of(d0)));
    wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + word_of(d1)));
    wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + word_of(d1)));
    wr8(m, a0 + 0x13u, 1u);                             /* 0x0048EE move.b #$1,$13(a0) */
    /* 0x0048F4 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;
}

/* 0x003AAC: the generic object step (position box, view clip, sprite-list emit)
 * that our routine reaches with a jmp, so its rts belongs to our caller. The
 * 0x3B92/0x3A72 tail re-arms the object entry at 0x3A7A and returns. */
static int s_3aac(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a1;

    /* 0x003AAC clr.w $ae(a4) */
    wr16(m, a4 + 0xAEu, 0u);
    /* 0x003AB0 tst.w $b2(a4) ; 0x003AB4 bne.w $3b92 */
    if (rd16(m, a4 + 0xB2u) == 0u) {
        /* 0x003AB8 tst.w $ac(a4) ; 0x003ABC bne.b $3ac4 */
        if (rd16(m, a4 + 0xACu) == 0u)
            d0 = set_word(d0, rd16(m, a4 + 0x70u));     /* 0x003ABE */
        else
            d0 = set_word(d0, rd16(m, a4 + 0x72u));     /* 0x003AC4 */
        wr16(m, a4 + 0x98u, word_of(d0));               /* 0x003AC8 */
        d0 = set_word(d0, (uint16_t)(word_of(d0) + rd16(m, a4 + 0x76u)));
        wr16(m, a4 + 0x9Au, word_of(d0));               /* 0x003AD0 */
        d0 = set_word(d0, rd16(m, a4 + 0x74u));         /* 0x003AD4 */
        wr16(m, a4 + 0x9Eu, word_of(d0));               /* 0x003AD8 */
        d0 = set_word(d0, (uint16_t)(word_of(d0) - rd16(m, a4 + 0x78u)));
        wr16(m, a4 + 0x9Cu, word_of(d0));               /* 0x003AE0 */
        /* 0x003AE4..0x003AF8: position + camera offset, view-relative */
        d0 = set_word(d0, rd16(m, a4 + 0x46u));
        d1 = set_word(d1, rd16(m, a4 + 0x4Au));
        d0 = set_word(d0, (uint16_t)(word_of(d0) + rd16(m, a4 + 0x52u)));
        d1 = set_word(d1, (uint16_t)(word_of(d1) + rd16(m, a4 + 0x54u)));
        d0 = set_word(d0, (uint16_t)(word_of(d0) - rd16(m, a5 + 0x1BC4u)));
        d1 = set_word(d1, (uint16_t)(word_of(d1) - rd16(m, a5 + 0x1BC6u)));
        /* 0x003AFC movea.l $8(a4),a1 ; 0x003B00/0x003B02 shape box */
        a1 = rd32(m, a4 + 0x08u);
        r->a[1] = a1;
        d3 = set_word(d3, rd16(m, a1 + 0x00u));
        d2 = set_word(d2, rd16(m, a1 + 0x02u));
        d2 = set_word(d2, (uint16_t)(word_of(d2) + 1u));        /* 0x003B06 */
        d3 = set_word(d3, (uint16_t)(word_of(d3) + 1u));        /* 0x003B08 */
        d2 = set_word(d2, (uint16_t)(word_of(d2) << 4));        /* 0x003B0A lsl.w #$4,d2 */
        d3 = set_word(d3, (uint16_t)(word_of(d3) << 4));        /* 0x003B0C lsl.w #$4,d3 */
        /* 0x003B0E..0x003B2A: the visible box 0x140 x 0xE8 grown by the size */
        wr32(m, a5 - 0x60DEu, 0x00000140u);
        wr32(m, a5 - 0x60DAu, 0x000000E8u);
        wr16(m, a5 - 0x60DEu, (uint16_t)(rd16(m, a5 - 0x60DEu) - word_of(d2)));
        wr16(m, a5 - 0x60DAu, (uint16_t)(rd16(m, a5 - 0x60DAu) - word_of(d3)));
        wr16(m, a5 - 0x60DCu, (uint16_t)(rd16(m, a5 - 0x60DCu) + word_of(d2)));
        wr16(m, a5 - 0x60D8u, (uint16_t)(rd16(m, a5 - 0x60D8u) + word_of(d3)));
        /* 0x003B2E cmp2.w -$60de(a5),d0 ; 0x003B34 bcs.w $3b8c */
        if (inside_bounds(m, a5 - 0x60DEu, word_of(d0))) {
            /* 0x003B38 cmp2.w -$60da(a5),d1 ; 0x003B3E bcs.w $3b8c */
            if (inside_bounds(m, a5 - 0x60DAu, word_of(d1))) {
                uint32_t a2;
                /* 0x003B42 addq.w #$1,d2 ; 0x003B44 addq.w #$1,d3 ;
                 * 0x003B46 lsr.w #$1,d2 (d3 is not shifted) ;
                 * 0x003B48 sub.w d2,d0 ; 0x003B4A sub.w d3,d1 */
                d2 = set_word(d2, (uint16_t)(word_of(d2) + 1u));
                d3 = set_word(d3, (uint16_t)(word_of(d3) + 1u));
                d2 = set_word(d2, (uint16_t)(word_of(d2) >> 1));
                d0 = set_word(d0, (uint16_t)(word_of(d0) - word_of(d2)));
                d1 = set_word(d1, (uint16_t)(word_of(d1) - word_of(d3)));
                /* 0x003B4C move.w $4e(a4),d2 ; 0x003B50 andi.w #$7,d2 */
                d2 = set_word(d2, rd16(m, a4 + 0x4Eu));
                d2 = set_word(d2, (uint16_t)(word_of(d2) & 0x0007u));
                /* 0x003B54 lea.l $1cf0(a5),a2 ; 0x003B58 lea.l (a2,d2.w*2),a2 ;
                 * 0x003B5C tst.w (a2) ; 0x003B5E beq.b $3b8c */
                a2 = a5 + 0x1CF0u + (uint32_t)(int32_t)(int16_t)word_of(d2) * 2u;
                if (rd16(m, a2) != 0u) {
                    /* 0x003B60 subq.w #$1,(a2) */
                    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));
                    /* 0x003B62 lea.l $1d00(a5),a2 ; 0x003B66 lea.l (a2,d2.w*4),a2 ;
                     * 0x003B6A move.l a2,d2 ; 0x003B6C movea.l (a2),a2 */
                    a2 = a5 + 0x1D00u + (uint32_t)(int32_t)(int16_t)word_of(d2) * 4u;
                    d2 = a2;
                    a2 = rd32(m, a2);
                    /* 0x003B6E..0x003B86: push the display record, each store
                     * predecrementing A2 */
                    wr16(m, a2 - 2u, rd16(m, a4 + 0xCEu));  a2 -= 2u;
                    wr16(m, a2 - 2u, rd16(m, a4 + 0xACu));  a2 -= 2u;
                    wr16(m, a2 - 2u, rd16(m, a4 + 0x96u));  a2 -= 2u;
                    wr16(m, a2 - 2u, word_of(d1));          a2 -= 2u;
                    wr16(m, a2 - 2u, word_of(d0));          a2 -= 2u;
                    wr16(m, a2 - 2u, rd16(m, a4 + 0xD0u));  a2 -= 2u;
                    wr16(m, a2 - 2u, rd16(m, a4 + 0x84u));  a2 -= 2u;
                    wr32(m, a2 - 4u, a1);                   a2 -= 4u;
                    r->a[2] = a2;
                    wr32(m, d2, a2);                    /* 0x003B88 move.l a2,(d2.l) */
                }
            }
        }
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        /* 0x003B8C jsr $4856.l: it leaves its own D0/D1 behind */
        push_long(m, r, 0x3B92u);
        s_4856(m, r);
    } else {
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
    }
    /* 0x003B92 bra.w $3a72: lea.l $3a7a(pc),a6 ; move.l a6,(a4) ; rts */
    r->a[6] = 0x3A7Au;
    wr32(m, a4, 0x00003A7Au);
    return 0;
}

/* 0x003AA0: movea.l $14(a4),a0 ; jmp (a0), and 0x003AA6: movea.l $18(a4),a0 ;
 * jmp (a0) — the object's step-handler slot chain. Only the ROM entries this
 * routine can reach are resolved; a script-loop entry (0x3A7A/0x3A90/0x3A9A)
 * runs the untranslated 0x3B9A script VM, so it stays undecompiled. */
static int s_jmp_slot(const f3mem_t *m, f3regs_t *r, uint32_t a4)
{
    uint32_t t = rd32(m, a4 + 0x14u);
    r->a[0] = t;                                        /* 0x003AA0 */
    if (t == 0x3AA6u) {
        t = rd32(m, a4 + 0x18u);
        r->a[0] = t;                                    /* 0x003AA6 */
    }
    switch (t) {
    case 0x3AACu:
        return s_3aac(m, r);                            /* the generic object step */
    case 0x3B96u:
        wr32(m, a4, 0u);                                /* 0x003B96 clr.l (a4) ; rts */
        return 0;
    default:
        return -1;
    }
}

int Ea_1550F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    const uint32_t entry_sp = r->a[7];
    uint32_t d0, d1;
    int rc = 0;

    /* 0x1550F4 lea.l $3794(a5),a2 */
    r->a[2] = a5 + 0x3794u;
    /* 0x1550F8 move.w $ba(a4),d0 ; 0x1550FC eori.w #$ffff,d0 ;
     * 0x155100 move.w d0,$1(a2) */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0xBAu) ^ 0xFFFFu));
    wr16(m, a5 + 0x3795u, word_of(d0));
    /* 0x155104 move.w $46(a4),d0 ; 0x155108 move.w $4a(a4),d1 ;
     * 0x15510C move.w $cc(a4),d4 */
    d0 = set_word(d0, rd16(m, a4 + 0x46u));
    r->d[0] = d0;
    d1 = set_word(r->d[1], rd16(m, a4 + 0x4Au));
    r->d[1] = d1;
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0xCCu));
    /* 0x155110 jsr $a66ec.l */
    push_long(m, r, 0x155116u);
    s_a66ec(m, r);
    /* 0x155116 movea.l $4(a4),a0 ; 0x15511A tst.l a0 ; 0x15511C beq.w $155126 */
    r->a[0] = rd32(m, a4 + 0x04u);
    if (r->a[0] != 0u)
        wr16(m, r->a[0] + 0x10u, 0u);                   /* 0x155120 move.w #$0,$10(a0) */
    /* 0x155126 move.w $4a(a4),d0 ; 0x15512A cmp.w $bc(a4),d0 ;
     * 0x15512E bge.w $155136 ; 0x155132 bra.w $15520c */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x4Au));
    r->d[0] = d0;
    if ((int16_t)word_of(d0) < (int16_t)rd16(m, a4 + 0xBCu))
        goto L_15520C;                                  /* 0x155132 bra.w $15520c */
    {
        /* 0x155136 movem.l d0-d1/a0,-(a7) */
        push_long(m, r, r->a[0]);
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);
        /* 0x15513A jsr $150b26.l ; 0x155140 bne.w $155180 */
        push_long(m, r, 0x155140u);
        s_150b26(m, r);
        if (r->d[0] == 0u) {
            /* 0x155144 move.w $4a(a4),d1 ; 0x155148 move.w $46(a4),d0 ;
             * 0x15514C jsr $bde8c.l */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
            push_long(m, r, 0x155152u);
            s_bde8c(m, r);
            /* 0x155152 move.w #$8,d1 ; 0x155156 lea.l $155170(pc),a0 ;
             * 0x15515C move.w (a0,d0.w*2),d0 ; 0x155160 add.w d0,d1 */
            r->d[1] = set_word(r->d[1], 0x0008u);
            r->a[0] = 0x00155170u;
            r->d[0] = set_word(r->d[0],
                               rd16(m, 0x00155170u
                                    + (uint32_t)(int32_t)(int16_t)word_of(r->d[0]) * 2u));
            r->d[1] = set_word(r->d[1], (uint16_t)(word_of(r->d[1]) + word_of(r->d[0])));
            /* 0x155162 move.w d1,-(a7) ; 0x155164 jsr $2f3a.l ;
             * 0x15516A lea.l $2(a7),a7 */
            push_word(m, r, word_of(r->d[1]));
            push_long(m, r, 0x15516Au);
            {
                int rcs = s_2f3a(m, r);
                if (rcs != 0)
                    rc = rcs;
            }
            r->a[7] += 2u;
            goto L_155184;
        }
        /* 0x155180 tst.w #$8 — flags only, nothing reads them */
    }
L_155184:
    /* 0x155184 movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x155188 move.w $46(a4),d4 ; 0x15518C move.w $4a(a4),d1 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x46u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au));
    /* 0x155190 move.w #$3,$54(a4) */
    wr16(m, a4 + 0x54u, 0x0003u);
    /* 0x155196 move.l #$155274,$1c(a4) */
    wr32(m, a4 + 0x1Cu, 0x00155274u);
    /* 0x15519E lea.l $34(a4),a0 ; 0x1551A2 move.l a0,$20(a4) */
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, a4 + 0x34u);
    /* 0x1551A6 clr.w $44(a4) */
    wr16(m, a4 + 0x44u, 0u);
    /* 0x1551AA move.w $bc(a4),$4a(a4) */
    wr16(m, a4 + 0x4Au, rd16(m, a4 + 0xBCu));
    /* 0x1551B0 clr.w $4c(a4) */
    wr16(m, a4 + 0x4Cu, 0u);
    /* 0x1551B4 clr.l $68(a4) */
    wr32(m, a4 + 0x68u, 0u);
    /* 0x1551B8 move.l #$1558ba,$d6(a4) */
    wr32(m, a4 + 0xD6u, 0x001558BAu);
    /* 0x1551C0 move.w $1558ba(pc),$d4(a4) (the value at 0x1558BA) */
    r->d[4] = set_word(r->d[4], rd16(m, 0x001558BAu));
    wr16(m, a4 + 0xD4u, word_of(r->d[4]));
    /* 0x1551C8 move.w d4,d0 ; 0x1551CA jsr $bd516.l ; 0x1551D0 blt.w $1551e8 */
    r->d[0] = set_word(r->d[0], word_of(r->d[4]));
    push_long(m, r, 0x1551D0u);
    s_bd516(m, r);
    if ((int16_t)word_of(r->d[0]) >= 0) {
        /* 0x1551D4 move.l #$15533e,$1c(a4) ; 0x1551DC lea.l $34(a4),a0 ;
         * 0x1551E0 move.l a0,$20(a4) ; 0x1551E4 clr.w $44(a4) */
        wr32(m, a4 + 0x1Cu, 0x0015533Eu);
        r->a[0] = a4 + 0x34u;
        wr32(m, a4 + 0x20u, a4 + 0x34u);
        wr16(m, a4 + 0x44u, 0u);
    }
    /* 0x1551E8 tst.w $3790(a5) ; 0x1551EC beq.w $155208 */
    if (rd16(m, a5 + 0x3790u) != 0u) {
        /* 0x1551F0 move.l #$1553a2,$1c(a4) ; 0x1551F8 lea.l $34(a4),a0 ;
         * 0x1551FC move.l a0,$20(a4) ; 0x155200 clr.w $44(a4) ;
         * 0x155204 bra.w $15522a */
        wr32(m, a4 + 0x1Cu, 0x001553A2u);
        r->a[0] = a4 + 0x34u;
        wr32(m, a4 + 0x20u, a4 + 0x34u);
        wr16(m, a4 + 0x44u, 0u);
        goto L_15522A;
    }
    /* 0x155208 clr.l $68(a4) */
    wr32(m, a4 + 0x68u, 0u);
L_15520C:
    /* 0x15520C jsr $14f392.l */
    push_long(m, r, 0x155212u);
    s_14f392(m, r);
    /* 0x155212 bftst $5e(a4){1:1} ; 0x155218 beq.b $15522a */
    if ((rd16(m, a4 + 0x5Eu) & 0x4000u) == 0u)
        goto L_15522A;
    /* 0x15521A bftst $5e(a4){2:1} ; 0x155220 beq.w $15522a */
    if ((rd16(m, a4 + 0x5Eu) & 0x2000u) == 0u)
        goto L_15522A;
    /* 0x155224 jmp $3b96.l: clr.l (a4) ; rts */
    wr32(m, a4, 0u);
    r->a[7] = entry_sp + 4u;
    return rc;
L_15522A:
    /* 0x15522A jmp $3aa0.l: movea.l $14(a4),a0 ; jmp (a0) */
    {
        int rcs = s_jmp_slot(m, r, a4);
        if (rcs != 0)
            rc = rcs;
    }
    r->a[7] = entry_sp + 4u;                            /* the tail rts pops the caller's PC */
    return rc;
}
