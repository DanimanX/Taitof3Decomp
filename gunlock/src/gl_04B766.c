/* ROM 0x04B766: parse the next object-script record from (A0): the first word
 * goes to A4+$144 (low nibble = record class) and selects one of six action
 * blocks in the table at 0x4B7B4.  Class < 3 supplies an (x,y) target scaled by
 * 256 into A4+$150 and arms the aimer (0x4BE18 angle/distance); class >= 3
 * supplies script words straight into the A4+$150..$154 slots.  The aimer
 * also derives the facing byte A4+$158 and, for the move class, the 10x
 * step A4+$164. */
#include "gl_auto.h"

/* ROM 0x009E4E / 0x009E5E: D0 = sign-extended word of the table at TBL via D0.b */
static void tbl_9e4e(const f3mem_t *m, f3regs_t *r, uint32_t tbl, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);
    r->a[0] = tbl;                                  /* lea.l $9ef6(pc), a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, tbl + (r->d[0] & 0xFFu) * 2u);
    r->a[7] += 4u;
}

/* ROM 0x04B638: D1 = sin[D0.b]*D1.w, D0 = sin[D0.b+0x40]*D3.w (fixed point) */
static void rom_4b638(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);                      /* jsr $4b638 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x04B638 move.b d0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);        /* 0x04B63A move.w d1, d3 */
    tbl_9e4e(m, r, 0x00009EF6u, 0x0004B642u);              /* 0x04B63C jsr $9e4e.l */
    r->d[1] = (uint32_t)((int32_t)(int16_t)(r->d[1] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x04B642 muls.w d0,d1 */
    r->d[1] = r->d[1] << 2;                                /* 0x04B644 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);           /* 0x04B646 swap */
    r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B648 ext.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[2] & 0xFFu); /* 0x04B64A move.b d2, d0 */
    tbl_9e4e(m, r, 0x00009F76u, 0x0004B652u);              /* 0x04B64C jsr $9e5e.l */
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu)
                         * (int32_t)(int16_t)(r->d[3] & 0xFFFFu)); /* 0x04B652 muls.w d3,d0 */
    r->d[0] = r->d[0] << 2;                                /* 0x04B654 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);           /* 0x04B656 swap */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu); /* 0x04B658 ext.l */
    r->a[7] += 4u;                                         /* 0x04B65A rts */
}

/* 0x04BE40 / 0x04BE5E divu.l d0,d1: 32/32 unsigned divide, the quotient lands
 * in the whole long of D1 (D1.w is what the callers read). */
static void divu_l_32(f3regs_t *r)
{
    if (r->d[0] != 0u) {
        r->d[1] = r->d[1] / r->d[0];
    }
}

