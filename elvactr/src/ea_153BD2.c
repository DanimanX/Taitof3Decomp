/* ROM 0x153BD2: Follow the current floor, turn at its edges, and dispatch the object renderer. */
#include "ea_auto.h"

/* 0x0BDCCE–0x0BDD06: convert one horizontal coordinate to a strip index. */
static uint16_t strip_index(uint16_t coord, uint16_t origin, uint16_t limit)
{
    int16_t local = (int16_t)(coord - origin);
    if (local < 0)
        return 0;
    uint16_t index = (uint16_t)local >> 2;
    return index < limit ? index : (uint16_t)(limit - 1u);
}

/* 0x0BDCB6, 0x0BDD62–0x0BDD9A, 0x0BDE1E–0x0BDE7C */
static void find_floor(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    push_movem(m, r, 0x071Fu);
    uint16_t y = rd16(m, sp + 4u);
    uint16_t left = rd16(m, sp + 6u);
    uint16_t right = rd16(m, sp + 8u);
    int16_t best = 0x7FFF;
    uint32_t record = 0x0BD5AEu;

    uint16_t row = (uint16_t)((int16_t)(y - rd16(m, a5 + 0x99Au)) >> 1);
    if (row < rd16(m, a5 + 0x99Eu)) {
        uint16_t origin = rd16(m, a5 + 0x998u);
        uint16_t limit = rd16(m, a5 + 0x99Cu);
        uint16_t lo = strip_index(left, origin, limit);
        uint16_t hi = strip_index(right, origin, limit);
        uint32_t table = rd32(m, a5 + 0x988u);
        uint16_t first = rd16(m, table + (int16_t)lo * 2);
        uint16_t last = rd16(m, table + (int16_t)hi * 2);
        uint16_t count = (uint16_t)(last - first);
        uint16_t slot = (uint16_t)(-2 * ((int)first + 1));
        do {
            uint32_t entry = table + (int16_t)rd16(m, table + (int16_t)slot);
            while ((int16_t)y > (int16_t)rd16(m, entry))
                entry += 4u;
            int16_t height = (int16_t)rd16(m, entry);
            if (height < best) {
                best = height;
                record = entry + 2u + (int16_t)rd16(m, entry + 2u);
            }
            slot -= 2u;
        } while (count-- != 0);
    }

    int16_t objects = (int16_t)rd16(m, 0x41B818u);
    for (int i = 0; i <= objects; ++i) {
        uint32_t obj = rd32(m, 0x41B81Cu + (unsigned)i * 4u);
        for (uint32_t box = 0x24u; box <= 0x34u; box += 0x10u) {
            uint32_t candidate = obj + box;
            if (box == 0x24u && rd32(m, candidate) == 0)
                continue;
            int16_t height = (int16_t)rd16(m, candidate + 8u);
            if ((int16_t)right >= (int16_t)rd16(m, candidate)
                && (int16_t)left <= (int16_t)rd16(m, candidate + 2u)
                && best > height && (int16_t)y <= height) {
                best = height;
                record = candidate;
            }
        }
    }
    wr16(m, sp + 4u, (uint16_t)best);
    wr32(m, sp + 6u, record);
    r->a[7] = sp + 4u;
}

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
                r->a[7] += 4u;                          /* 0x0A680E / 0x0A6852 rts */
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

/* ROM 0x03706: derive the "volume" byte A5-0x7E18 from the master volume
 * A5-0x7F2A and the ramp state A5-0x7E1C/A5-0x7E1A. Saves D0. */
static void snd_vol(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);           /* 0x0370C */
    uint16_t vol = rd16(m, a5 - 0x7E1Au);

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x03710 tst.w ; beq */
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03716 */
        if ((int16_t)d0 < 0) {                     /* 0x0371A bge */
            int16_t t = (int16_t)(d0 * vol);       /* 0x0371C muls.w */
            d0 = (uint16_t)(((uint16_t)(t >> 8)) + vol); /* 0x03720 asr.w #8 ; add.w */
        } else {
            d0 = vol;                              /* 0x0373C */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x0020u);             /* 0x03728 */
        if ((int16_t)d0 > 0) {                     /* 0x0372C ble */
            int16_t t = (int16_t)(d0 * vol);
            d0 = (uint16_t)((uint16_t)(-(uint16_t)(t >> 8)) + vol); /* 0x03732 neg.w */
        } else {
            d0 = vol;
        }
    }
    wr8(m, a5 - 0x7E18u, (uint8_t)(d0 & 0x007Fu)); /* 0x03740/0x03744 */
}

/* One 0x2E8C command block: the first byte of the ROM's leading word is the
 * count, the rest is the payload; 0x2E8C copies count bytes into the DPRAM
 * ring at 0xC00000+D1. */
static void snd_blk(const f3mem_t *m, f3regs_t *r, uint32_t ret,
                          uint8_t count, const uint8_t *bytes)
{
    uint32_t a2 = r->a[5] - 0x7E2Cu;
    unsigned i;

    wr8(m, a2, count);                             /* move.w #$ccNN,(a2)+ */
    for (i = 0; i + 1u < (unsigned)count && i < 8u; i++)
        wr8(m, a2 + 1u + i, bytes[i]);
    push_long(m, r, ret);
    Ea_002E8C(m, r);
}

/* ROM 0x002F3A: queue sound id (the word argument at 4(SP)) into the 1 KiB
 * DPRAM ring at 0xC00000. The record table at A5-0x7EB4 gives the sound
 * record; its first byte selects one of five handlers at 0x2F84 (+0x0A,
 * +0xA0, +0xF6, +0x19A, +0x1B0), which push command blocks through 0x2E8C
 * and write the per-voice shadow bytes at A5-0x7EAC/A5-0x6152. The ring index
 * at 0xC00480 becomes the new index doubled. Returns -1 for a handler this
 * file does not have. */
