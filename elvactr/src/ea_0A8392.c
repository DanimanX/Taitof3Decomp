/* ROM 0x0A8392: per-frame floor probe for the object at A4 - 0x004466
 * re-centres the sprite block at +0x8 on the +0x46/+0x4A origin (0x0BD9F2,
 * which also fills the found-record box at +0xC0..+0xC6), then the origin is
 * pushed one step in the facing direction (+0xAC: 0 = left, else right) and
 * compared against that box: D0 = 0 when the object still fits, 0xFFFF when it
 * is off the box edge. */
#include "ea_auto.h"

/* 0x00456E: probe the row at (A4+0x46, A4+0x4A - 0x2A) through 0x0BDB38 and
 * return its D0 verbatim (the callee rewrites the two pushed words, which are
 * popped back here). */
static void s_456e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x00456E move.w $46(a4),d0 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x004572 move.w $4a(a4),d1 */
    d2 = set_word(r->d[2], (uint16_t)d1);          /* 0x004576 move.w d1,d2 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x0028u)); /* 0x004578 subi.w #$28 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 2u));      /* 0x00457C subq.w #$2 */
    r->d[1] = d1;
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);                 /* 0x00457E move.w d2,-(a7) */
    push_word(m, r, (uint16_t)d1);                 /* 0x004580 move.w d1,-(a7) */
    push_word(m, r, (uint16_t)d0);                 /* 0x004582 move.w d0,-(a7) */
    push_long(m, r, 0x00458Au);                    /* 0x004584 jsr $bdb38.l */
    (void)Ea_0BDB38(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); /* 0x00458A move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x00458E rts */
}

/* 0x004590: same probe through 0x0BDD0E (the other strip geometry). */
static void s_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1, d2;

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x004590 move.w $46(a4),d0 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x004594 move.w $4a(a4),d1 */
    d2 = set_word(r->d[2], (uint16_t)d1);          /* 0x004598 move.w d1,d2 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 0x0028u)); /* 0x00459A subi.w #$28 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 2u));      /* 0x00459E subq.w #$2 */
    r->d[1] = d1;
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d2);                 /* 0x0045A0 move.w d2,-(a7) */
    push_word(m, r, (uint16_t)d1);                 /* 0x0045A2 move.w d1,-(a7) */
    push_word(m, r, (uint16_t)d0);                 /* 0x0045A4 move.w d0,-(a7) */
    push_long(m, r, 0x0045ACu);                    /* 0x0045A6 jsr $bdd0e.l */
    (void)Ea_0BDD0E(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); /* 0x0045AC move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x0045AE movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0045B0 rts */
}

/* 0x004466: re-centre the block at A4+8 - 0x0BD9F2 looks up the record under
 * (A4+0x46, A4+0x4A-8) and returns its key in D0 and the record box in A0;
 * the box words go to +0xC0..+0xC6, the vertical origin snaps towards the
 * found key (+0x18000 / -0x10000 on the +0x4A long) and the two row probes
 * widen the box to include the sprite's bottom edge. D0 is preserved. */
static void s_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t key;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x004466 move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x00446A move.w $4a(a4),d1 */
    /* 0x00446E addi.w #$0,d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0xFFF8u)); /* 0x004472 */
    push_long(m, r, 0x00447Cu);                    /* 0x004476 jsr $bd9f2.l */
    (void)Ea_0BD9F2(m, r);

    wr16(m, a4 + 0x00BEu, (uint16_t)r->d[0]);      /* 0x00447C move.w d0,$be(a4) */
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 0x0u)); /* 0x004480 move.w (a0),$c0(a4) */
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 0x2u)); /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 0x4u)); /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, r->a[0] + 0x6u)); /* 0x004490 */

    key = rd16(m, a4 + 0x004Au);
    if ((int16_t)r->d[0] != (int16_t)key) {         /* 0x004496 cmp.w $4a(a4),d0 */
        if ((int16_t)r->d[0] < (int16_t)key)         /* 0x00449C blt.b $44A8 */
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u);
        else                                        /* 0x00449E */
            wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u);
    }

    push_long(m, r, r->d[0]);                      /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                    /* 0x0044B4 bsr.w $456e */
    s_456e(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0x00C0u)) /* 0x0044B8 */
        wr16(m, a4 + 0x00C0u, (uint16_t)r->d[0]);  /* 0x0044BE move.w d0,$c0(a4) */

    push_long(m, r, 0x0044C6u);                    /* 0x0044C2 bsr.w $4590 */
    s_4590(m, r);
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x00C2u)) /* 0x0044C6 */
        wr16(m, a4 + 0x00C2u, (uint16_t)r->d[0]);  /* 0x0044CC move.w d0,$c2(a4) */

    r->d[0] = rd32(m, r->a[7]);                    /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0044D4 rts */
}

int Ea_0A8392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    push_long(m, r, 0x0A8396u);                    /* 0x0A8392 jsr $4466.w */
    s_4466(m, r);

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x0A8396 move.w $46(a4),d0 */
    if (rd16(m, a4 + 0x00ACu) == 0u) {             /* 0x0A839A tst.w $ac(a4) */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0xFFE8u)); /* 0x0A83A0 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00C4u)); /* 0x0A83A4 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x00C0u)));
        if ((int16_t)(uint16_t)r->d[0] > 0) {      /* 0x0A83AC bgt.b $a83c4 */
            r->d[0] = set_word(r->d[0], 0u);       /* 0x0A83C4 clr.w d0 */
            r->a[7] = sp + 4u;                     /* 0x0A83C6 rts */
            return 0;
        }
    } else {
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0018u)); /* 0x0A83B0 */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x00C6u)); /* 0x0A83B4 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x00C2u)));
        if ((int16_t)(uint16_t)r->d[0] < 0) {      /* 0x0A83BC blt.b $a83c4 */
            r->d[0] = set_word(r->d[0], 0u);       /* 0x0A83C4 clr.w d0 */
            r->a[7] = sp + 4u;                     /* 0x0A83C6 rts */
            return 0;
        }
    }
    r->d[0] = set_word(r->d[0], 0xFFFFu);          /* 0x0A83BE move.w #$ffff,d0 */
    r->a[7] = sp + 4u;                             /* 0x0A83C2 rts */
    return 0;
}