/* ROM 0x04BE18: octant atan of (D1,D0) -> D0.w angle (0..0x3FFF), D1 = radius */
static void rom_4be18(const f3mem_t *m, f3regs_t *r, uint32_t rts_addr)
{
    push_long(m, r, rts_addr);                      /* jsr $4be18 */
    /* 0x04BE18 moveq #$0, d2 ; 0x04BE1A tst.l d0 ; bpl.b $4be22 */
    r->d[2] = 0x00000000u;
    if ((int32_t)r->d[0] < 0) {
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);    /* 0x04BE1E neg.l d0 */
        r->d[2] = 0x00000002u;                      /* 0x04BE20 moveq #$2, d2 */
    }
    /* 0x04BE22 tst.l d1 ; bpl.b $4be2a */
    if ((int32_t)r->d[1] < 0) {
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);    /* 0x04BE26 neg.l d1 */
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u)); /* 0x04BE28 */
    }
    /* 0x04BE2A cmp.l d0, d1 ; bls.b $4be32 */
    if (r->d[1] > r->d[0]) {
        uint32_t t = r->d[0];                       /* 0x04BE2E exg.l d0, d1 */
        r->d[0] = r->d[1];
        r->d[1] = t;
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 4u)); /* 0x04BE30 */
    }
    /* 0x04BE32 move.l d0, d3 ; 0x04BE34 bne.b $4be3c */
    r->d[3] = r->d[0];
    if (r->d[0] == 0u) {
        r->d[0] = 0u;                               /* 0x04BE36 moveq #$0, d0 */
        r->d[1] = 0u;                               /* 0x04BE38 moveq #$0, d1 */
        r->a[7] += 4u;                              /* 0x04BE3A rts */
        return;
    }
    /* 0x04BE3C lsl.l #$8, d1 ; 0x04BE3E lsl.l #$2, d1 */
    r->d[1] = r->d[1] << 10;
    /* 0x04BE40 divu.l d0, d1 */
    divu_l_32(r);
    /* 0x04BE44 move.w $76(a16,d1.w*2), d0 (word table at 0x4BEBC) */
    r->d[0] = set_word(r->d[0],
                       rd16(m, 0x004BEBCu
                                 + (uint32_t)(int16_t)(r->d[1] & 0xFFFFu) * 2u));
    /* 0x04BE4A move.w d0, d1 ; 0x04BE4C exg.l d1, d3 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    {
        uint32_t t = r->d[1];
        r->d[1] = r->d[3];
        r->d[3] = t;
    }
    /* 0x04BE4E addi.w #$8, d0 ; 0x04BE52 lsr.w #$4, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 8u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 4));
    /* 0x04BE54 jsr $a454.l */
    push_long(m, r, 0x0004BE5Au);
    Gl_00A454(m, r);
    /* 0x04BE5A lsl.l #$8, d1 ; 0x04BE5C lsr.w #$6, d0 ; 0x04BE5E divu.l d0, d1 */
    r->d[1] = r->d[1] << 8;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 6));
    divu_l_32(r);
    /* 0x04BE62 move.w d3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);
    /* 0x04BE64 jmp ([$4be6a,pc,d2.w*4]): octant fix-up */
    switch ((int16_t)(r->d[2] & 0xFFFFu)) {
    case 0:                                         /* 0x04BEB6 */
        break;
    case 1:                                         /* 0x04BE8A */
        r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(r->d[0] & 0xFFFFu)));
        break;
    case 2:                                         /* 0x04BE8E */
        r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(r->d[0] & 0xFFFFu)));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x2000u));
        break;
    case 3:                                         /* 0x04BE96 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x2000u));
        break;
    case 4:                                         /* 0x04BE9C */
        r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(r->d[0] & 0xFFFFu)));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1000u));
        break;
    case 5:                                         /* 0x04BEA4 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x1000u));
        break;
    case 6:                                         /* 0x04BEAA */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1000u));
        break;
    default:                                        /* 0x04BEB0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(-(int16_t)(r->d[0] & 0xFFFFu)));
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x1000u));
        break;
    }
    /* 0x04BEB6 andi.w #$3fff, d0 ; 0x04BEBA rts */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x3FFFu));
    r->a[7] += 4u;
}

/* 0x04B7CC..0x04B8B0: clear the aim, then compute angle + distance to the
 * target at A4+$150 and store the facing byte A4+$158 and radius A4+$15C. */
static void aim_and_setup(const f3mem_t *m, f3regs_t *r, uint32_t a4, uint32_t a1)
{
    /* 0x04B7DA move.l $8(a4), d2 ; 0x04B7DE move.l $14(a4), d3 */
    r->d[2] = rd32(m, a4 + 8u);
    r->d[3] = rd32(m, a4 + 0x14u);
    /* 0x04B7E2 movem.l $150(a4), d0-d1 */
    r->d[0] = rd32(m, a4 + 0x150u);
    r->d[1] = rd32(m, a4 + 0x154u);
    /* 0x04B7E8 sub.l d2, d0 ; 0x04B7EA sub.l d3, d1 */
    r->d[0] -= r->d[2];
    r->d[1] -= r->d[3];
    /* 0x04B7EC jsr $4be18(pc) */
    rom_4be18(m, r, a1 + 0x04u);
    /* 0x04B7F2 addi.w #$20, d0 ; 0x04B7F6 lsr.w #$6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x20u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 6));
    /* 0x04B7F8 move.b d0, $158(a4) ; 0x04B7FC move.l d1, $15c(a4) */
    wr8(m, a4 + 0x158u, (uint8_t)(r->d[0] & 0xFFu));
    wr32(m, a4 + 0x15Cu, r->d[1]);
}

