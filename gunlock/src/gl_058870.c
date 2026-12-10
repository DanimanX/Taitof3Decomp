/* ROM 0x058870: per-frame tick of an entity's timed state at A4: decrements the
 * word at A4+$260; on expiry it clears the state byte, spawns a puff/object via
 * 0x3BBA and sets a status byte, otherwise every 8th frame it looks up a
 * dx/dy pair from a table and queues a motion event through 0x3A60. */
#include "gl_auto.h"

static int sub_3A3B8(const f3mem_t *m, f3regs_t *r);
static int sub_3A606(const f3mem_t *m, f3regs_t *r);
static int sub_3BBAA(const f3mem_t *m, f3regs_t *r);

int Gl_058870(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t orig, res;
    uint8_t cf, zf;

    /* 058870: tst.b $262(a4) */
    if (rd8(m, a4 + 0x262u) == 0u) {
        /* 058874: beq.w $588fe -> rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 058878: subq.w #$1, $260(a4) */
    orig = rd16(m, a4 + 0x260u);
    res  = (uint16_t)(orig - 1u);
    wr16(m, a4 + 0x260u, res);
    cf = (orig == 0u) ? 1u : 0u;   /* borrow out of the word */
    zf = (res  == 0u) ? 1u : 0u;

    /* 05887C: bhi.b $5889e  (C==0 && Z==0, i.e. res > 0 unsigned) */
    if (cf == 0u && zf == 0u)
        goto path_b;

    /* 05887E: sf.b $262(a4)  (set-if-false: 1 when Z==0, else 0) */
    wr8(m, a4 + 0x262u, zf ? 0u : 1u);

    /* 058882: lea.l $59172(pc), a0   (PC = 0x058886) */
    r->a[0] = 0x058886u + 0x59172u;

    /* 058886: moveq #$1, d0 */
    r->d[0] = 1u;

    /* 058888: jsr $3bbaa.l */
    push_long(m, r, 0x05888Eu);
    {
        int zret = sub_3BBAA(m, r);      /* 1 == 68k Z flag set */
        /* 05888E: bne.b $58896  (Z==0 -> skip the error store) */
        if (zret == 0)
            goto skip_err;
        /* 058890: move.w #$ffff, -$5ce4(a5) */
        wr16(m, a5 - 0x5CE4u, 0xFFFFu);
    }
skip_err:
    /* 058896: move.b #$2, $c4(a4) */
    wr8(m, a4 + 0xC4u, 2u);

    /* 05889C: rts */
    r->a[7] = sp + 4u;
    return 0;

path_b:
    /* 05889E: move.w $260(a4), d0 */
    r->d[0] = rd16(m, a4 + 0x260u);

    /* 0588A2: move.w d0, d2 */
    r->d[2] = r->d[0] & 0xFFFFu;

    /* 0588A4: andi.w #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x0007u);

    /* 0588A8: bne.b $588fe  (D0.w != 0 -> rts) */
    if ((r->d[0] & 0xFFFFu) != 0u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0588AA: asr.w #$3, d2 */
    {
        int16_t w = (int16_t)(r->d[2] & 0xFFFFu);
        w = (int16_t)(w >> 3);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | ((uint32_t)w & 0xFFFFu);
    }

    /* 0588AC: andi.w #$7, d2 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (r->d[2] & 0x0007u);

    /* 0588B0: move.w $58908(pc, d2.w), d0   (PC = 0x0588B4, scale 2) */
    {
        uint32_t idx  = r->d[2] & 0xFFFFu;
        uint32_t addr = 0x0588B4u + 0x58908u + idx * 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, addr);
    }

    /* 0588B6: move.w $58910(pc, d2.w), d1   (PC = 0x0588BA, scale 2) */
    {
        uint32_t idx  = r->d[2] & 0xFFFFu;
        uint32_t addr = 0x0588BAu + 0x58910u + idx * 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, addr);
    }

    /* 0588BC: ext.l d0 */
    {
        int16_t w = (int16_t)(r->d[0] & 0xFFFFu);
        r->d[0] = (uint32_t)(int32_t)w;
    }

    /* 0588BE: ext.l d1 */
    {
        int16_t w = (int16_t)(r->d[1] & 0xFFFFu);
        r->d[1] = (uint32_t)(int32_t)w;
    }

    /* 0588C0: add.l $8(a4), d0 */
    r->d[0] += rd32(m, a4 + 0x08u);

    /* 0588C4: add.l $c(a4), d1 */
    r->d[1] += rd32(m, a4 + 0x0Cu);

    /* 0588C8: move.l $10(a4), d2 */
    r->d[2] = rd32(m, a4 + 0x10u);

    /* 0588CC: subi.l #$2000, d2 */
    r->d[2] -= 0x2000u;

    /* 0588D2: move.w #$1b, d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x1Bu;

    /* 0588D6: moveq #$0, d4 */
    r->d[4] = 0u;

    /* 0588D8: move.w $46(a4), d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);

    /* 0588DC: swap d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);

    /* 0588DE: jsr $3a606.l */
    push_long(m, r, 0x0588E4u);
    sub_3A606(m, r);

    /* 0588E4: beq.b $58900  (Z==1 => A1==0 => no slot available) */
    if (r->a[1] == 0u) {
        /* 058900: move.w #$ffff, -$5ce4(a5) */
        wr16(m, a5 - 0x5CE4u, 0xFFFFu);
        /* 058906: rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0588E6: move.l $18(a4), d0 */
    r->d[0] = rd32(m, a4 + 0x18u);

    /* 0588EA: move.l $1c(a4), d1 */
    r->d[1] = rd32(m, a4 + 0x1Cu);

    /* 0588EE: move.l d0, $18(a1) */
    wr32(m, r->a[1] + 0x18u, r->d[0]);

    /* 0588F2: move.l d1, $1c(a1) */
    wr32(m, r->a[1] + 0x1Cu, r->d[1]);

    /* 0588F6: move.l #$ffffff40, $20(a1) */
    wr32(m, r->a[1] + 0x20u, 0xFFFFFF40u);

    /* 0588FE: rts */
    r->a[7] = sp + 4u;
    return 0;
}

/* ---- 0x03A606: allocate a motion/event slot (0x80-byte stride) ----
 * Returns with A1 = slot pointer (Z=0) or A1 = 0 (Z=1) when full. */
static int sub_3A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5     = r->a[5];
    uint32_t a1;
    int found = 0;
    uint16_t w;

    /* 03A606: move.l d7, -(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);

    /* 03A608: not.b $620d(a5) */
    {
        uint8_t v = (uint8_t)~rd8(m, a5 + 0x620Du);
        wr8(m, a5 + 0x620Du, v);
        /* 03A60C: bmi.b $3a62c  (bit7 of result set -> search downward) */
        if (v & 0x80u)
            goto search_down;
    }

    /* 03A60E: lea.l $41c608.l, a1 */
    a1 = 0x41C608u;
    /* 03A614: move.w #$2f, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x2Fu;

    /* 03A618..03A620: scan upward for a zero word */
    for (;;) {
        w = rd16(m, a1);                       /* 03A618: tst.w (a1) */
        if (w == 0u) { found = 1; break; }     /* 03A61A: beq.b $3a64a */
        a1 += 0x80u;                           /* 03A61C */
        {                                       /* 03A620: dbra d7,$3a618 */
            uint16_t d7w = (uint16_t)(r->d[7] - 1u);
            r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
            if (d7w == 0xFFFFu) break;
        }
    }
    if (found) goto init_slot;

    /* 03A624..03A62A: exhausted (upward) */
    r->d[7] = rd32(m, r->a[7]);                 /* 03A624: move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->a[1] = 0u;                               /* 03A626: suba.l a1,a1 */
    return 0;                                   /* 03A628: tst.l a1 => Z=1 */

search_down:
    /* 03A62C: lea.l $41de08.l, a1 */
    a1 = 0x41DE08u;
    /* 03A632: move.w #$2f, d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x2Fu;

    /* 03A636..03A63E: scan downward for a zero word */
    for (;;) {
        a1 -= 0x80u;                            /* 03A636 */
        w = rd16(m, a1);                        /* 03A63A: tst.w (a1) */
        if (w == 0u) { found = 1; break; }      /* 03A63C: beq.b $3a64a */
        {                                       /* 03A63E: dbra d7,$3a636 */
            uint16_t d7w = (uint16_t)(r->d[7] - 1u);
            r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
            if (d7w == 0xFFFFu) break;
        }
    }
    if (found) goto init_slot;

    /* 03A642..03A648: exhausted (downward) */
    r->d[7] = rd32(m, r->a[7]);                 /* 03A642 */
    r->a[7] += 4u;
    r->a[1] = 0u;                               /* 03A644: suba.l a1,a1 */
    return 0;                                   /* 03A646: tst.l a1 => Z=1 */

init_slot:
    /* 03A64A: move.w d3, (a1) */
    wr16(m, a1, (uint16_t)r->d[3]);

    /* 03A64C: move.l $ee66(a16, d3.w*4), $4(a1)  (A16 base = 0) */
    {
        uint32_t src = 0xEE66u + ((uint16_t)r->d[3]) * 4u;
        wr32(m, a1 + 4u, rd32(m, src));
    }

    /* 03A654: movem.l d0-d2, $8(a1) */
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);

    /* 03A65A: move.l d4, $40(a1) */
    wr32(m, a1 + 0x40u, r->d[4]);

    /* 03A65E: clr.l $3c(a1) */
    wr32(m, a1 + 0x3Cu, 0u);

    /* 03A662: clr.w $34(a1) */
    wr16(m, a1 + 0x34u, 0u);

    /* 03A666: clr.w $3a(a1) */
    wr16(m, a1 + 0x3Au, 0u);

    /* 03A66A: move.w #$7ff, $24(a1) */
    wr16(m, a1 + 0x24u, 0x7FFu);

    /* 03A670: move.w #$7ff, $26(a1) */
    wr16(m, a1 + 0x26u, 0x7FFu);

    /* 03A676: move.l (a7)+, d7 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    /* 03A678: tst.l a1 => Z=0 (slot found) */
    r->a[1] = a1;
    return 0;
}

