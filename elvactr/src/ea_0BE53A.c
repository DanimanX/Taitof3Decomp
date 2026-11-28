/* ROM 0x0BE53A: emit one rotated "fan/beam" record for the object at A4.
 * A4+0x836 walks a list of 8-byte sprite descriptors; a non-positive list
 * pointer, the A4+0 marker 0x1FF01 and a non-positive first word all end the
 * tick.  The object's screen position A4+0xE2/A4+0xE4 plus the A4+0xA0/A4+0xA4
 * offset is biased by the scroll origin A5+0x1BC4/0x1BC6, A4+0x96 is armed
 * with -1 and the step counter A4+0x83A counts down: below zero the position
 * is used as is, at zero the splash helper 0x0BF7F2 runs, above zero the three
 * 21-entry fixed-point tables at 0x0BE646 / 0x0BE69A / 0x0BE6EE rotate the
 * record (cos/sin matrix scaled by A4+0x4 ? 0x130 : 0x10 wide, 0xA0 high and
 * 0x74 deep), A4+0x96 is cleared and A4+0x82A advances.  One 18-byte record
 * {0, A1+6, 6, y, x, 0, 0, (A1).l} is then queued through the A5+0x1CF0 slot
 * counter / A5+0x1D00 ring pointer, and the descriptor pointer steps on. */
#include "ea_auto.h"

/* The object type written to +0x5C by the two 0x16AB leaves. */
static int leaf_id(int id)
{
    return id;
}

/* ROM 0x00393C: stage-and-create object.  Not decompiled here: the per-type
 * initialiser it dispatches through the 0xA6352 table is still missing, so the
 * path is reported as undecompiled (-1) instead of inventing its effects. */
static int alloc_393C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    (void)r;
    return -1;
}

static int leaf_16ABC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    /* 0x16ABC8 move.w #$0,-$60c6(a5) ; 0x16ABCE #$0,-$60c4(a5) ;
     * 0x16ABD4 move.w #$179,-$60c2(a5) */
    wr16(m, a5 - 0x60C6u, 0u);
    wr16(m, a5 - 0x60C4u, 0u);
    wr16(m, a5 - 0x60C2u, 0x0179u);
    /* 0x16ABDA jsr $393c.l */
    push_long(m, r, 0x16ABE0u);
    rc = alloc_393C(m, r);
    if (rc < 0)
        return rc;
    /* 0x16ABE0 tst.l d0 ; beq.b $16abec ; 0x16ABE4 movea.l d0,a0 ;
     * 0x16ABE6 move.w #$1,$5c(a0) */
    if (r->d[0] != 0u) {
        r->a[0] = r->d[0];
        wr16(m, r->d[0] + 0x5Cu, (uint16_t)leaf_id(1u));
    }
    r->a[7] += 4u;                                 /* 0x16ABEC rts */
    return 0;
}

static int leaf_16ABEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    /* 0x16ABEE ... 0x16ABFA, the same three staged words */
    wr16(m, a5 - 0x60C6u, 0u);
    wr16(m, a5 - 0x60C4u, 0u);
    wr16(m, a5 - 0x60C2u, 0x0179u);
    /* 0x16AC00 jsr $393c.l */
    push_long(m, r, 0x16AC06u);
    rc = alloc_393C(m, r);
    if (rc < 0)
        return rc;
    /* 0x16AC06 tst.l d0 ; beq.b $16ac12 ; 0x16AC0A movea.l d0,a0 ;
     * 0x16AC0C move.w #$2,$5c(a0) */
    if (r->d[0] != 0u) {
        r->a[0] = r->d[0];
        wr16(m, r->d[0] + 0x5Cu, (uint16_t)leaf_id(2u));
    }
    r->a[7] += 4u;                                 /* 0x16AC12 rts */
    return 0;
}

/* ROM 0x0BF7F2: save D0-D7/A0-A4, run the object type 1 or type 2 creation at
 * 0x16ABC8 / 0x16ABEE (A4+4 selects it) and restore everything. */