int Gl_04B766(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t w;
    uint16_t cls;

    /* 0x04B766 move.w #$1, $140(a4) ; 0x04B76C move.w (a0)+, d0 ; 0x04B76E move.w d0, $144(a4) */
    wr16(m, a4 + 0x140u, 0x0001u);
    w = rd16(m, a0);
    a0 += 2u;
    r->d[0] = set_word(r->d[0], w);
    wr16(m, a4 + 0x144u, w);
    /* 0x04B772 andi.w #$f, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(w & 0x000Fu));
    cls = (uint16_t)(w & 0x000Fu);
    r->a[0] = a0;

    /* 0x04B776 cmpi.w #$3, d0 ; 0x04B77A bcc.b $4b794 */
    if (cls < 0x0003u) {
        /* 0x04B77C movem.w (a0)+, d1-d2 (movem.w sign-extends) */
        w = rd16(m, a0);
        r->d[1] = set_word(r->d[1], w);
        w = rd16(m, a0 + 2u);
        r->d[2] = set_word(r->d[2], w);
        a0 += 4u;
        r->a[0] = a0;
        r->d[1] = (uint32_t)(int32_t)(int16_t)(r->d[1] & 0xFFFFu); /* 0x04B780 ext.l d1 */
        r->d[2] = (uint32_t)(int32_t)(int16_t)(r->d[2] & 0xFFFFu); /* 0x04B782 ext.l d2 */
        r->d[1] = r->d[1] << 8;                                /* 0x04B784 asl.l #$8, d1 */
        r->d[2] = r->d[2] << 8;                                /* 0x04B786 asl.l #$8, d2 */
        /* 0x04B788 movem.l d1-d2, $150(a4) */
        wr32(m, a4 + 0x150u, r->d[1]);
        wr32(m, a4 + 0x154u, r->d[2]);
        /* 0x04B78E jmp ([$4b7b4,pc,d0.w*4]) */
    } else {
        /* 0x04B794 move.w (a0)+, $150(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        wr16(m, a4 + 0x150u, w);
        r->a[0] = a0;
        /* 0x04B798 beq.b $4b7a0 */
        if (w != 0u) {
            /* 0x04B79A move.w (a0)+, $152(a4) */
            wr16(m, a4 + 0x152u, rd16(m, a0));
            a0 += 2u;
            r->a[0] = a0;
        } else {
            /* 0x04B7A0 move.w (a0)+, d1 ; 0x04B7A2 move.w d1, $152(a4) ;
             * 0x04B7A6 move.w d1, $158(a4) */
            w = rd16(m, a0);
            a0 += 2u;
            r->d[1] = set_word(r->d[1], w);
            wr16(m, a4 + 0x152u, w);
            wr16(m, a4 + 0x158u, w);
            r->a[0] = a0;
        }
        /* 0x04B7AA move.w (a0)+, $154(a4) */
        wr16(m, a4 + 0x154u, rd16(m, a0));
        a0 += 2u;
        r->a[0] = a0;
        /* 0x04B7AE jmp ([$4b7b4,pc,d0.w*4]) */
    }

    switch (cls) {
    case 0:                                             /* 0x04B7CC */
        /* 0x04B7CC move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $146(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
        wr16(m, a4 + 0x146u, (uint16_t)r->d[0]);
        /* 0x04B7D6 move.l a0, $14c(a4) */
        wr32(m, a4 + 0x14Cu, a0);
        r->a[0] = a0;
        aim_and_setup(m, r, a4, 0x0004B7ECu);
        /* 0x04B800 move.b $158(a4), d0 ; 0x04B804 move.w $146(a4), d1 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a4 + 0x158u);
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x146u));
        /* 0x04B808 jsr $4b638(pc) */
        rom_4b638(m, r, 0x0004B80Cu);
        /* 0x04B80C movem.l d0-d1, $18(a4) ; 0x04B812 clr.l $160(a4) */
        wr32(m, a4 + 0x18u, r->d[0]);
        wr32(m, a4 + 0x1Cu, r->d[1]);
        wr32(m, a4 + 0x160u, 0u);
        break;

    case 1:                                             /* 0x04B822 */
    case 2:                                             /* 0x04B818 + fall-through */
        if (cls == 2) {
            /* 0x04B818 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $146(a4) */
            w = rd16(m, a0);
            a0 += 2u;
            r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
            wr16(m, a4 + 0x146u, (uint16_t)r->d[0]);
            r->a[0] = a0;
        }
        /* 0x04B822 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $14a(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
        wr16(m, a4 + 0x14Au, (uint16_t)r->d[0]);
        /* 0x04B82C move.l a0, $14c(a4) */
        wr32(m, a4 + 0x14Cu, a0);
        r->a[0] = a0;
        aim_and_setup(m, r, a4, 0x0004B842u);
        wr32(m, a4 + 0x160u, 0u);
        /* 0x04B85A move.w $14a(a4), d0 ; 0x04B85E sub.w $146(a4), d0 ; bpl.b $4b86e */
        r->d[0] = set_word(r->d[0],
                           (uint16_t)(rd16(m, a4 + 0x14Au) - rd16(m, a4 + 0x146u)));
        if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {
            /* 0x04B864 move.w $144(a4), d0 ; 0x04B868 andi.w #$f0, d0 ; beq.b $4b874 */
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x144u) & 0x00F0u));
            if ((uint16_t)r->d[0] != 0u) {
                goto l_4b86e;
            }
            /* 0x04B874 move.w $146(a4), d0 ; ext.l d0 ; move.l d0, d1 ;
             * lsl.l #$3, d0 ; add.l d1, d1 ; add.l d1, d0 -> 10x */
            r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x146u);
            r->d[1] = r->d[0];
            r->d[0] = r->d[0] << 3;
            r->d[1] = r->d[1] + r->d[1];
            r->d[0] = r->d[0] + r->d[1];
            wr32(m, a4 + 0x164u, r->d[0]);
            r->a[7] += 4u;                              /* 0x04B886 rts */
            return 0;
        }
    l_4b86e:
        /* 0x04B86E clr.l $164(a4) ; 0x04B872 rts */
        wr32(m, a4 + 0x164u, 0u);
        break;

    case 3:                                             /* 0x04B888 */
        /* 0x04B888 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $146(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
        wr16(m, a4 + 0x146u, (uint16_t)r->d[0]);
        /* 0x04B892 move.l a0, $14c(a4) */
        wr32(m, a4 + 0x14Cu, a0);
        break;

    case 4:                                             /* 0x04B8A2 */
    case 5:                                             /* 0x04B898 + fall-through */
        if (cls == 5) {
            /* 0x04B898 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $146(a4) */
            w = rd16(m, a0);
            a0 += 2u;
            r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
            wr16(m, a4 + 0x146u, (uint16_t)r->d[0]);
            r->a[0] = a0;
        }
        /* 0x04B8A2 move.w (a0)+, d0 ; add.w $148(a4), d0 ; move.w d0, $14a(a4) ;
         * 0x04B8AC move.l a0, $14c(a4) */
        w = rd16(m, a0);
        a0 += 2u;
        r->d[0] = set_word(r->d[0], (uint16_t)(w + rd16(m, a4 + 0x148u)));
        wr16(m, a4 + 0x14Au, (uint16_t)r->d[0]);
        wr32(m, a4 + 0x14Cu, a0);
        r->a[0] = a0;
        break;

    default:
        /* target outside the 6-entry table: no capture reaches it */
        return -1;
    }

    r->a[7] += 4u;                                      /* rts */
    return 0;
}