static int snd_2F3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t id, off;
    int rc = 0;

    push_movem(m, r, 0x0707u);                     /* 0x002F3A d0-d2/a0-a2 */
    if (rd8(m, a5 - 0x7EB0u) != 0u)                /* 0x002F3E tst.b */
        goto restore;
    id = rd16(m, r->a[7] + 0x1Cu);                 /* 0x002F44 move.w 0x1c(a7),d0 */
    if ((int16_t)id < 0)                           /* 0x002F48 bmi */
        goto restore;
    if ((int16_t)id > (int16_t)rd16(m, 0x00008334u)) /* 0x002F4A cmp.w $8334.l */
        goto restore;
    {
        uint32_t a0, a1 = 0x00C00000u;             /* 0x002F54 lea.l $c00000.l,a1 */
        uint16_t d0;
        uint16_t d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x002F5A */

        a0 = rd32(m, rd32(m, a5 - 0x7EB4u)
                     + (uint32_t)((int32_t)(int16_t)id * 4)); /* 0x002F60/0x002F64 */
        d0 = (uint16_t)rd8(m, a0);                 /* 0x002F68 moveq/move.b (a0)+ */
        a0 += 1u;
        off = rd16(m, 0x00002F84u + (uint32_t)d0 * 2u); /* 0x002F6C */
        r->a[1] = a1;
        r->a[0] = a0;
        r->d[1] = set_word(r->d[1], d1);
        r->d[0] = set_word(r->d[0], off);

        switch (off) {
        case 0x000Au:                              /* 0x002F8E: voice on */
            d0 = (uint16_t)rd8(m, a0);
            if ((d0 & 0x0080u) == 0u) {            /* 0x002F92 bmi 0x2fd0 */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002F98 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x002FAAu, 3u, b);   /* 0x002F9C */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FAA */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FAE */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FB2 */
                snd_vol(m, r);               /* 0x002FB8 bsr $3706 */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x002FCEu, 4u, b);   /* 0x002FBC */
            } else {                               /* 0x002FD0: voice off */
                uint8_t b[4];
                const uint8_t snd = (uint8_t)rd8(m, a0);
                d0 &= 0x007Fu;                     /* 0x002FD0 andi.b #$7f */
                wr8(m, a5 - 0x7EACu + d0, snd);    /* 0x002FD8 */
                b[0] = 0x81u; b[1] = snd;
                snd_blk(m, r, 0x002FECu, 3u, b);   /* 0x002FDE */
                wr16(m, a5 - 0x7E1Cu, 0u);         /* 0x002FEC */
                wr16(m, a5 - 0x7E1Au, 0u);         /* 0x002FF0 */
                wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x002FF4 */
                snd_vol(m, r);               /* 0x002FFA */
                b[0] = 0x86u; b[1] = snd;
                b[2] = rd8(m, a5 - 0x7E18u);
                snd_blk(m, r, 0x003010u, 4u, b);   /* 0x002FFE */
                b[1] = (uint8_t)d0;                /* 0x003018 move.b d2,(a2)+ */
                snd_blk(m, r, 0x003022u, 4u, b);   /* 0x003010 */
            }
            break;
        case 0x00A0u:                              /* 0x003024: voice on, cmd 0x88 */
        {
            uint8_t b[4];
            const uint8_t snd = (uint8_t)rd8(m, a0);
            d0 = (uint16_t)(snd & 0x7Fu);          /* 0x003028 */
            wr8(m, a5 - 0x7EACu + d0, snd);        /* 0x003030 */
            b[0] = 0x81u; b[1] = snd;
            snd_blk(m, r, 0x003042u, 3u, b);       /* 0x003034 */
            wr16(m, a5 - 0x7E1Cu, 0u);             /* 0x003042 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x003046 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x00304A */
            snd_vol(m, r);                   /* 0x003050 */
            b[0] = 0x86u; b[1] = snd;
            b[2] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x003066u, 4u, b);       /* 0x003054 */
            b[0] = 0x88u; b[1] = snd; b[2] = rd8(m, a0 + 2u);
            snd_blk(m, r, 0x003078u, 4u, b);       /* 0x003066 */
            break;
        }
        case 0x00F6u:                              /* 0x00307A: note on */
        {
            uint8_t b[6];
            uint32_t tbl2, tbl1;
            d0 = (uint16_t)(rd8(m, a0) - 1u);      /* 0x00307C subi.w #1 */
            d0 = (uint16_t)(d0 << 3);              /* 0x003082 asl.w #3 */
            d0 = (d0 & 0xFF00u) | (uint8_t)(d0 + rd8(m, a0 + 2u)); /* 0x003084 */
            tbl2 = a5 - 0x6152u + (uint32_t)((int32_t)(int16_t)d0 * 2);
            tbl1 = a5 - 0x6171u + (int16_t)d0;
            if (rd16(m, tbl2) != 0u) {             /* 0x003094 tst.w */
                uint8_t v = rd8(m, tbl1);
                if (v != 0u) {                     /* 0x00309C beq */
                    b[0] = 0x8Fu; b[1] = rd8(m, a0);
                    b[2] = rd8(m, a0 + 2u); b[3] = v;
                    snd_blk(m, r, 0x0030B8u, 5u, b); /* 0x0030A4 */
                }
            }
            b[0] = 0x8Du; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 3u);
            b[4] = rd8(m, a0 + 4u);
            snd_blk(m, r, 0x0030D2u, 6u, b);   /* 0x0030B8 */
            wr16(m, a5 - 0x7E1Cu, 0xFFFFu);        /* 0x0030D2 */
            wr16(m, a5 - 0x7E1Au, 0u);             /* 0x0030D8 */
            wr8(m, a5 - 0x7E19u, rd8(m, a0 + 1u)); /* 0x0030DC */
            snd_vol(m, r);                   /* 0x0030E2 */
            b[0] = 0x8Eu; b[1] = rd8(m, a0);
            b[2] = rd8(m, a0 + 2u); b[3] = rd8(m, a0 + 5u);
            b[4] = rd8(m, a5 - 0x7E18u);
            snd_blk(m, r, 0x003100u, 6u, b);   /* 0x0030E6 */
            wr8(m, tbl1, rd8(m, a0 + 5u));         /* 0x003102 move.b $5(a0),(a2) */
            {
                int16_t v = (int16_t)(int8_t)rd8(m, a0 + 6u); /* 0x00310A ext.w */
                if (v == 0)                        /* 0x003112 bne / 0x003114 */
                    v = 1;
                if (v > 0)                         /* 0x003110 bmi */
                    v = (int16_t)(v * 0x003Cu);    /* 0x003116 muls.w #$3c */
                wr16(m, tbl2, (uint16_t)v);        /* 0x00311A */
            }
            break;
        }
        case 0x019Au:                              /* 0x00311E: raw byte stream */
        {
            uint16_t n = (uint16_t)rd8(m, a0);     /* 0x003120 move.b (a0)+,d0 */
            uint16_t d1v = d1;
            a0 += 1u;
            for (;;) {                             /* 0x003124..0x00312E dbra */
                wr8(m, a1 + d1v, rd8(m, a0));
                a0 += 1u;
                d1v = (uint16_t)((d1v + 1u) & 0x03FFu);
                n = (uint16_t)(n - 1u);
                if ((int16_t)n == -1)
                    break;
            }
            r->a[0] = a0;
            r->d[1] = set_word(r->d[1], d1v);
            break;
        }
        case 0x01B0u:                              /* 0x003134: bare rts */
            break;
        default:
            rc = -1;                               /* handler not decompiled */
            break;
        }

        /* 0x002F78 add.w d1,d1 ; move.w d1,$480(a1). The sound-side DPRAM is
         * 8 bits wide and drops A1, so this one word write also lands at
         * +0x482: the captured image holds the index twice. */
        {
            uint16_t v = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
            wr16(m, a1 + 0x480u, v);
            wr16(m, a1 + 0x482u, v);
        }
    }