static int h_BF7F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    push_movem(m, r, 0x7FFFu);                     /* 0x0BF7F2 d0-d7/a0-a4 */
    /* 0x0BF7F6 movea.l #$16abc8,a0 ; 0x0BF7FC tst.w $4(a4) ; beq.b ;
     * 0x0BF802 movea.l #$16abee,a0 ; 0x0BF808 jsr (a0) */
    if (rd16(m, a4 + 4u) == 0u)
        rc = leaf_16ABC8(m, r);
    else
        rc = leaf_16ABEE(m, r);
    if (rc < 0)
        return rc;
    /* 0x0BF80A movem.l (a7)+,d0-d7/a0-a4 */
    {
        uint32_t sp = r->a[7];
        unsigned i;

        for (i = 0; i < 8u; ++i)
            r->d[i] = rd32(m, sp + i * 4u);
        for (i = 0; i < 5u; ++i)
            r->a[i] = rd32(m, sp + 32u + i * 4u);
        r->a[7] = sp + 60u;
    }
    r->a[7] += 4u;                                 /* 0x0BF80E rts */
    return 0;
}

int Ea_0BE53A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a1;
    uint32_t d0;

    /* 0x0BE53A move.l $836(a4),d0 ; 0x0BE53E ble.w $be644 */
    d0 = rd32(m, a4 + 0x836u);
    r->d[0] = d0;
    if ((int32_t)d0 <= 0)
        goto LBE644;
    /* 0x0BE542 cmpi.l #$1ff01,(a4) ; 0x0BE548 beq.w $be644 */
    if (rd32(m, a4) == 0x0001FF01u)
        goto LBE644;
    /* 0x0BE54C movea.l d0,a1 ; 0x0BE54E tst.l (a1) ; 0x0BE550 ble.w $be63c */
    a1 = d0;
    r->a[1] = a1;
    if ((int32_t)rd32(m, a1) <= 0)
        goto LBE63C;

    /* 0x0BE554 move.w $e2(a4),d0 ; 0x0BE558 move.w $e4(a4),d1 ;
     * 0x0BE55C add.w $a0(a4),d0 ; 0x0BE560 add.w $a4(a4),d1 ;
     * 0x0BE564 sub.w $1bc4(a5),d0 ; 0x0BE568 sub.w $1bc6(a5),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0E2u));
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x0E4u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a4 + 0x0A0u)));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x0A4u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC4u)));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x1BC6u)));

    /* 0x0BE56C move.w #$ffff,$96(a4) */
    wr16(m, a4 + 0x96u, 0xFFFFu);

    /* 0x0BE572 subq.w #$1,$83a(a4) ; 0x0BE576 blt.w $be5f8 ;
     * 0x0BE57A bgt.b $be582 */
    {
        uint16_t c = (uint16_t)(rd16(m, a4 + 0x83Au) - 1u);

        wr16(m, a4 + 0x83Au, c);
        if ((int16_t)c < 0)
            goto LBE5F8;
        if ((int16_t)c > 0)
            goto LBE582;
        /* 0x0BE57C bsr.w $bf7f2 ; 0x0BE580 bra.b $be5f8 */
        {
            int rc = h_BF7F2(m, r);

            if (rc < 0)
                return rc;
        }
        goto LBE5F8;
    }