/* ---- 0x03BBA: spawn helper: allocate via 0x3A3B8, then link the
 * object callback (A0) and the argument block (A4+8) into the slot ----
 * Returns 1 when the 68k Z flag would be 1 after its rts. */
static int sub_3BBAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int zret;

    /* 03BBAA: move.l $46(a4), d4 */
    r->d[4] = rd32(m, a4 + 0x46u);

    /* 03BBAE: move.w d0, d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);

    /* 03BBB0: moveq #$b, d3 */
    r->d[3] = 0x0Bu;

    /* 03BBB2: jsr $3a3b8.l */
    push_long(m, r, 0x03BBB8u);
    zret = sub_3A3B8(m, r);

    /* 03BBB8: beq.b $3bbc6  (Z==1 -> rts immediately) */
    if (zret == 1)
        return 1;

    /* 03BBBA: move.l a0, $64(a1) */
    wr32(m, r->a[1] + 0x64u, r->a[0]);

    /* 03BBBE: lea.l $8(a4), a0 */
    r->a[0] = a4 + 8u;

    /* 03BBC2: move.l a0, $60(a1) */
    wr32(m, r->a[1] + 0x60u, r->a[0]);

    /* 03BBC6: rts */
    return 0;
}

/* ---- 0x03A3B8: allocation primitive (not disassembled in this dump).
 * Returns 1 when the 68k Z flag would be set (zero result / failure),
 * 0 otherwise; A1 receives the allocated pointer on success. ---- */
static int sub_3A3B8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    r->a[1] = 0u;
    return 1;   /* Z=1: failure */
}