restore:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x002F7E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[7] += 28u;                                /* the 24 saved + the word arg */
    return rc;
}

/* 0x0039C0: take a 0x3A-long object slot off the 0x60EE(A5) free list into A4
 * (D0 = it) and zero it, or return D0 = 0 when the list reached its end marker
 * 0x403090. Contains the 0x0039E0 fill loop it bsr's. */
static void S_0039C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0039C0 movea.l -$60ee(a5),a0 ; 0x0039C4 cmpa.l #$403090,a0 ; bcc.b $39dc */
    uint32_t a0 = rd32(m, a5 - 0x60EEu);
    r->a[0] = a0;
    if (a0 < 0x403090u) {
        /* 0x0039CC movea.l (a0),a4 ; 0x0039CE move.l a4,d0 ; 0x0039D0 clr.l (a0)+ */
        r->a[4] = rd32(m, a0);
        r->d[0] = r->a[4];
        wr32(m, a0, 0u);
        /* 0x0039D2 move.l a0,-$60ee(a5) */
        wr32(m, a5 - 0x60EEu, a0 + 4u);
        /* 0x0039D6 bsr.w $39e0: movea.l a4,a0 ; move.w #$39,d2 ; moveq #$0,d1 ;
         * move.l d1,(a0)+ ; dbra d2 (0x3A longs), then the rts of 0x39DE. */
        r->d[1] = 0u;
        r->d[2] = set_word(r->d[2], 0x0039u);
        {
            uint32_t p = r->a[4];
            for (int i = 0; i <= 0x39; i++) {
                wr32(m, p, r->d[1]);
                p += 4u;
            }
            r->a[0] = p;
        }
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 1u)); /* dbra ends on -1 */
        /* 0x0039DA bra.b $39de */
    } else {
        r->d[0] = 0u;                                       /* 0x0039DC moveq #$0,d0 */
    }
    r->a[7] += 4u;                                          /* 0x0039DE rts */
}

/* 0x0A68FE: take a sub-record off the 0xAE8(A5) free list into $4(A4) and
 * initialise it; D0 = the record, or 0 when the list reached 0x407518. */
static void S_A68FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0A68FE movea.l -$ae8(a5),a0 ; 0x0A6902 cmpa.l #$407518,a0 ; bcc.b $a6936 */
    uint32_t a0 = rd32(m, a5 - 0xAE8u);
    r->a[0] = a0;
    if (a0 < 0x407518u) {
        uint32_t a1 = rd32(m, a0);                          /* 0x0A690A movea.l (a0),a1 */
        r->a[1] = a1;
        r->d[0] = a1;                                       /* 0x0A690C move.l a1,d0 */
        wr32(m, a0, 0u);                                    /* 0x0A690E clr.l (a0)+ */
        wr32(m, a5 - 0xAE8u, a0 + 4u);                      /* 0x0A6910 */
        wr32(m, r->a[4] + 4u, a1);                          /* 0x0A6914 move.l a1,$4(a4) */
        wr16(m, a1, 0u);                                    /* 0x0A6918 clr.w (a1) */
        wr16(m, a1 + 0x08u, 0u);                            /* 0x0A691A clr.w $8(a1) */
        wr16(m, a1 + 0x04u, 0u);                            /* 0x0A691E clr.w $4(a1) */
        wr16(m, a1 + 0x0Cu, 0u);                            /* 0x0A6922 clr.w $c(a1) */
        wr16(m, a1 + 0x10u, 0u);                            /* 0x0A6926 clr.w $10(a1) */
        wr8(m, a1 + 0x12u, 0xFFu);                          /* 0x0A692A move.b #$ff,$12(a1) */
        wr8(m, a1 + 0x13u, 0u);                             /* 0x0A6930 clr.b $13(a1) */
    } else {
        r->d[0] = 0u;                                       /* 0x0A6936 moveq #$0,d0 */
    }
    r->a[7] += 4u;                                          /* 0x0A6938 rts */
}