LBE582:
    /* 0x0BE582 clr.w $96(a4) ; 0x0BE586 addq.w #$1,$82a(a4) */
    wr16(m, a4 + 0x96u, 0u);
    wr16(m, a4 + 0x82Au, (uint16_t)(rd16(m, a4 + 0x82Au) + 1u));
    /* 0x0BE58A moveq #$10,d2 ; 0x0BE58C tst.w $4(a4) ; beq.b $be596 ;
     * 0x0BE592 move.w #$130,d2 */
    r->d[2] = 0x00000010u;
    if (rd16(m, a4 + 4u) != 0u)
        r->d[2] = set_word(r->d[2], 0x0130u);
    /* 0x0BE596 moveq #$10,d3 ; 0x0BE598 move.w #$a0,d4 ;
     * 0x0BE59C move.w #$74,d5 */
    r->d[3] = 0x00000010u;
    r->d[4] = set_word(r->d[4], 0x00A0u);
    r->d[5] = set_word(r->d[5], 0x0074u);
    /* 0x0BE5A0..0x0BE5AA ext.l d0..d5 */
    for (int i = 0; i <= 5; ++i)
        r->d[i] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[i];
    /* 0x0BE5AC move.w $83a(a4),d6 */
    r->d[6] = set_word(r->d[6], rd16(m, a4 + 0x83Au));
    {
        /* Each `lea.l d16(pc,d6.w*4)` is PC-relative to its own first
         * extension word, so the three 25-entry long tables resolve to
         *   0x0BE5B2 + 0x094 = 0x0BE646 (cos * 0x10000)
         *   0x0BE5C2 + 0x0E8 = 0x0BE6AA (sin * 0x10000)
         *   0x0BE5D2 + 0x13C = 0x0BE70E (1 - cos, * 0x10000) */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6] * 4u;

        /* 0x0BE5B8 muls.l (a0),d0 ; 0x0BE5BC muls.l (a0),d1 */
        r->d[0] = (uint32_t)(r->d[0] * rd32(m, 0x0BE646u + idx));
        r->d[1] = (uint32_t)(r->d[1] * rd32(m, 0x0BE646u + idx));
        /* 0x0BE5C8 muls.l (a0),d4 ; 0x0BE5CC muls.l (a0),d5 */
        r->d[4] = (uint32_t)(r->d[4] * rd32(m, 0x0BE6AAu + idx));
        r->d[5] = (uint32_t)(r->d[5] * rd32(m, 0x0BE6AAu + idx));
        /* 0x0BE5D8 muls.l (a0),d2 ; 0x0BE5DC muls.l (a0),d3 */
        r->d[2] = (uint32_t)(r->d[2] * rd32(m, 0x0BE70Eu + idx));
        r->d[3] = (uint32_t)(r->d[3] * rd32(m, 0x0BE70Eu + idx));
    }
    /* 0x0BE5E0 add.l d2,d0 ; 0x0BE5E2 add.l d3,d1 ; 0x0BE5E4 add.l d4,d0 ;
     * 0x0BE5E6 add.l d5,d1 ; 0x0BE5E8/0x0BE5EE addi.l #$8000 ;
     * 0x0BE5F4/0x0BE5F6 swap d0/d1 */
    r->d[0] += r->d[2];
    r->d[1] += r->d[3];
    r->d[0] += r->d[4];
    r->d[1] += r->d[5];
    r->d[0] += 0x00008000u;
    r->d[1] += 0x00008000u;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);

LBE5F8:
    /* 0x0BE5F8 sub.w $4(a1),d0 ; 0x0BE5FC subi.w #$f,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a1 + 4u)));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 0x000Fu));

    /* 0x0BE600 tst.w $1cf0(a5) ; 0x0BE604 beq.b $be62c */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        uint32_t a0 = rd32(m, a5 + 0x1D00u);       /* 0x0BE606 movea.l $1d00(a5),a0 */

        /* 0x0BE60A..0x0BE622: the 18-byte record, pushed backwards */
        a0 -= 2u; wr16(m, a0, 0u);                 /* move.w #$0,-(a0) */
        a0 -= 2u; wr16(m, a0, rd16(m, a1 + 6u));   /* move.w $6(a1),-(a0) */
        a0 -= 2u; wr16(m, a0, 0x0006u);            /* move.w #$6,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[1]);  /* move.w d1,-(a0) */
        a0 -= 2u; wr16(m, a0, (uint16_t)r->d[0]);  /* move.w d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* move.w #$0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* move.w #$0,-(a0) */
        a0 -= 4u; wr32(m, a0, rd32(m, a1));        /* move.l (a1),-(a0) */
        r->a[0] = a0;
        /* 0x0BE624 subq.w #$1,$1cf0(a5) ; 0x0BE628 move.l a0,$1d00(a5) */
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
    }

    /* 0x0BE62C lea.l $8(a1),a1 ; 0x0BE630 move.l a1,$836(a4) ;
     * 0x0BE634 move.w #$1,$2(a4) */
    a1 += 8u;
    r->a[1] = a1;
    wr32(m, a4 + 0x836u, a1);
    wr16(m, a4 + 2u, 1u);
    r->a[7] += 4u;                                 /* 0x0BE63A rts */
    return 0;

LBE63C:
    /* 0x0BE63C st.b $2(a4) ; 0x0BE640 clr.l $836(a4) */
    wr8(m, a4 + 2u, 0xFFu);
    wr32(m, a4 + 0x836u, 0u);

LBE644:
    r->a[7] += 4u;                                 /* 0x0BE644 rts */
    return 0;
}