/* 0x0A6954: hand the sub-record at $4(A4) back to the 0xAE8(A5) free list. */
static void S_A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0A6954 move.l $4(a4),d0 ; beq.b $a6974 */
    uint32_t d0 = rd32(m, r->a[4] + 4u);
    if (d0 != 0u) {
        uint32_t a1 = d0;                                   /* 0x0A695A movea.l d0,a1 */
        uint32_t a0 = rd32(m, a5 - 0xAE8u);                 /* 0x0A695C */
        r->a[1] = a1;
        wr32(m, a0 - 4u, a1);                               /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a5 - 0xAE8u, a0 - 4u);                      /* 0x0A6962 */
        r->a[0] = a0 - 4u;
        wr8(m, a1 + 0x13u, 0u);                             /* 0x0A6966 move.b #$0,$13(a1) */
        wr32(m, r->a[4] + 4u, 0u);                          /* 0x0A696C move.l #$0,$4(a4) */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                          /* 0x0A6974 rts */
}

/* 0x0039F0: unlink the object in A4 from the -$60E2(A5) list, hand its
 * sub-record back and push the slot onto the -$60EE(A5) free list. */
static void S_0039F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t d0, a0;

    /* 0x0039F0 movem.l d1,-(a7) */
    push_long(m, r, r->d[1]);
    /* 0x0039F4 move.l $34(a4),d0 ; bne.b $3a0a */
    d0 = rd32(m, a4 + 0x34u);
    r->d[0] = d0;
    if (d0 == 0u) {
        /* 0x0039FA move.l $38(a4),d0 ; 0x0039FE move.l d0,-$60e6(a5) ; bne.b $3a12 */
        d0 = rd32(m, a4 + 0x38u);
        r->d[0] = d0;
        wr32(m, a5 - 0x60E6u, d0);
        if (d0 == 0u)
            wr32(m, a5 - 0x60E2u, 0u);                      /* 0x003A04 clr.l -$60e2(a5) */
    } else {
        /* 0x003A0A movea.l d0,a0 ; 0x003A0C move.l $38(a4),$38(a0) */
        a0 = d0;
        r->a[0] = a0;
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));
    }
    /* 0x003A12 move.l $38(a4),d0 ; beq.b $3a22 */
    d0 = rd32(m, a4 + 0x38u);
    r->d[0] = d0;
    if (d0 != 0u) {
        /* 0x003A18 movea.l d0,a0 ; 0x003A1A move.l $34(a4),$34(a0) */
        a0 = d0;
        r->a[0] = a0;
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));
    } else {
        /* 0x003A22 move.l $34(a4),-$60e2(a5) */
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u));
    }
    /* 0x003A28 movea.l -$60ee(a5),a0 ; 0x003A2C move.l a4,-(a0) ; 0x003A2E move.l a0,-$60ee(a5) */
    a0 = rd32(m, a5 - 0x60EEu);
    wr32(m, a0 - 4u, a4);
    wr32(m, a5 - 0x60EEu, a0 - 4u);
    r->a[0] = a0 - 4u;
    /* 0x003A32 tst.l $4(a4) ; beq.w $3a40 */
    if (rd32(m, a4 + 0x04u) != 0u) {
        push_long(m, r, 0x3A40u);                           /* 0x003A3A jsr $a6954.l */
        S_A6954(m, r);
    }
    /* 0x003A40 subq.w #$1,-$60f0(a5) */
    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u));
    /* 0x003A44 movem.l (a7)+,d1 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x003A48 rts */
}

static int S_14F41E(const f3mem_t *m, f3regs_t *r);

/* 0x15073C: drop the callback record pointed at by $d6(A4). */
static void S_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    /* 0x15073C movem.l d0-d2/a0-a1,-(a7): stores A1,A0,D2,D1,D0 */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x150740 tst.l $d6(a4) ; beq.w $15074e */
    if (rd32(m, a4 + 0xD6u) != 0u) {
        /* 0x150748 movea.l $d6(a4),a0 ; 0x15074C clr.l (a0) */
        r->a[0] = rd32(m, a4 + 0xD6u);
        wr32(m, r->a[0], 0u);
    }
    /* 0x15074E movem.l (a7)+,d0-d2/a0-a1 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x150752 rts */
}

/* 0x14FA3C: walk the child chain of $38(A4) and tick each child that has a
 * live script (bit 14 of $5E) and an entry; also releases the $40(A4) hook. */
static int S_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc = 0;
    uint32_t a0;

    /* 0x14FA3C tst.l $40(a4) ; beq.w $14fa4a */
    if (rd32(m, a4 + 0x40u) != 0u) {
        push_long(m, r, 0x14FA48u);                         /* 0x14FA44 jsr $15073c(pc) */
        S_15073C(m, r);
    }
    a0 = rd32(m, a4 + 0x38u);
    for (;;) {
        /* 0x14FA4A / 0x14FA7E */
        r->a[0] = a0;
        if (a0 == 0u)
            break;
        /* 0x14FA54 cmpa.l $3c(a0),a4 ; bne.w $14fa84 */
        if (rd32(m, a0 + 0x3Cu) != a4)
            break;
        /* 0x14FA5C tst.l (a0) ; beq.w $14fa84 */
        if (rd32(m, a0) == 0u)
            break;
        /* 0x14FA62 bftst $5e(a0){14:1} ; beq.w $14fa84 */
        if ((rd16(m, a0 + 0x5Eu) & 0x0002u) == 0u)
            break;
        /* 0x14FA6C movem.l d0/a0-a1,-(a7): stores A1,A0,D0 ; 0x14FA70 move.l a0,-(a7) */
        push_long(m, r, r->a[1]);
        push_long(m, r, r->a[0]);
        push_long(m, r, r->d[0]);
        push_long(m, r, a0);
        push_long(m, r, 0x14FA76u);                         /* 0x14FA72 jsr $14f41e(pc) */
        {
            int rcs = S_14F41E(m, r);
            if (rcs != 0)
                rc = rcs;
        }
        r->a[7] += 4u;                                      /* 0x14FA76 lea.l $4(a7),a7 */
        /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        a0 = rd32(m, a0 + 0x38u);                    /* 0x14FA7E */
    }
    /* 0x14FA84 rts */
    r->a[7] += 4u;
    return rc;
}

/* 0x14F41E: call 0x14FA3C on the object passed on the stack, then retire it
 * (0x3B96 clears its long, 0x39F0 unlinks and frees it). */
static int S_14F41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    int rc = 0;
    /* 0x14F41E link.w a6,#$0 ; 0x14F422 move.l a4,-(a7) */
    push_long(m, r, a6);
    r->a[6] = r->a[7];
    push_long(m, r, r->a[4]);
    /* 0x14F424 movea.l $8(a6),a4 */
    r->a[4] = rd32(m, r->a[6] + 0x08u);
    /* 0x14F428 jsr $14fa3c(pc) */
    push_long(m, r, 0x14F42Eu);
    {
        int rcs = S_14FA3C(m, r);
        if (rcs != 0)
            rc = rcs;
    }
    /* 0x14F42E jsr $3b96.l */
    push_long(m, r, 0x14F434u);
    (void)Ea_003B96(m, r);
    /* 0x14F434 jsr $39f0.l */
    push_long(m, r, 0x14F43Au);
    S_0039F0(m, r);
    /* 0x14F43A movea.l (a7)+,a4 */
    r->a[4] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    /* 0x14F43C unlk a6 */
    r->a[7] = r->a[6];
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x14F43E rts */
    return rc;
}

/* 0x15DA7C / 0x15DA8A: initialize the impact effect and arm its script. */
static void init_impact(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    int flipped = r->a[1] == 0x15DA7Cu;
    if (flipped)
        wr8(m, obj + 0xADu, rd8(m, obj + 0xADu) ^ 1u);
    wr16(m, obj + 0x52u, flipped ? (uint16_t)-8 : 8u);
    wr16(m, obj + 0x54u, 8u);
    wr32(m, obj + 0x1Cu, 0x15DACEu);
    r->a[0] = obj + 0x34u;
    wr32(m, obj + 0x20u, r->a[0]);
    wr16(m, obj + 0x44u, 0);
    push_long(m, r, 0x15DAB0u);
    S_A6954(m, r);
    wr32(m, obj + 4u, 0);
    wr16(m, obj + 0x4Eu, 1);
    wr16(m, obj + 0x5Eu, 0);
    wr16(m, obj + 0x56u, 0);
    wr32(m, obj + 0x0Cu, 0x003A9Au);                  /* 0x003A4A */
    wr32(m, obj + 0x10u, 0x003AA0u);
    wr32(m, obj + 0x14u, 0x003AA6u);
    wr32(m, obj + 0x18u, 0x003AACu);
    r->a[0] = obj + 0x34u;
    wr32(m, obj + 0x20u, r->a[0]);
    r->a[6] = 0x003A7Au;
    wr32(m, obj, r->a[6]);
    r->a[7] += 4u;
}

/* 0x00393C: create one object with the staged spawn record (-$60C0/-$60C6/
 * -$60C4/-$60C2 at A5) and dispatch the per-type initialiser picked from the
 * 0xA6352 pointer table by (id-1)&0xFF. The staged record is written by the
 * caller right before each call. */
static void spawn_impact(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d1;

    /* 0x00393C movem.l d1-d2/a0-a2/a4,-(a7): stores A4,A2,A1,A0,D2,D1 */
    push_long(m, r, r->a[4]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    /* 0x003940 bsr.w $39c0 ; 0x003944 movem.l d0,-(a7) */
    push_long(m, r, 0x3944u);
    S_0039C0(m, r);
    push_long(m, r, r->d[0]);
    /* 0x003948 tst.l d0 ; beq.b $39b6 */
    if (r->d[0] != 0u) {
        /* 0x00394C jsr $a68fe.l ; 0x003952 tst.l d0 ; beq.b $39b6 */
        push_long(m, r, 0x3952u);
        S_A68FE(m, r);
        if (r->d[0] != 0u) {
            uint32_t a4 = r->a[4];
            /* 0x003956 addq.w #$1,-$60f0(a5) */
            wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u));
            /* 0x00395A move.l #$0,$38(a4) */
            wr32(m, a4 + 0x38u, 0u);
            /* 0x003962 move.l -$60e2(a5),d1 ; bne.b $396c */
            d1 = rd32(m, a5 - 0x60E2u);
            if (d1 == 0u)
                wr32(m, a5 - 0x60E6u, a4);                 /* 0x003968 */
            /* 0x00396C move.l a4,-$60e2(a5) ; 0x003970 move.l d1,$34(a4) ; beq.b $397c */
            wr32(m, a5 - 0x60E2u, a4);
            wr32(m, a4 + 0x34u, d1);
            if (d1 != 0u)                                   /* 0x003974 */
                wr32(m, d1 + 0x38u, a4);                    /* 0x003976 movea.l d1,a0 ; move.l a4,$38(a0) */
            /* 0x00397C move.w -$60c0(a5),$5c(a4) */
            wr16(m, a4 + 0x5Cu, rd16(m, a5 - 0x60C0u));
            /* 0x003982 move.w $1bac(a5),$d2(a4) */
            wr16(m, a4 + 0xD2u, rd16(m, a5 + 0x1BACu));
            /* 0x003988 move.w -$60c6(a5),$46(a4) */
            wr16(m, a4 + 0x46u, rd16(m, a5 - 0x60C6u));
            /* 0x00398E move.w -$60c4(a5),$4a(a4) */
            wr16(m, a4 + 0x4Au, rd16(m, a5 - 0x60C4u));
            /* 0x003994 move.w -$60c2(a5),d1 ; 0x003998 move.w d1,$5a(a4) */
            r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x60C2u));
            wr16(m, a4 + 0x5Au, (uint16_t)r->d[1]);
            /* 0x00399C subq.w #$1,d1 ; 0x00399E andi.w #$ff,d1 */
            r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));
            r->d[1] = set_word(r->d[1], (uint16_t)(word_of(r->d[1]) & 0x00FFu));
            /* 0x0039A2 lea.l $a6352.l,a0 ; 0x0039A8 movea.l (a0,d1.w*4),a1 */
            r->a[0] = 0xA6352u;
            r->a[1] = rd32(m, 0xA6352u + (uint32_t)(int32_t)(int16_t)word_of(r->d[1]) * 4u);
            /* 0x0039AC movem.l d0,-(a7) ; 0x0039B0 jsr (a1) ; 0x0039B2 movem.l (a7)+,d0 */
            push_long(m, r, r->d[0]);
            push_long(m, r, 0x0039B2u);
            init_impact(m, r);
            r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
        }
    }
    /* 0x0039B6 movem.l (a7)+,d0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x0039BA movem.l (a7)+,d1-d2/a0-a2/a4 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[4] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[7] += 4u;                                          /* 0x0039BE rts */
}

/* 0x0BD546: probe the solid bitmap and the live object boxes. */
static int probe_solid(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t x = (uint16_t)r->d[0], y = (uint16_t)r->d[1];
    push_word(m, r, y);
    push_word(m, r, x);
    push_long(m, r, 0x0BD54Cu);
    uint16_t col = (uint16_t)((int16_t)(x - rd16(m, a5 + 0x998u)) >> 2);
    uint16_t row = (uint16_t)((int16_t)(y - rd16(m, a5 + 0x99Au)) >> 1);
    r->d[0] = (uint32_t)(int32_t)(int16_t)x;
    r->d[1] = (uint32_t)(int32_t)(int16_t)y;
    r->a[7] = sp;
    if (col < rd16(m, a5 + 0x99Cu) && row < rd16(m, a5 + 0x99Eu)) {
        uint32_t table = rd32(m, a5 + 0x994u);
        r->a[0] = table + (int16_t)rd16(m, table + row * 2u);
        if (rd8(m, r->a[0] + col / 8u) & (0x80u >> (col & 7u))) {
            r->a[7] += 4u;
            return 1;
        }
    }
    int16_t count = (int16_t)rd16(m, 0x41B818u);
    r->d[0] = 0;
    if (count >= 0)
        push_movem(m, r, 0x0204u);
    for (int i = 0; i <= count; ++i) {
        r->a[0] = rd32(m, 0x41B81Cu + (unsigned)i * 4u);
        if (inside_bounds(m, r->a[0] + 0x34u, x)
            && inside_bounds(m, r->a[0] + 0x3Cu, y)) {
            r->d[0] = 1;
            break;
        }
        if (rd32(m, r->a[0] + 0x24u) && inside_bounds(m, r->a[0] + 0x24u, x)
            && inside_bounds(m, r->a[0] + 0x2Cu, y)) {
            r->d[0] = 2;
            break;
        }
    }
    r->a[7] = sp + 4u;
    return r->d[0] != 0;
}

/* 0x150302: check for an embedded object when its sprite reaches a surface. */
static int is_embedded(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t x = rd16(m, obj + 0x46u), y = rd16(m, obj + 0x4Au);
    r->d[1] = set_word(r->d[1], y);
    r->d[0] = set_word(r->d[0], x);
    push_long(m, r, 0x150310u);
    Ea_0BD8CE(m, r);
    uint16_t top = (uint16_t)(y + rd16(m, obj + 0x54u) + rd16(m, obj + 0x74u));
    r->d[2] = set_word(r->d[2], top);
    int hit = 0;
    if ((int16_t)top <= (int16_t)r->d[0]) {
        r->d[1] = set_word(r->d[1], y);
        r->d[0] = set_word(r->d[0], x);
        push_long(m, r, 0x150330u);
        hit = probe_solid(m, r);
    }
    r->d[0] = hit ? UINT32_MAX : 0;
    r->a[7] += 4u;
    return hit;
}

/* 0x0BDE8C: read one packed tile-attribute nibble. */
static void tile_attribute(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t y = (uint16_t)((int16_t)(r->d[1] - rd16(m, a5 + 0x9A6u)) >> 3);
    r->d[1] = set_word(r->d[1], y);
    uint16_t x = (uint16_t)((int16_t)(r->d[0] - rd16(m, a5 + 0x9A4u)) >> 3);
    r->d[0] = 0;
    if (y < rd16(m, a5 + 0x9AAu) && x < rd16(m, a5 + 0x9A8u)) {
        r->a[0] = rd32(m, rd32(m, a5 + 0x9A0u) + (int16_t)y * 4);
        uint8_t data = rd8(m, r->a[0] + (x >> 1));
        r->d[0] = (data >> ((x & 1u) ? 0 : 4)) & 0xFu;
    }
    r->a[7] += 4u;
}

static void change_script(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    wr32(m, obj + 0x1Cu, 0x153A10u);
    r->a[0] = obj + 0x34u;
    wr32(m, obj + 0x20u, r->a[0]);
    wr16(m, obj + 0x44u, 0);
}

/* 0x153E6C / 0x153EC0: queue a material-dependent impact sound. */
static int impact_sound(const f3mem_t *m, f3regs_t *r, int spark)
{
    uint32_t sp = r->a[7], obj = r->a[4];
    push_movem(m, r, 0x0103u);
    push_long(m, r, spark ? 0x153E76u : 0x153ECAu);
    s_150b26(m, r);
    int rc = 0;
    if (r->d[0] == 0u) {
        r->d[1] = set_word(r->d[1], rd16(m, obj + 0x4Au));
        r->d[0] = set_word(r->d[0], rd16(m, obj + 0x46u));
        push_long(m, r, spark ? 0x153E88u : 0x153EDCu);
        tile_attribute(m, r);
        uint32_t table = spark ? 0x153EA6u : 0x153EFAu;
        uint16_t sound = (uint16_t)((spark ? 3u : 0x14u) + rd16(m, table + r->d[0] * 2u));
        r->d[0] = set_word(r->d[0], rd16(m, table + r->d[0] * 2u));
        r->d[1] = set_word(r->d[1], sound);
        r->a[0] = table;
        push_word(m, r, sound);
        push_long(m, r, spark ? 0x153EA0u : 0x153EF4u);
        rc = snd_2F3A(m, r);
    }
    r->d[0] = rd32(m, sp - 12u);
    r->d[1] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp;
    return rc;
}

/* 0x153D7A: process contact flags and render the crawling object. */
static int render_crawler(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    r->d[0] = rd32(m, obj + 0x64u);
    if ((int32_t)r->d[0] >= (int32_t)rd32(m, 0x153FAAu)
        && (int32_t)r->d[0] <= (int32_t)rd32(m, 0x153FAEu))
        wr16(m, obj + 0x56u, 0);
    push_long(m, r, 0x153D94u);
    int embedded = is_embedded(m, r);
    int retire = 0;

    if (embedded) {
        /* 0x153D98 */
        wr16(m, obj + 0x56u, 0);
        change_script(m, r);
    } else {
        /* 0x153DB6 */
        uint32_t hit = rd32(m, obj + 4u);
        if (rd16(m, obj + 0x96u) != 0) {
            r->a[0] = hit;
            if (hit != 0u && rd16(m, hit + 0x10u) != 0) {
                if (rd8(m, hit + 0x10u) & 0x50u) {
                    change_script(m, r);
                    wr16(m, obj + 0x56u, 0);
                    r->d[0] = 1;
                    retire = 1;
                } else {
                    wr16(m, obj + 0x56u, (uint16_t)(rd16(m, obj + 0x56u) - 1u));
                    r->d[0] = 0;
                }
            }
        }
        if (!retire) {
            r->a[0] = hit;
            if (rd16(m, hit + 0x10u) != 0) {
                /* 0x153E18–0x153F12 */
                uint8_t flags = rd8(m, hit + 0x10u);
                int spark = !(rd8(m, hit + 0x11u) & 1u) && (flags & 0x80u);
                if (spark) {
                    uint16_t y = rd16(m, hit + 0x16u);
                    r->d[0] = set_word(r->d[0], y);
                    wr16(m, a5 - 0x60C6u, rd16(m, hit + 0x14u));
                    wr16(m, a5 - 0x60C4u, y);
                    wr16(m, a5 - 0x60C2u, flags & 2u ? 0x159u : 0x15Au);
                    push_long(m, r, flags & 2u ? 0x153E54u : 0x153E6Cu);
                    spawn_impact(m, r);
                }
                if (impact_sound(m, r, spark) < 0)
                    return -1;
                wr16(m, hit + 0x10u, 0);
                wr16(m, obj + 0x96u, 0);
                uint32_t impulse = rd16(m, obj + 0xBAu) ? -0x500u : 0x500u;
                wr32(m, obj + 0x64u, rd32(m, obj + 0x64u) + impulse);
            }
        }
    }

    /* 0x153F38 */
    if (retire || (int16_t)rd16(m, obj + 0x56u) <= 0) {
        wr32(m, obj + 0x64u, 0);
        change_script(m, r);
        push_long(m, r, 0x153F62u);
        S_A6954(m, r);
        wr32(m, obj + 4u, 0);
    }

    /* 0x153F6A–0x153FA4 */
    r->a[2] = a5 + 0x3794u;
    wr16(m, r->a[2] + 1u, (uint16_t)~rd16(m, obj + 0xBAu));
    r->d[0] = set_word(r->d[0], rd16(m, obj + 0x46u));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, obj + 0x4Au) - 2u));
    r->d[4] = set_word(r->d[4], rd16(m, obj + 0xCCu));
    push_long(m, r, 0x153F8Eu);
    s_a66ec(m, r);
    r->a[0] = rd32(m, obj + 4u);
    if (r->a[0] != 0)
        wr16(m, r->a[0] + 0x10u, 0);

    push_long(m, r, 0x153FA4u);                        /* 0x14F316 */
    push_long(m, r, 0x14F31Au);
    s_14f392(m, r);
    if ((rd16(m, obj + 0x5Eu) & 0x6000u) == 0x6000u) {
        push_long(m, r, 0x14F330u);
        S_14FA3C(m, r);
        wr32(m, obj + 0x0Cu, 0x003B96u);
        r->a[0] = obj + 0x34u;
        wr32(m, obj + 0x20u, r->a[0]);
        wr16(m, obj + 0x44u, 1);
    }
    r->a[7] += 4u;
    return Ea_003AAC(m, r);
}

/* 0x003AA0/0x003AA6: tail-dispatch via the object's two handler slots. */
static int dispatch_renderer(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[4] + 0x14u);
    if (r->a[0] == 0x003AA6u)
        r->a[0] = rd32(m, r->a[4] + 0x18u);
    switch (r->a[0]) {
    case 0x153D7Au: return render_crawler(m, r);
    case 0x003AACu: return Ea_003AAC(m, r);
    case 0x003B96u: return Ea_003B96(m, r);
    default: return -1;
    }
}

int Ea_153BD2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    uint16_t floor = rd16(m, obj + 0xBCu);
    r->d[0] = set_word(r->d[0], floor);                  /* 0x153BD2 */

    if ((int16_t)floor <= (int16_t)rd16(m, obj + 0x4Au)) {
        /* 0x153BDE–0x153C14 / 0x153CB4 */
        if ((int16_t)rd16(m, obj + 0x68u) >= 3) {
            wr32(m, obj + 0x1Cu, 0x1539B2u);
            r->a[0] = obj + 0x34u;
            wr32(m, obj + 0x20u, r->a[0]);
            wr16(m, obj + 0x44u, 0);
        }
        wr32(m, obj + 0x68u, 0);
        int reverse = rd16(m, obj + 0xBAu) != 0;
        if (rd16(m, obj + (reverse ? 0xC4u : 0xC2u)) != 0) {
            /* 0x153C18–0x153C48 / 0x153CC0–0x153CF0 */
            uint16_t x = rd16(m, obj + 0x46u);
            uint16_t y = rd16(m, obj + 0x4Au);
            r->d[0] = set_word(r->d[0], (uint16_t)(x - 12u));
            r->d[1] = set_word(r->d[1], (uint16_t)(x + 12u));
            r->d[2] = set_word(r->d[2], (uint16_t)(y - 8u));
            push_word(m, r, (uint16_t)r->d[1]);
            push_word(m, r, (uint16_t)r->d[0]);
            push_word(m, r, (uint16_t)r->d[2]);
            push_long(m, r, reverse ? 0x153C38u : 0x153CE0u);
            find_floor(m, r);
            floor = rd16(m, r->a[7]);
            r->d[3] = set_word(r->d[3], floor);
            r->a[0] = rd32(m, r->a[7] + 2u);
            r->a[7] += 6u;
            int16_t delta = (int16_t)(y - floor);
            if (delta < 0)
                delta = (int16_t)-delta;
            r->d[2] = set_word(r->d[2], (uint16_t)delta);

            uint32_t edge_offset = reverse ? 0xC0u : 0xBEu;
            if (delta >= (int16_t)rd16(m, 0x153D76u)
                && delta <= (int16_t)rd16(m, 0x153D78u)) {
                /* 0x153C52–0x153C88 / 0x153CFA–0x153D30 */
                wr16(m, obj + 0x4Au, floor);
                wr16(m, obj + 0xBCu, floor);
                for (unsigned off = 0; off < 8u; off += 2u)
                    wr16(m, obj + 0xBEu + off, rd16(m, r->a[0] + off));
                uint32_t velocity = rd32(m, obj + 0x64u);
                uint32_t position = rd32(m, obj + 0x46u) + velocity;
                wr32(m, obj + 0x46u, position);
                int16_t moved_x = (int16_t)(position >> 16);
                int16_t edge = (int16_t)rd16(m, obj + edge_offset);
                r->d[0] = set_word(velocity, (uint16_t)moved_x);
                if (reverse ? moved_x >= edge : moved_x <= edge) {
                    r->d[0] = velocity;
                    wr32(m, obj + 0x46u, position - velocity);
                }
            } else {
                /* 0x153C90–0x153CAA / 0x153D36–0x153D50 */
                uint16_t edge = (uint16_t)(rd16(m, obj + edge_offset) + (reverse ? -8 : 8));
                r->d[0] = set_word(r->d[0], edge);
                if (reverse ? (int16_t)edge <= (int16_t)x : (int16_t)edge >= (int16_t)x) {
                    wr32(m, obj + 0x64u, 0u - rd32(m, obj + 0x64u));
                    wr16(m, obj + 0xBAu, (uint16_t)~rd16(m, obj + 0xBAu));
                    wr8(m, obj + 0xADu, rd8(m, obj + 0xADu) ^ 1u);
                }
            }
        }
    }

    /* 0x153D56–0x153D70 */
    uint32_t acceleration = rd16(m, obj + 0xBAu) != 0 ? -0x70u : 0x70u;
    wr32(m, obj + 0x64u, rd32(m, obj + 0x64u) + acceleration);
    return dispatch_renderer(m, r);
}
