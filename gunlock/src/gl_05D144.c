/* ROM 0x05D144: initialize stage-1/4 boss at A4, init palettes & sub-parts, and run initial 0x05E9BA tick. */
#include "gl_auto.h"

/* ROM 0x0609D0: initialize 8 boss sub-part records at A4+0x160 (stride 0x20). */
static int sub_0609D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[4] + 0x0160u;                                /* 0x0609D0 lea.l $160(a4), a2 */
    uint16_t d7 = 7u;                                               /* 0x0609D4 moveq #$7, d7 */
    uint16_t d6 = 0u;                                               /* 0x0609D6 moveq #$0, d6 */
    uint16_t d5 = 0x0018u;                                          /* 0x0609DA..0609DC */
    uint32_t d0 = 0u;                                               /* 0x0609F6 moveq #$0, d0 */

    for (;;) {
        wr16(m, a2 + 0x0000u, d6);                                  /* 0x0609E0 move.w d6, (a2) */
        wr16(m, a2 + 0x0014u, d5);                                  /* 0x0609E2..0609EE */
        wr16(m, a2 + 0x0016u, d5);
        wr16(m, a2 + 0x0018u, d5);
        wr16(m, a2 + 0x001Au, d5);
        wr16(m, a2 + 0x000Au, 0u);                                  /* 0x0609F2 clr.w $a(a2) */
        wr16(m, a2 + 0x0002u, 0u);                                  /* 0x0609F8 move.w d0, $2(a2) */
        wr16(m, a2 + 0x001Cu, 0u);                                  /* 0x0609FC move.w d0, $1c(a2) */
        wr32(m, a2 + 0x0010u, 0u);                                  /* 0x060A00 move.l d0, $10(a2) */
        wr16(m, a2 + 0x000Eu, 0u);                                  /* 0x060A04 move.w d0, $e(a2) */
        wr16(m, a2 + 0x000Cu, 7u);                                  /* 0x060A08 move.w #$7, $c(a2) */
        wr32(m, a2 + 0x0004u, 0x000615F0u);                         /* 0x060A0E..060A12 */
        wr32(m, a2 + 0x0008u, 0u);                                  /* 0x060A16 move.l d0, $8(a2) */
        wr16(m, a2 + 0x001Eu, 0xFFFFu);                             /* 0x060A1A move.w #$ffff, $1e(a2) */
        d6++;                                                       /* 0x060A20 addq.w #$1, d6 */
        a2 += 0x0020u;                                              /* 0x060A22 adda.l #$20, a2 */
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x060A28 dbra d7, $609e0 */
        d7--;
    }
    r->a[0] = 0x000615F0u;
    r->a[2] = a2;
    r->d[0] = d0;
    r->d[4] = 0u;
    r->d[5] = d5;
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;                                                  /* 0x060A2C rts */
    return 0;
}

/* ROM 0x062EB8: reset 5 phase-timer word pairs at A4+0x290 to {0x0257, 0xFFFF}. */
static int sub_062EB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4] + 0x0290u;                                /* 0x062EBE lea.l $290(a4), a0 */
    uint16_t d7 = 4u;                                               /* 0x062EB8 moveq #$4, d7 */
    for (;;) {
        wr16(m, a0, 0x0257u);                                       /* 0x062EC2 move.w d0, (a0)+ */
        wr16(m, a0 + 2u, 0xFFFFu);                                  /* 0x062EC4 move.w #$ffff, (a0)+ */
        a0 += 4u;
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x062EC8 dbra d7, $62ec2 */
        d7--;
    }
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0x0257u);
    r->d[7] = set_word(r->d[7], d7);
    r->a[7] += 4u;                                                  /* 0x062ECC rts */
    return 0;
}

/* ROM 0x05F6FE: draw boss left-side thruster/wing piece at A4. */
static int sub_05F6FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x0008u) + 0xFFFFE600u;              /* 0x05F704..05F70C */
    uint32_t d1 = rd32(m, a4 + 0x000Cu) + 0xFFFFE800u;              /* 0x05F708..05F712 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x000Bu);                 /* 0x05F718 move.b $b(a4), d0 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a4 + 0x000Fu);                 /* 0x05F71C move.b $f(a4), d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = 0u;                                                   /* 0x05F6FE moveq #$0, d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x05F700 move.w $46(a4), d3 */
    r->a[0] = 0x000C2DF4u;                                          /* 0x05F720 lea.l $c2df4.l, a0 */

    if (rd8(m, a4 + 0x0136u) == 0u && rd8(m, a4 + 0x0084u) != 0u) { /* 0x05F726..05F730 */
        /* 0x05F898 (no capture reaches it yet, not counted) */
        return -1;
    }
    uint16_t d5 = rd16(m, a4 + 0x00D6u) & 0x000Fu;                  /* 0x05F734..05F738 */
    wr16(m, a4 + 0x00D6u, (uint16_t)(rd16(m, a4 + 0x00D6u) + 1u));  /* 0x05F73C addq.w #$1, $d6(a4) */
    if (rd8(m, a4 + 0x026Cu) != 0u) {                               /* 0x05F740 tst.b $26c(a4) ; beq.b $5f756 */
        /* 0x05F746 (no capture reaches it yet, not counted) */
        return -1;
    }
    d5 = rd16(m, 0x0005F774u + (uint32_t)d5 * 2u);                  /* 0x05F756 move.w $5f774(pc, d5.w*2), d5 */
    r->d[5] = set_word(r->d[5], d5);
    uint32_t d2 = rd32(m, a4 + 0x0010u);                            /* 0x05F75C move.l $10(a4), d2 */
    if (d2 == 0u) {
        /* 0x05F764 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[2] = d2 - 0x0100u;                                         /* 0x05F834 subi.l #$100, d2 */
    push_long(m, r, 0x0005F840u);                                   /* 0x05F83A jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x0136u) != 0u) {                               /* 0x05F840 tst.b $136(a4) ; bne.b $5f848 */
        /* 0x05F848 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                                  /* 0x05F846 rts */
    return 0;
}

/* ROM 0x05FA6C: draw boss right-side thruster/wing piece at A4. */
static int sub_05FA6C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x0008u) + 0x00001A00u;              /* 0x05FA72..05FA7A */
    uint32_t d1 = rd32(m, a4 + 0x000Cu) + 0xFFFFE800u;              /* 0x05FA76..05FA80 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x000Bu);                 /* 0x05FA86 move.b $b(a4), d0 */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a4 + 0x000Fu);                 /* 0x05FA8A move.b $f(a4), d1 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = 0u;                                                   /* 0x05FA6C moveq #$0, d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x05FA6E move.w $46(a4), d3 */
    r->a[0] = 0x000C2F32u;                                          /* 0x05FA8E lea.l $c2f32.l, a0 */

    if (rd8(m, a4 + 0x0136u) == 0u && rd8(m, a4 + 0x0084u) != 0u) {
        /* 0x05FB40 (no capture reaches it yet, not counted) */
        return -1;
    }
    uint16_t d5 = rd16(m, a4 + 0x00D4u) & 0x000Fu;                  /* 0x05FAA2..05FAA6 */
    wr16(m, a4 + 0x00D4u, (uint16_t)(rd16(m, a4 + 0x00D4u) + 1u));  /* 0x05FAAA addq.w #$1, $d4(a4) */
    d5 = rd16(m, 0x0005F9ACu + (uint32_t)d5 * 2u);                  /* 0x05FAAE */
    r->d[5] = set_word(r->d[5], d5);
    if (rd8(m, a4 + 0x026Cu) != 0u) {
        /* 0x05FABA (no capture reaches it yet, not counted) */
        return -1;
    }
    uint32_t d2 = rd32(m, a4 + 0x0010u);                            /* 0x05FAC8 move.l $10(a4), d2 */
    if (d2 == 0u) {
        /* 0x05FACE (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[2] = d2 - 0x0100u;                                         /* 0x05FADC subi.l #$100, d2 */
    push_long(m, r, 0x0005FAE8u);                                   /* 0x05FAE2 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x0136u) != 0u) {
        /* 0x05FAF0 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->a[7] += 4u;                                                  /* 0x05FAEE rts */
    return 0;
}

/* ROM 0x06214E: update boss palette fade step based on remaining HP at A4+0x36. */
static int sub_06214E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d7 = 0x0014u;                                          /* 0x06214E moveq #$14, d7 */
    int16_t d6 = (int16_t)rd16(m, a4 + 0x0036u);                    /* 0x062150 move.w $36(a4), d6 */
    r->d[6] = set_word(r->d[6], (uint16_t)d6);
    if (d6 < 0) {                                                   /* 0x062154 bpl.b $62158 */
        /* 0x062156 (no capture reaches it yet, not counted) */
        r->d[7] = 0x0014u;
        r->a[7] += 4u;
        return 0;
    }
    if (d6 < 0x02CC) {                                              /* 0x062158 cmpi.w #$2cc, d6 ; bpl.b $62164 */
        /* 0x06215E (no capture reaches it yet, not counted) */
        d7 = 0x0013u;
    } else {
        uint32_t u6 = (uint32_t)((uint16_t)d6 & 0x7FFFu);           /* 0x062164 andi.l #$7fff, d6 */
        uint16_t q = (uint16_t)(u6 / 0x02CCu);                      /* 0x06216A divu.w #$2cc, d6 */
        r->d[6] = (((uint32_t)(uint16_t)(u6 % 0x02CCu)) << 16) | q;
        if (q > 0x0014u) {                                          /* 0x06216E cmpi.w #$14, d6 ; bhi.b $62196 */
            /* 0x062196 (no capture reaches it yet, not counted) */
            r->d[7] = 0x0014u;
            r->a[7] += 4u;
            return 0;
        }
        d7 = (uint16_t)(d7 - q);                                    /* 0x062174 sub.w d6, d7 */
    }
    uint32_t prod = (uint32_t)d7 * 0x000Fu;                         /* 0x062176 mulu.w #$f, d7 */
    r->d[7] = prod;
    uint32_t a0 = 0x00062198u + (uint32_t)(int16_t)(uint16_t)prod * 2u; /* 0x06217A..06217E */
    wr32(m, a4 + 0x00FCu, a0);                                      /* 0x062182 move.l a0, $fc(a4) */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], 0x4B84u);                           /* 0x062186 move.w #$4b84, d0 */
    r->d[1] = set_word(r->d[1], 0x000Eu);                           /* 0x06218A move.w #$e, d1 */
    push_long(m, r, 0x00062194u);                                   /* 0x06218E jsr $2c50.l */
    if (Gl_002C50(m, r) < 0) return -1;
    r->a[7] += 4u;                                                  /* 0x062194 rts */
    return 0;
}

/* ROM 0x0620FA: draw core sprite & shadow at A4. */
static int sub_0620FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x00A0u));             /* 0x0620FA move.w $a0(a4), d3 */
    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x0620FE move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x000Cu);                                /* 0x062102 move.l $c(a4), d1 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x0158u));             /* 0x062106 move.w $158(a4), d5 */
    r->a[0] = 0x000C30A6u;                                          /* 0x06210A lea.l $c30a6.l, a0 */
    r->d[2] = rd32(m, a4 + 0x0010u);                                /* 0x062110 move.l $10(a4), d2 */
    if (r->d[2] == 0u) {
        /* 0x062116 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[2] -= 0x0100u;                                             /* 0x06211E subi.l #$100, d2 */
    push_long(m, r, 0x0006212Au);                                   /* 0x062124 jsr $29b76.l */
    if (Gl_029B76(m, r) < 0) return -1;

    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x06212A move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x000Cu);                                /* 0x06212E move.l $c(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x0010u);                                /* 0x062132 move.l $10(a4), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));             /* 0x06213C move.w $46(a4), d3 */
    r->a[0] = 0x000C30A6u;                                          /* 0x062140 lea.l $c30a6.l, a0 */
    push_long(m, r, 0x0006214Cu);                                   /* 0x062146 jsr $2bc2c.l */
    if (Gl_02BC2C(m, r) < 0) return -1;
    r->a[7] += 4u;                                                  /* 0x06214C rts */
    return 0;
}

/* ROM 0x0612CA: render one sub-part record A2 and increment index. */
static int sub_0612CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = r->a[2];
    wr32(m, a4 + 0x00A8u, r->d[3]);                                 /* 0x0612CA move.l d3, $a8(a4) */
    uint16_t d2 = (uint16_t)((rd16(m, a2 + 8u) << 3) + rd16(m, a2 + 0x0Cu)); /* 0x0612CE..0612D4 */
    r->d[2] = set_word(r->d[2], d2);
    uint32_t tbl = rd32(m, a2 + 4u);                                /* 0x0612D8 movea.l $4(a2), a0 */
    uint16_t d5 = rd16(m, tbl + (uint32_t)(int16_t)d2 * 2u);        /* 0x0612DC move.w (a0, d2.w*2), d5 */
    r->d[5] = set_word(r->d[5], d5);
    wr16(m, a4 + 0x00ACu, d5);                                      /* 0x0612E0 move.w d5, $ac(a4) */

    uint16_t d6 = rd16(m, a2);                                      /* 0x0612E4 move.w (a2), d6 */
    r->d[6] = set_word(r->d[6], d6);
    int32_t ox = (int32_t)(int16_t)rd16(m, 0x00061376u + (uint32_t)(int16_t)d6 * 2u) << 8; /* 0x0612E6..0612EE */
    int32_t oy = (int32_t)(int16_t)rd16(m, 0x00061386u + (uint32_t)(int16_t)d6 * 2u) << 8; /* 0x0612F0..0612F8 */
    uint32_t px = (uint32_t)ox + rd32(m, a4 + 0x0008u);             /* 0x0612FA add.l $8(a4), d0 */
    uint32_t py = (uint32_t)oy + rd32(m, a4 + 0x000Cu) + rd32(m, a4 + 0x00CCu); /* 0x0612FE..061302 */
    wr32(m, a4 + 0x00A0u, px);                                      /* 0x061306 move.l d0, $a0(a4) */
    wr32(m, a4 + 0x00A4u, py);                                      /* 0x06130A move.l d1, $a4(a4) */

    r->d[0] = px;
    r->d[1] = py;
    r->a[0] = 0x000C2C6Eu;                                          /* 0x06130E lea.l $c2c6e.l, a0 */
    if (rd8(m, a4 + 0x0086u) != 0u && rd32(m, a4 + 0x0010u) == 0u) { /* 0x061314..06131E */
        /* 0x061320 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[2] = rd32(m, a4 + 0x0010u) + 0x0100u;                      /* 0x061334..061338 */
    push_long(m, r, a2);                                            /* 0x06133E movem.l d7/a1-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[7]);
    push_long(m, r, 0x00061348u);                                   /* 0x061342 jsr $29b76.l */
    if (Gl_029B76(m, r) < 0) return -1;
    r->d[7] = rd32(m, r->a[7]);                                     /* 0x061348 movem.l (a7)+, d7/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->d[0] = rd32(m, a4 + 0x00A0u);                                /* 0x06134C move.l $a0(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x00A4u);                                /* 0x061350 move.l $a4(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x0010u);                                /* 0x061354 move.l $10(a4), d2 */
    r->d[3] = rd32(m, a4 + 0x00A8u);                                /* 0x061358 move.l $a8(a4), d3 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x00ACu));             /* 0x06135C move.w $ac(a4), d5 */
    r->a[0] = 0x000C2C6Eu;                                          /* 0x061360 lea.l $c2c6e.l, a0 */
    push_long(m, r, r->a[2]);                                       /* 0x061366 movem.l d7/a1-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[7]);
    push_long(m, r, 0x00061370u);                                   /* 0x06136A jsr $2bc2c.l */
    if (Gl_02BC2C(m, r) < 0) return -1;
    r->d[7] = rd32(m, r->a[7]);                                     /* 0x061370 movem.l (a7)+, d7/a1-a2 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->a[7] += 4u;                                                  /* 0x061374 rts */
    return 0;
}

/* ROM 0x061174: render all 8 boss sub-parts at A4+0x160..0x240. */
static int sub_061174(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a2 = a4 + 0x0160u;                                     /* 0x061174 lea.l $160(a4), a2 */
    uint16_t d7 = 7u;                                               /* 0x061178 moveq #$7, d7 */
    r->d[6] = 0u;                                                   /* 0x06117A moveq #$0, d6 */

    for (;;) {
        if (rd8(m, a2 + 0x000Au) == 0u) {                           /* 0x06117C tst.b $a(a2) ; bne.w $612be */
            if (rd8(m, a4 + 0x0086u) != 0u) {                       /* 0x061184 tst.b $86(a4) ; beq.w $612a6 */
                /* 0x06118C (no capture reaches it yet, not counted) */
                return -1;
            }
            uint16_t d3 = rd16(m, a4 + 0x0046u);                    /* 0x0612A6 move.w $46(a4), d3 */
            int16_t w1e = (int16_t)rd16(m, a2 + 0x001Eu);           /* 0x0612AA move.w $1e(a2), d0 */
            if (w1e >= 0) {
                /* 0x0612B0 (no capture reaches it yet, not counted) */
                w1e--;
                wr16(m, a2 + 0x001Eu, (uint16_t)w1e);
                if (w1e >= 0) d3 = 2u;
            }
            r->d[3] = set_word(r->d[3], d3);
            r->a[2] = a2;
            r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
            push_long(m, r, 0x000612BEu);                           /* 0x0612BA jsr $612ca(pc) */
            if (sub_0612CA(m, r) < 0) return -1;
            a2 = r->a[2];
            d7 = (uint16_t)r->d[7];
        }
        a2 += 0x0020u;                                              /* 0x0612BE adda.l #$20, a2 */
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x0612C4 dbra d7, $6117c */
        d7--;
    }
    r->a[2] = a2;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    r->a[7] += 4u;                                                  /* 0x0612C8 rts */
    return 0;
}

/* ROM 0x05F388: draw central engine flame sprite at A4. */
static int sub_05F388(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    if (rd8(m, a4 + 0x0156u) != 0u && (int16_t)rd16(m, a4 + 0x0134u) < 0x18) { /* 0x05F388..05F394 */
        /* 0x05F396 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    wr8(m, a4 + 0x0138u, (uint8_t)(rd8(m, a4 + 0x0138u) + 1u));    /* 0x05F398 addq.b #$1, $138(a4) */
    uint16_t w82 = (uint16_t)(rd16(m, a4 + 0x0082u) + 1u);          /* 0x05F39E addq.w #$1, $82(a4) */
    wr16(m, a4 + 0x0082u, w82);
    int16_t d5 = (int16_t)w82;
    if (d5 >= 0x30) {                                               /* 0x05F3A6 cmpi.w #$30, d5 ; bmi.b $5f3b2 */
        /* 0x05F3AC (no capture reaches it yet, not counted) */
        wr16(m, a4 + 0x0082u, 0u);
        d5 = 0;
    }
    if (d5 < 6) {                                                   /* 0x05F3B2 cmpi.w #$6, d5 ; bpl.b $5f3bc */
        d5 = 0;                                                     /* 0x05F3B8 moveq #$0, d5 */
    } else {
        /* 0x05F3BC (no capture reaches it yet, not counted) */
        d5 = (int16_t)((d5 / 6) & 7);
    }
    wr16(m, a4 + 0x00ACu, (uint16_t)d5);                            /* 0x05F3C4 move.w d5, $ac(a4) */

    uint32_t d3 = rd32(m, a4 + 0x00A8u);                            /* 0x05F3C8 move.l $a8(a4), d3 */
    uint32_t d0 = rd32(m, a4 + 0x0008u);                            /* 0x05F3CC move.l $8(a4), d0 */
    uint32_t d1 = rd32(m, a4 + 0x00A0u);                            /* 0x05F3D0 move.l $a0(a4), d1 */
    uint32_t d2 = rd32(m, a4 + 0x00A4u) + 0x0100u;                  /* 0x05F3D4..05F3D8 */
    if ((int32_t)d2 >= 0x8000) {                                    /* 0x05F3DE cmpi.l #$8000, d2 ; bmi.b $5f3ea */
        d3 = (d3 & 0xFFFF0000u) | 0x0070u;                          /* 0x05F3E6 move.w #$70, d3 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[5] = (uint32_t)(uint16_t)d5;
    r->a[0] = 0x000C3070u;                                          /* 0x05F3EA lea.l $c3070.l, a0 */
    push_long(m, r, r->d[7]);                                       /* 0x05F3F0 movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0005F3FAu);                                   /* 0x05F3F4 jsr $29bd8.l */
    if (Gl_029BD8(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]);                                     /* 0x05F3FA movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a4 + 0x00AEu, (uint16_t)r->d[4]);                       /* 0x05F3FE move.w d4, $ae(a4) */
    if (rd8(m, a4 + 0x0087u) != 0u) {                               /* 0x05F402 tst.b $87(a4) ; beq.b $5f454 */
        /* 0x05F408 (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x05F454 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x00A0u);                                /* 0x05F458 move.l $a0(a4), d1 */
    r->d[2] = rd32(m, a4 + 0x00A4u);                                /* 0x05F45C move.l $a4(a4), d2 */
    r->d[3] = rd32(m, a4 + 0x00A8u);                                /* 0x05F460 move.l $a8(a4), d3 */
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x00ACu));             /* 0x05F464 move.w $ac(a4), d5 */
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x00AEu));             /* 0x05F468 move.w $ae(a4), d4 */
    r->a[0] = 0x000C3070u;                                          /* 0x05F46C lea.l $c3070.l, a0 */
    push_long(m, r, r->d[7]);                                       /* 0x05F472 movem.l d6-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, 0x0005F47Cu);                                   /* 0x05F476 jsr $2bc88.l */
    if (Gl_02BC88(m, r) < 0) return -1;
    r->d[6] = rd32(m, r->a[7]);                                     /* 0x05F47C movem.l (a7)+, d6-d7 */
    r->d[7] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    if ((rd8(m, a4 + 0x0138u) & 1u) == 0u) {                        /* 0x05F480 btst.b #$0, $138(a4) ; bne.b $5f4c4 */
        /* 0x05F488 (no capture reaches it yet, not counted) */
        if ((int32_t)rd32(m, a4 + 0x0010u) < 0x6000) {
            return -1;
        }
    }
    r->a[7] += 4u;                                                  /* 0x05F4C4 rts */
    return 0;
}

/* Shared boss tick routine at 0x05E9BA..0x05F386. */
static int sub_05E9BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x00DCu, (uint16_t)(rd16(m, a4 + 0x00DCu) + 1u));  /* 0x05E9BA addq.w #$1, $dc(a4) */
    int32_t d0s = (int32_t)(rd32(m, a4 + 0x0060u) - rd32(m, a4 + 0x0018u)); /* 0x05E9BE..05E9C2 */
    if (d0s < 0) {                                                  /* 0x05E9C6 bpl.b $5e9d2 */
        /* 0x05E9C8 (no capture reaches it yet, not counted) */
        d0s = -d0s;
        wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) - (uint32_t)(d0s >> 6));
    } else {
        wr32(m, a4 + 0x0018u, rd32(m, a4 + 0x0018u) + (uint32_t)(d0s >> 6)); /* 0x05E9D2..05E9D4 */
    }

    int32_t d1s = (int32_t)(rd32(m, a4 + 0x0064u) - rd32(m, a4 + 0x001Cu)); /* 0x05E9D8..05E9DC */
    if (d1s < 0) {                                                  /* 0x05E9E0 bpl.b $5e9ec */
        /* 0x05E9E2 (no capture reaches it yet, not counted) */
        d1s = -d1s;
        wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) - (uint32_t)(d1s >> 6));
    } else {
        wr32(m, a4 + 0x001Cu, rd32(m, a4 + 0x001Cu) + (uint32_t)(d1s >> 6)); /* 0x05E9EC..05E9EE */
    }

    uint32_t vx = rd32(m, a4 + 0x0018u);                            /* 0x05E9F2 move.l $18(a4), d0 */
    uint32_t vy = rd32(m, a4 + 0x001Cu);                            /* 0x05E9FA move.l $1c(a4), d1 */
    uint32_t vz = rd32(m, a4 + 0x0020u);                            /* 0x05EA02 move.l $20(a4), d2 */
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + vx);              /* 0x05E9F6 add.l d0, $8(a4) */
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + vy);              /* 0x05E9FE add.l d1, $c(a4) */
    wr32(m, a4 + 0x0010u, rd32(m, a4 + 0x0010u) + vz);              /* 0x05EA06 add.l d2, $10(a4) */
    r->d[0] = vx;
    r->d[1] = vy;
    r->d[2] = vz;

    /* 0x05EA0A: $6a(a4) = 0x22FF >= 0, $132(a4) = 0, $87(a4) = 0 */
    if ((int16_t)rd16(m, a4 + 0x006Au) >= 0) {
        if (rd8(m, a4 + 0x0132u) == 0u && rd8(m, a4 + 0x0087u) != 0u) {
            /* 0x05EA22 (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x05EA84 */
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        int16_t w7c = (int16_t)rd16(m, a4 + 0x007Cu);
        if (w7c >= 0) {
            /* 0x05EA8E (no capture reaches it yet, not counted) */
            w7c--;
            wr16(m, a4 + 0x007Cu, (uint16_t)w7c);
            if (w7c >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);

        uint32_t px = rd32(m, a4 + 0x0008u) + 0xFFFFE800u;          /* 0x05EA98..05EA9C */
        px = (px & 0xFFFFFF00u) | rd8(m, a4 + 0x000Bu);             /* 0x05EAA2 move.b $b(a4), d0 */
        uint32_t py = rd32(m, a4 + 0x000Cu) + 0x00000700u;          /* 0x05EAA6..05EAAA */
        py = (py & 0xFFFFFF00u) | rd8(m, a4 + 0x000Fu);             /* 0x05EAB0 move.b $f(a4), d1 */
        uint8_t b80 = (uint8_t)(rd8(m, a4 + 0x0080u) + 4u);         /* 0x05EAB4..05EABA */
        uint16_t d5 = (uint16_t)(((int16_t)b80 >> 3) & 0x1F);       /* 0x05EABC..05EAC2 */
        r->d[0] = px;
        r->d[1] = py;
        r->d[5] = set_word(r->d[5], d5);
        r->a[0] = 0x000C2D34u;                                      /* 0x05EAC6 lea.l $c2d34.l, a0 */
        uint32_t z10 = rd32(m, a4 + 0x0010u);                       /* 0x05EACC move.l $10(a4), d2 */
        if (z10 == 0u) {
            /* 0x05EAD2 (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[2] = z10 - 0x0200u;                                    /* 0x05EADA subi.l #$200, d2 */
        push_long(m, r, 0x0005EAE6u);                               /* 0x05EAE0 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) return -1;
        if (rd8(m, a4 + 0x0132u) == 0u && rd8(m, a4 + 0x0087u) != 0u) {
            /* 0x05EAF6 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x05EBD8: $68(a4) = 0x22FF >= 0, $132(a4) = 0, $87(a4) = 0 */
    if ((int16_t)rd16(m, a4 + 0x0068u) >= 0) {
        if (rd8(m, a4 + 0x0132u) == 0u && rd8(m, a4 + 0x0087u) != 0u) {
            /* 0x05EBF0 (no capture reaches it yet, not counted) */
            return -1;
        }
        /* 0x05EC52 */
        uint16_t d3 = rd16(m, a4 + 0x0046u);
        int16_t w7a = (int16_t)rd16(m, a4 + 0x007Au);
        if (w7a >= 0) {
            /* 0x05EC5C (no capture reaches it yet, not counted) */
            w7a--;
            wr16(m, a4 + 0x007Au, (uint16_t)w7a);
            if (w7a >= 0) d3 = 2u;
        }
        r->d[3] = set_word(r->d[3], d3);

        uint32_t px = rd32(m, a4 + 0x0008u) + 0x00001800u;          /* 0x05EC66..05EC6E */
        px = (px & 0xFFFFFF00u) | rd8(m, a4 + 0x000Bu);             /* 0x05EC7A move.b $b(a4), d0 */
        uint32_t py = rd32(m, a4 + 0x000Cu) + 0x00000700u;          /* 0x05EC6A..05EC74 */
        py = (py & 0xFFFFFF00u) | rd8(m, a4 + 0x000Fu);             /* 0x05EC7E move.b $f(a4), d1 */
        uint8_t b7e = (uint8_t)(rd8(m, a4 + 0x007Eu) + 4u);         /* 0x05EC82..05EC88 */
        uint16_t d5 = (uint16_t)(((int16_t)(int8_t)b7e >> 3) & 0x1F); /* 0x05EC8A..05EC8C (note 05EC8A asr.w #3, d5) */
        r->d[0] = px;
        r->d[1] = py;
        r->d[5] = set_word(r->d[5], d5);
        r->a[0] = 0x000C2D34u;                                      /* 0x05EC90 lea.l $c2d34.l, a0 */
        uint32_t z10 = rd32(m, a4 + 0x0010u);                       /* 0x05EC96 move.l $10(a4), d2 */
        if (z10 == 0u) {
            /* 0x05EC9C (no capture reaches it yet, not counted) */
            return -1;
        }
        r->d[2] = z10 - 0x0200u;                                    /* 0x05ECA4 subi.l #$200, d2 */
        push_long(m, r, 0x0005ECB0u);                               /* 0x05ECAA jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) return -1;
        if (rd8(m, a4 + 0x0087u) != 0u && rd8(m, a4 + 0x0132u) == 0u) {
            /* 0x05ECC0 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x05EDA2 */
    if (rd8(m, a4 + 0x0132u) == 0u) {                               /* 0x05EDA2 tst.b $132(a4) ; bne.w $5eeca */
        push_long(m, r, 0x0005EDAEu);                               /* 0x05EDAA jsr $5f6fe(pc) */
        if (sub_05F6FE(m, r) < 0) return -1;
        push_long(m, r, 0x0005EDB2u);                               /* 0x05EDAE jsr $5fa6c(pc) */
        if (sub_05FA6C(m, r) < 0) return -1;
        if (rd8(m, a4 + 0x0087u) != 0u) {
            /* 0x05EDBA (no capture reaches it yet, not counted) */
            return -1;
        }
        if (rd32(m, a4 + 0x0010u) == 0u && rd8(m, a4 + 0x0132u) == 0u) {
            /* 0x05EE0A (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    /* 0x05EECA */
    push_long(m, r, 0x0005EECEu);                                   /* 0x05EECA jsr $6214e(pc) */
    if (sub_06214E(m, r) < 0) return -1;

    uint16_t d3 = rd16(m, a4 + 0x0046u);                            /* 0x05EECE move.w $46(a4), d3 */
    int16_t w3a = (int16_t)rd16(m, a4 + 0x003Au);                   /* 0x05EED2 tst.w $3a(a4) */
    if (w3a >= 0) {
        /* 0x05EED8 (no capture reaches it yet, not counted) */
        w3a--;
        wr16(m, a4 + 0x003Au, (uint16_t)w3a);
        if (w3a >= 0) d3 = 2u;
    }
    wr16(m, a4 + 0x00A0u, d3);                                      /* 0x05EEE0 move.w d3, $a0(a4) */
    r->d[3] = set_word(r->d[3], d3);

    if ((int8_t)rd8(m, a4 + 0x0157u) >= 0) {                        /* 0x05EEE4 tst.b $157(a4) ; bmi.b $5eeee */
        push_long(m, r, 0x0005EEEEu);                               /* 0x05EEEA jsr $620fa(pc) */
        if (sub_0620FA(m, r) < 0) return -1;
    }

    uint32_t d2 = rd32(m, a4 + 0x0010u);                            /* 0x05EEEE move.l $10(a4), d2 */
    if (d2 == 0u) {
        /* 0x05EEF4 (no capture reaches it yet, not counted) */
        return -1;
    }
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x00A0u));             /* 0x05EEFC move.w $a0(a4), d3 */
    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x05EF00 move.l $8(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x000Cu);                                /* 0x05EF04 move.l $c(a4), d1 */
    r->d[2] = d2;
    r->a[0] = ((int16_t)rd16(m, a4 + 0x0036u) < 0) ? 0x000C2BCCu : 0x000C2BACu; /* 0x05EF08..05EF1C */
    push_long(m, r, 0x0005EF28u);                                   /* 0x05EF14 / 0x05EF22 jsr $29b14.l */
    if (Gl_029B14(m, r) < 0) return -1;

    uint16_t d4 = (uint16_t)(r->d[4] & 0x00FFu);                    /* 0x05EF28 andi.w #$ff, d4 */
    r->d[4] = set_word(r->d[4], d4);
    wr16(m, a4 + 0x0044u, d4);                                      /* 0x05EF2C move.w d4, $44(a4) */
    wr16(m, a4 + 0x0024u, (uint16_t)r->d[0]);                       /* 0x05EF30 move.w d0, $24(a4) */
    wr16(m, a4 + 0x0026u, (uint16_t)r->d[1]);                       /* 0x05EF34 move.w d1, $26(a4) */

    r->d[0] = rd32(m, a4 + 0x0008u);                                /* 0x05EF38..05EF4C */
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, a4 + 0x0010u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x0044u));
    r->d[5] = 0u;
    r->a[0] = ((int16_t)rd16(m, a4 + 0x0036u) < 0) ? 0x000C2BCCu : 0x000C2BACu;
    push_long(m, r, 0x0005EF6Eu);                                   /* 0x05EF5A / 0x05EF68 jsr $2bbd0.l */
    if (Gl_02BBD0(m, r) < 0) return -1;

    /* 0x05EF6E..05F01E: 4 draws at 0xC2C62 / 0xC2C68 */
    d3 = rd16(m, a4 + 0x0046u);
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[3] = set_word(r->d[3], d3);
    r->d[5] = 0u;
    r->a[0] = 0x000C2C62u;
    r->d[2] = rd32(m, a4 + 0x0010u) + 0x0100u;
    push_long(m, r, 0x0005EF9Au);                                   /* 0x05EF94 jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0) return -1;

    d3 = rd16(m, a4 + 0x0046u);
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[3] = set_word(r->d[3], d3);
    r->d[5] = 0u;
    r->a[0] = 0x000C2C62u;
    r->d[2] = rd32(m, a4 + 0x0010u) + 0x0100u;
    push_long(m, r, 0x0005EFC6u);                                   /* 0x05EFC0 jsr $2bb74.l */
    if (Gl_02BB74(m, r) < 0) return -1;

    d3 = rd16(m, a4 + 0x0046u);
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[3] = set_word(r->d[3], d3);
    r->d[5] = 0u;
    r->a[0] = 0x000C2C68u;
    r->d[2] = rd32(m, a4 + 0x0010u) + 0x0100u;
    push_long(m, r, 0x0005EFF2u);                                   /* 0x05EFEC jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0) return -1;

    d3 = rd16(m, a4 + 0x0046u);
    if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    r->d[3] = set_word(r->d[3], d3);
    r->d[5] = 0u;
    r->a[0] = 0x000C2C68u;
    r->d[2] = rd32(m, a4 + 0x0010u) + 0x0100u;
    push_long(m, r, 0x0005F01Eu);                                   /* 0x05F018 jsr $2bb74.l */
    if (Gl_02BB74(m, r) < 0) return -1;

    /* 0x05F01E..05F06C: $270(a4)==0, $98(a4)==0, $157(a4)==0, $133(a4)==0 */
    if (rd8(m, a4 + 0x0270u) == 0u && rd8(m, a4 + 0x0098u) == 0u
        && (int8_t)rd8(m, a4 + 0x0157u) >= 0 && rd8(m, a4 + 0x0133u) == 0u) {
        d3 = rd16(m, a4 + 0x0046u);
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;
        r->d[3] = set_word(r->d[3], d3);
        wr32(m, a4 + 0x00A8u, r->d[3]);                             /* 0x05F078 move.l d3, $a8(a4) */
        uint16_t d7 = 7u;                                           /* 0x05F07C moveq #$7, d7 */
        uint16_t d6 = 0u;                                           /* 0x05F07E moveq #$0, d6 */
        for (;;) {
            d6++;                                                   /* 0x05F080 addq.w #$1, d6 */
            if (rd8(m, a4 + 0x0156u) != 0u) {                       /* 0x05F082 tst.b $156(a4) ; beq.b $5f09a */
                /* 0x05F088 (no capture reaches it yet, not counted) */
                if ((int16_t)rd16(m, a4 + 0x0134u) < (int16_t)rd16(m, 0x0005F1B0u + (uint32_t)d7 * 2u)) {
                    goto L_5F184;
                }
            }
            int32_t sd0 = ((int32_t)rd32(m, a4 + 0x0094u) >> 3) * (int32_t)(uint32_t)d6; /* 0x05F09A..05F0A0 */
            d2 = (uint32_t)sd0 + rd32(m, a4 + 0x0010u) + 0x0100u;   /* 0x05F0A2..05F0A6 */
            wr32(m, a4 + 0x00A4u, d2);                              /* 0x05F0AE move.l d0, $a4(a4) */
            int32_t sd1 = ((int32_t)rd32(m, a4 + 0x0090u) >> 3) * (int32_t)(uint32_t)d6; /* 0x05F0BC..05F0C2 */
            uint32_t y1 = rd32(m, a4 + 0x000Cu) - 0x1040u - (uint32_t)sd1; /* 0x05F0B2..05F0C4 */
            y1 = (y1 & 0xFFFFFF00u) | rd8(m, a4 + 0x000Fu);         /* 0x05F0C6 move.b $f(a4), d1 */
            wr32(m, a4 + 0x00A0u, y1);                              /* 0x05F0CA move.l d1, $a0(a4) */
            d3 = rd32(m, a4 + 0x00A8u);                             /* 0x05F0CE move.l $a8(a4), d3 */
            uint32_t x0 = rd32(m, a4 + 0x0008u) & 0xFFFFFF00u;      /* 0x05F0D2..05F0D6 */
            r->d[0] = x0;
            r->d[1] = y1;
            r->d[2] = d2;
            r->d[3] = d3;
            if (d7 == 0u) {                                         /* 0x05F0D8 tst.w d7 ; bne.b $5f0e4 */
                r->d[6] = set_word(r->d[6], d6);
                r->d[7] = set_word(r->d[7], d7);
                push_long(m, r, 0x0005F0E0u);                       /* 0x05F0DC jsr $5f388(pc) */
                if (sub_05F388(m, r) < 0) return -1;
                d6 = (uint16_t)r->d[6];
                d7 = (uint16_t)r->d[7];
                goto L_5F184;
            }
            if ((int32_t)d2 >= 0x8000) {                            /* 0x05F0E4 cmpi.l #$8000, d2 ; bmi.b $5f0f0 */
                d3 = (d3 & 0xFFFF0000u) | 0x0070u;                  /* 0x05F0EC move.w #$70, d3 */
                r->d[3] = d3;
            }
            r->a[0] = 0x000C30A0u;                                  /* 0x05F0F0 lea.l $c30a0.l, a0 */
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);          /* 0x05F0F6 movem.l d6-d7, -(a7) */
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
            push_long(m, r, 0x0005F100u);                           /* 0x05F0FA jsr $29ab2.l */
            if (Gl_029AB2(m, r) < 0) return -1;
            d6 = (uint16_t)rd32(m, r->a[7]);                        /* 0x05F100 movem.l (a7)+, d6-d7 */
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            r->d[0] = rd32(m, a4 + 0x0008u);                        /* 0x05F104 move.l $8(a4), d0 */
            r->d[1] = rd32(m, a4 + 0x00A0u);                        /* 0x05F108 move.l $a0(a4), d1 */
            r->d[2] = rd32(m, a4 + 0x00A4u);                        /* 0x05F10C move.l $a4(a4), d2 */
            r->d[3] = rd32(m, a4 + 0x00A8u);                        /* 0x05F110 move.l $a8(a4), d3 */
            r->a[0] = 0x000C30A0u;                                  /* 0x05F114 lea.l $c30a0.l, a0 */
            r->d[5] = 0u;                                           /* 0x05F11A moveq #$0, d5 */
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);          /* 0x05F11C movem.l d6-d7, -(a7) */
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
            push_long(m, r, 0x0005F126u);                           /* 0x05F120 jsr $2bb74.l */
            if (Gl_02BB74(m, r) < 0) return -1;
            d6 = (uint16_t)rd32(m, r->a[7]);                        /* 0x05F126 movem.l (a7)+, d6-d7 */
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            if (rd8(m, a4 + 0x0156u) != 0u) {
                /* 0x05F130 (no capture reaches it yet, not counted) */
                return -1;
            }
L_5F184:
            if (d7 == 0u) { d7 = 0xFFFFu; break; }                  /* 0x05F184 dbra d7, $5f080 */
            d7--;
        }
        r->d[6] = set_word(r->d[6], d6);
        r->d[7] = set_word(r->d[7], d7);
    }

    /* 0x05F216: two 6-iteration loops */
    uint16_t d7 = 5u;                                               /* 0x05F216 moveq #$5, d7 */
    uint16_t d6 = 0u;                                               /* 0x05F218 moveq #$0, d6 */
    for (;;) {
        uint16_t d5 = d6;                                           /* 0x05F21A move.w d6, d5 */
        d6++;                                                       /* 0x05F21C addq.w #$1, d6 */
        uint32_t x = rd32(m, a4 + 0x0008u) + 0xFFFFC300u;           /* 0x05F21E..05F222 */
        uint32_t y = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;           /* 0x05F228..05F22C */
        uint32_t step = (0x2800u / 6u) * (uint32_t)d6;              /* 0x05F236..05F246 */
        uint32_t z = rd32(m, a4 + 0x0010u) - step;                  /* 0x05F232..05F248 */
        wr32(m, a4 + 0x00A0u, z);                                   /* 0x05F24A move.l d2, $a0(a4) */
        d3 = rd16(m, a4 + 0x0046u);                                 /* 0x05F24E move.w $46(a4), d3 */
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;           /* 0x05F252..05F258 */
        wr16(m, a4 + 0x00A4u, d3);                                  /* 0x05F25A move.w d3, $a4(a4) */
        wr16(m, a4 + 0x00A6u, d5);                                  /* 0x05F25E move.w d5, $a6(a4) */
        if (rd16(m, a4 + 0x0046u) == 0x0070u && (int32_t)z < 0x8000) { /* 0x05F262..05F270 */
            d3 = 0x0030u;                                           /* 0x05F272 move.w #$30, d3 */
        }
        r->d[0] = x;
        r->d[1] = y;
        r->d[2] = z;
        r->d[3] = set_word(r->d[3], d3);
        r->d[5] = set_word(r->d[5], d5);
        r->a[0] = 0x000C2C3Eu;                                      /* 0x05F276 lea.l $c2c3e.l, a0 */
        push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);              /* 0x05F27C movem.l d6-d7, -(a7) */
        push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
        push_long(m, r, 0x0005F286u);                               /* 0x05F280 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) return -1;
        d6 = (uint16_t)rd32(m, r->a[7]);
        d7 = (uint16_t)rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        if (d6 == 1u) {                                             /* 0x05F28A cmpi.w #$1, d6 ; bne.b $5f2c8 */
            r->d[0] = rd32(m, a4 + 0x0008u) + 0xFFFFC300u;          /* 0x05F290..05F294 */
            r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;          /* 0x05F29A..05F29E */
            int32_t z2 = (int32_t)rd32(m, a4 + 0x00A0u);            /* 0x05F2A4 move.l $a0(a4), d2 */
            r->d[2] = (z2 < 0) ? 0u : (uint32_t)z2;                 /* 0x05F2A8..05F2AA */
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x00A4u));     /* 0x05F2AC move.w $a4(a4), d3 */
            r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x00A6u));     /* 0x05F2B0 move.w $a6(a4), d5 */
            r->a[0] = 0x000C2C3Eu;                                  /* 0x05F2B4 lea.l $c2c3e.l, a0 */
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);          /* 0x05F2BA movem.l d6-d7, -(a7) */
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
            push_long(m, r, 0x0005F2C4u);                           /* 0x05F2BE jsr $2bc88.l */
            if (Gl_02BC88(m, r) < 0) return -1;
            d6 = (uint16_t)rd32(m, r->a[7]);
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x05F2C8 dbra d7, $5f21a */
        d7--;
    }

    d7 = 5u;                                                        /* 0x05F2CC moveq #$5, d7 */
    d6 = 0u;                                                        /* 0x05F2CE moveq #$0, d6 */
    for (;;) {
        uint16_t d5 = d6;                                           /* 0x05F2D0 move.w d6, d5 */
        d6++;                                                       /* 0x05F2D2 addq.w #$1, d6 */
        uint32_t x = rd32(m, a4 + 0x0008u) + 0x00003D00u;           /* 0x05F2D4..05F2D8 */
        uint32_t y = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;           /* 0x05F2DE..05F2E2 */
        uint32_t step = (0x2800u / 6u) * (uint32_t)d6;              /* 0x05F2EC..05F2FC */
        uint32_t z = rd32(m, a4 + 0x0010u) - step;                  /* 0x05F2E8..05F2FE */
        wr32(m, a4 + 0x00A0u, z);                                   /* 0x05F300 move.l d2, $a0(a4) */
        d3 = rd16(m, a4 + 0x0046u);                                 /* 0x05F304 move.w $46(a4), d3 */
        if ((int16_t)rd16(m, a4 + 0x003Au) >= 0) d3 = 2u;           /* 0x05F308..05F30E */
        wr16(m, a4 + 0x00A4u, d3);                                  /* 0x05F310 move.w d3, $a4(a4) */
        wr16(m, a4 + 0x00A6u, d5);                                  /* 0x05F314 move.w d5, $a6(a4) */
        if (rd16(m, a4 + 0x0046u) == 0x0070u && (int32_t)z < 0x8000) {
            d3 = 0x0030u;                                           /* 0x05F328 move.w #$30, d3 */
        }
        r->d[0] = x;
        r->d[1] = y;
        r->d[2] = z;
        r->d[3] = set_word(r->d[3], d3);
        r->d[5] = set_word(r->d[5], d5);
        r->a[0] = 0x000C2C3Eu;                                      /* 0x05F32C lea.l $c2c3e.l, a0 */
        push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);              /* 0x05F332 movem.l d6-d7, -(a7) */
        push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
        push_long(m, r, 0x0005F33Cu);                               /* 0x05F336 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0) return -1;
        d6 = (uint16_t)rd32(m, r->a[7]);
        d7 = (uint16_t)rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;

        if (d6 == 1u) {                                             /* 0x05F340 cmpi.w #$1, d6 ; bne.b $5f37e */
            r->d[0] = rd32(m, a4 + 0x0008u) + 0x00003D00u;
            r->d[1] = rd32(m, a4 + 0x000Cu) + 0xFFFFD600u;
            int32_t z2 = (int32_t)rd32(m, a4 + 0x00A0u);
            r->d[2] = (z2 < 0) ? 0u : (uint32_t)z2;
            r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x00A4u));
            r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x00A6u));
            r->a[0] = 0x000C2C3Eu;
            push_long(m, r, (r->d[7] & 0xFFFF0000u) | d7);
            push_long(m, r, (r->d[6] & 0xFFFF0000u) | d6);
            push_long(m, r, 0x0005F37Au);                           /* 0x05F374 jsr $2bc88.l */
            if (Gl_02BC88(m, r) < 0) return -1;
            d6 = (uint16_t)rd32(m, r->a[7]);
            d7 = (uint16_t)rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }
        if (d7 == 0u) { d7 = 0xFFFFu; break; }                      /* 0x05F37E dbra d7, $5f2d0 */
        d7--;
    }
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);

    push_long(m, r, 0x0005F386u);                                   /* 0x05F382 jsr $61174(pc) */
    if (sub_061174(m, r) < 0) return -1;
    r->a[7] += 4u;                                                  /* 0x05F386 rts */
    return 0;
}



/* ROM 0x03A8EA: pick nearest active player object into A1 (world-space coords). */
static int sub_03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x0008u);                            /* 0x03A8EA movem.l $8(a4), d0-d1 */
    uint32_t d1 = rd32(m, a4 + 0x000Cu);
    r->d[0] = d0;
    r->d[1] = d1;

    uint8_t d4 = rd8(m, a5 - 0x34EEu);                              /* 0x03A8F0 move.b -$34ee(a5), d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u || (d4 & 0x02u) == 0u) {                           /* 0x03A8F4..03A8FA */
        r->a[1] = a5 - 0x34ECu;                                     /* 0x03A92A lea.l -$34ec(a5), a1 */
        r->a[7] += 4u;                                              /* 0x03A92E rts */
        return 0;
    }
    if ((d4 & 0x01u) == 0u) {                                       /* 0x03A8FC..03A900 */
        /* 0x03A930 (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    push_long(m, r, d1);                                            /* 0x03A902 movem.l d0-d1, -(a7) */
    push_long(m, r, d0);
    r->d[2] = rd32(m, a5 - 0x34E4u);                                /* 0x03A906 movem.l -$34e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x34E0u);
    push_long(m, r, 0x0003A912u);                                   /* 0x03A90C jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return -1;
    uint16_t dist0 = (uint16_t)r->d[1];                             /* 0x03A912 move.w d1, d4 */
    r->d[4] = set_word(r->d[4], dist0);

    r->d[0] = rd32(m, r->a[7]);                                     /* 0x03A914 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[2] = rd32(m, a5 - 0x33E4u);                                /* 0x03A918 movem.l -$33e4(a5), d2-d3 */
    r->d[3] = rd32(m, a5 - 0x33E0u);
    push_long(m, r, 0x0003A924u);                                   /* 0x03A91E jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] <= dist0) {                               /* 0x03A924 cmp.w d4, d1 ; bls.b $3a930 */
        /* 0x03A930 (no capture reaches it yet, not counted) */
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    r->d[1] = set_word(r->d[1], dist0);                             /* 0x03A928 move.w d4, d1 */
    r->a[1] = a5 - 0x34ECu;                                         /* 0x03A92A lea.l -$34ec(a5), a1 */
    r->a[7] += 4u;                                                  /* 0x03A92E rts */
    return 0;
}

/* The object runner enters the saved callback at A4+4 on subsequent ticks.
   These segments end at the transfer to the shared boss update. */
static int boss_phase(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x05D346u: goto L_05D346;
    case 0x05D3CCu: goto L_05D3CC;
    case 0x05D436u: goto L_05D436;
    case 0x05D4B4u: goto L_05D4B4;
    case 0x05D4EAu: goto L_05D4EA;
    case 0x05D59Au: goto L_05D59A;
    case 0x05D5E0u: goto L_05D5E0;
    case 0x05D602u: goto L_05D602;
    case 0x05D620u: goto L_05D620;
    case 0x05D62Eu: goto L_05D62E;
    case 0x05D78Cu: goto L_05D78C;
    case 0x05D7ECu: goto L_05D7EC;
    case 0x05D82Cu: goto L_05D82C;
    case 0x05D85Eu: goto L_05D85E;
    }
    wr32(m, r->a[4] + 0x90u, 0x5000u);                                   /* 0x05D144 */
    wr32(m, r->a[4] + 0x94u, 0x3000u);                                   /* 0x05D14C */
    wr16(m, r->a[4] + 0x36u, 0x37FFu);                                   /* 0x05D154 */
    wr16(m, r->a[4] + 0xFAu, 0x37FFu);                                   /* 0x05D15A */
    wr32(m, r->a[4] + 0xFCu, 0x62198u);                                  /* 0x05D160 */
    r->a[0] = 0x5D0AEu;                                                  /* 0x05D168 */
    r->d[0] = set_word(r->d[0], 0x5C04u);                                /* 0x05D16C */
    r->d[1] = 0xEu;                                                      /* 0x05D170 */
    push_long(m, r, 0x05D178u);                                          /* 0x05D172 */
    if (Gl_002C50(m, r) < 0) return -1;
    r->a[0] = 0x5D0CCu;                                                  /* 0x05D178 */
    r->d[0] = set_word(r->d[0], 0x5C44u);                                /* 0x05D17C */
    r->d[1] = 0xEu;                                                      /* 0x05D180 */
    push_long(m, r, 0x05D188u);                                          /* 0x05D182 */
    if (Gl_002C50(m, r) < 0) return -1;
    r->a[0] = 0x5D0AEu;                                                  /* 0x05D188 */
    r->d[0] = set_word(r->d[0], 0x4C04u);                                /* 0x05D18C */
    r->d[1] = 0xEu;                                                      /* 0x05D190 */
    push_long(m, r, 0x05D198u);                                          /* 0x05D192 */
    if (Gl_002C50(m, r) < 0) return -1;
    r->a[0] = 0x5D0CCu;                                                  /* 0x05D198 */
    r->d[0] = set_word(r->d[0], 0x4C44u);                                /* 0x05D19C */
    r->d[1] = 0xEu;                                                      /* 0x05D1A0 */
    push_long(m, r, 0x05D1A8u);                                          /* 0x05D1A2 */
    if (Gl_002C50(m, r) < 0) return -1;
    r->a[0] = 0x5D126u;                                                  /* 0x05D1A8 */
    r->d[0] = set_word(r->d[0], 0x4604u);                                /* 0x05D1AC */
    r->d[1] = 0xEu;                                                      /* 0x05D1B0 */
    push_long(m, r, 0x05D1B8u);                                          /* 0x05D1B2 */
    if (Gl_002C50(m, r) < 0) return -1;
    r->a[0] = 0x5D0AEu;                                                  /* 0x05D1B8 */
    r->d[2] = set_word(r->d[2], 0x80u);                                  /* 0x05D1BC */
    r->d[0] = set_word(r->d[0], 0x5C44u);                                /* 0x05D1C0 */
    r->d[1] = 0xEu;                                                      /* 0x05D1C4 */
    push_long(m, r, 0x05D1CCu);                                          /* 0x05D1C6 */
    if (Gl_002CCA(m, r) < 0) return -1;
    wr16(m, r->a[4] + 0x128u, 0);                                        /* 0x05D1CC */
    wr16(m, r->a[4] + 0x12Cu, 0x80u);                                    /* 0x05D1D0 */
    wr16(m, r->a[4] + 0x46u, 0x70u);                                     /* 0x05D1D6 */
    wr16(m, r->a[4] + 0x134u, 0x24u);                                    /* 0x05D1DC */
    wr16(m, r->a[4] + 0xBAu, 0x40u);                                     /* 0x05D1E2 */
    wr32(m, r->a[4] + 0x10u, 0x14000u);                                  /* 0x05D1E8 */
    wr32(m, r->a[4] + 0xCu, 0x5800u);                                    /* 0x05D1F0 */
    r->d[0] = 0x0u;                                                      /* 0x05D1F8 */
    wr32(m, r->a[4] + 0x8u, r->d[0]);                                    /* 0x05D1FA */
    wr32(m, r->a[4] + 0x18u, r->d[0]);                                   /* 0x05D1FE */
    wr32(m, r->a[4] + 0x1Cu, r->d[0]);                                   /* 0x05D202 */
    wr32(m, r->a[4] + 0x20u, r->d[0]);                                   /* 0x05D206 */
    wr32(m, r->a[4] + 0x3Cu, r->d[0]);                                   /* 0x05D20A */
    wr16(m, r->a[4] + 0x27Cu, r->d[0]);                                  /* 0x05D20E */
    wr16(m, r->a[4] + 0x26Eu, r->d[0]);                                  /* 0x05D212 */
    wr16(m, r->a[4] + 0x26Cu, r->d[0]);                                  /* 0x05D216 */
    wr16(m, r->a[4] + 0xD4u, r->d[0]);                                   /* 0x05D21A */
    wr16(m, r->a[4] + 0xD6u, r->d[0]);                                   /* 0x05D21E */
    wr16(m, r->a[4] + 0xD0u, r->d[0]);                                   /* 0x05D222 */
    wr16(m, r->a[4] + 0xD2u, r->d[0]);                                   /* 0x05D226 */
    wr16(m, r->a[4] + 0x124u, r->d[0]);                                  /* 0x05D22A */
    wr16(m, r->a[4] + 0x130u, r->d[0]);                                  /* 0x05D22E */
    wr16(m, r->a[4] + 0x132u, r->d[0]);                                  /* 0x05D232 */
    wr16(m, r->a[4] + 0x272u, r->d[0]);                                  /* 0x05D236 */
    wr16(m, r->a[4] + 0x78u, r->d[0]);                                   /* 0x05D23A */
    wr16(m, r->a[4] + 0x9Cu, r->d[0]);                                   /* 0x05D23E */
    wr16(m, r->a[4] + 0x9Eu, r->d[0]);                                   /* 0x05D242 */
    wr16(m, r->a[4] + 0xE6u, r->d[0]);                                   /* 0x05D246 */
    wr16(m, r->a[4] + 0xD8u, r->d[0]);                                   /* 0x05D24A */
    wr16(m, r->a[4] + 0x3Au, 0xFFFFu);                                   /* 0x05D24E */
    wr32(m, r->a[4] + 0x60u, r->d[0]);                                   /* 0x05D254 */
    wr32(m, r->a[4] + 0x64u, r->d[0]);                                   /* 0x05D258 */
    wr16(m, r->a[4] + 0x82u, r->d[0]);                                   /* 0x05D25C */
    wr32(m, r->a[4] + 0xCCu, r->d[0]);                                   /* 0x05D260 */
    wr16(m, r->a[4] + 0x8Au, r->d[0]);                                   /* 0x05D264 */
    wr32(m, r->a[4] + 0x6Cu, r->d[0]);                                   /* 0x05D268 */
    wr32(m, r->a[4] + 0x70u, r->d[0]);                                   /* 0x05D26C */
    wr16(m, r->a[4] + 0x136u, r->d[0]);                                  /* 0x05D270 */
    wr16(m, r->a[4] + 0x14Eu, r->d[0]);                                  /* 0x05D274 */
    wr16(m, r->a[4] + 0x15Eu, r->d[0]);                                  /* 0x05D278 */
    wr16(m, r->a[4] + 0x15Cu, r->d[0]);                                  /* 0x05D27C */
    wr16(m, r->a[4] + 0x264u, r->d[0]);                                  /* 0x05D280 */
    wr16(m, r->a[4] + 0x68u, 0x22FFu);                                   /* 0x05D284 */
    wr16(m, r->a[4] + 0x6Au, 0x22FFu);                                   /* 0x05D28A */
    wr16(m, r->a[4] + 0x7Au, 0xFFFFu);                                   /* 0x05D290 */
    wr16(m, r->a[4] + 0x7Cu, 0xFFFFu);                                   /* 0x05D296 */
    wr16(m, r->a[4] + 0x154u, 0xFFFFu);                                  /* 0x05D29C */
    wr16(m, r->a[4] + 0x7Eu, 0x4000u);                                   /* 0x05D2A2 */
    wr16(m, r->a[4] + 0x80u, 0x4000u);                                   /* 0x05D2A8 */
    wr16(m, r->a[4] + 0x270u, r->d[0]);                                  /* 0x05D2AE */
    wr16(m, r->a[4] + 0x84u, r->d[0]);                                   /* 0x05D2B2 */
    wr16(m, r->a[4] + 0x86u, r->d[0]);                                   /* 0x05D2B6 */
    wr16(m, r->a[4] + 0x98u, r->d[0]);                                   /* 0x05D2BA */
    wr16(m, r->a[4] + 0xE2u, r->d[0]);                                   /* 0x05D2BE */
    wr16(m, r->a[4] + 0xE8u, r->d[0]);                                   /* 0x05D2C2 */
    wr16(m, r->a[4] + 0xEAu, r->d[0]);                                   /* 0x05D2C6 */
    wr16(m, r->a[4] + 0xECu, r->d[0]);                                   /* 0x05D2CA */
    wr16(m, r->a[4] + 0xEEu, r->d[0]);                                   /* 0x05D2CE */
    wr16(m, r->a[4] + 0x76u, r->d[0]);                                   /* 0x05D2D2 */
    wr16(m, r->a[4] + 0x74u, r->d[0]);                                   /* 0x05D2D6 */
    wr16(m, r->a[4] + 0x282u, r->d[0]);                                  /* 0x05D2DA */
    wr16(m, r->a[4] + 0x280u, r->d[0]);                                  /* 0x05D2DE */
    wr16(m, r->a[4] + 0x284u, r->d[0]);                                  /* 0x05D2E2 */
    wr16(m, r->a[4] + 0x286u, r->d[0]);                                  /* 0x05D2E6 */
    wr16(m, r->a[4] + 0xF8u, r->d[0]);                                   /* 0x05D2EA */
    wr16(m, r->a[4] + 0x156u, r->d[0]);                                  /* 0x05D2EE */
    wr16(m, r->a[4] + 0x158u, r->d[0]);                                  /* 0x05D2F2 */
    wr16(m, r->a[4] + 0x28Au, 0);                                        /* 0x05D2F6 */
    wr16(m, r->a[4] + 0xDCu, 0);                                         /* 0x05D2FA */
    wr16(m, r->a[4] + 0xDEu, 0);                                         /* 0x05D2FE */
    wr16(m, r->a[4] + 0x28Cu, 0);                                        /* 0x05D302 */
    wr16(m, r->a[4] + 0x28Eu, 0x8u);                                     /* 0x05D306 */
    push_long(m, r, 0x05D310u);                                          /* 0x05D30C */
    if (sub_0609D0(m, r) < 0) return -1;
    push_long(m, r, 0x05D314u);                                          /* 0x05D310 */
    if (sub_062EB8(m, r) < 0) return -1;
    wr32(m, r->a[4] + 0x4u, 0x5D346u);                                   /* 0x05D314 */
    wr32(m, r->a[4] + 0x60u, 0);                                         /* 0x05D31C */
    wr32(m, r->a[4] + 0x64u, 0x80u);                                     /* 0x05D320 */
    wr32(m, r->a[4] + 0x20u, 0xFFFFFF40u);                               /* 0x05D328 */
    r->a[0] = 0x62198u;                                                  /* 0x05D330 */
    r->d[0] = set_word(r->d[0], 0x4B84u);                                /* 0x05D334 */
    r->d[1] = set_word(r->d[1], 0xEu);                                   /* 0x05D338 */
    push_long(m, r, 0x05D342u);                                          /* 0x05D33C */
    if (Gl_002C50(m, r) < 0) return -1;
    wr16(m, r->a[4] + 0x12Cu, 0);                                        /* 0x05D342 */

    /* Approach and alternate palette banks. */
L_05D346:
    if ((int16_t)(rd16(m, r->a[4] + 0x26u) - 0x80u) < 0) goto L_05D352;  /* 0x05D346..0x05D34C */
    wr32(m, r->a[4] + 0x64u, 0);                                         /* 0x05D34E */
L_05D352:
    if ((int32_t)(rd32(m, r->a[4] + 0x10u) - 0x8000u) < 0) goto L_05D3B8; /* 0x05D352..0x05D35A */
    wr8(m, r->a[4] + 0x12Cu, rd8(m, r->a[4] + 0x12Cu) + 0x1u);           /* 0x05D35C */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x12Cu)); /* 0x05D360 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] & 0x7u);       /* 0x05D364 */
    if ((uint8_t)r->d[0] != 0) { r->pc = 0x05E9BAu; return 0; }          /* 0x05D368 */
    r->a[0] = 0x5D0EAu;                                                  /* 0x05D36C */
    r->d[0] = set_word(r->d[0], 0x5C04u);                                /* 0x05D370 */
    r->d[1] = 0xEu;                                                      /* 0x05D374 */
    r->d[2] = 0x1u;                                                      /* 0x05D376 */
    push_long(m, r, 0x05D37Eu);                                          /* 0x05D378 */
    if (Gl_002CCA(m, r) < 0) return -1;
    r->a[0] = 0x5D108u;                                                  /* 0x05D37E */
    r->d[0] = set_word(r->d[0], 0x5C44u);                                /* 0x05D382 */
    r->d[1] = 0xEu;                                                      /* 0x05D386 */
    r->d[2] = 0x1u;                                                      /* 0x05D388 */
    push_long(m, r, 0x05D390u);                                          /* 0x05D38A */
    if (Gl_002CCA(m, r) < 0) return -1;
    r->a[0] = 0x5D0EAu;                                                  /* 0x05D390 */
    r->d[0] = set_word(r->d[0], 0x4C04u);                                /* 0x05D394 */
    r->d[1] = 0xEu;                                                      /* 0x05D398 */
    r->d[2] = 0x1u;                                                      /* 0x05D39A */
    push_long(m, r, 0x05D3A2u);                                          /* 0x05D39C */
    if (Gl_002CCA(m, r) < 0) return -1;
    r->a[0] = 0x5D108u;                                                  /* 0x05D3A2 */
    r->d[0] = set_word(r->d[0], 0x4C44u);                                /* 0x05D3A6 */
    r->d[1] = 0xEu;                                                      /* 0x05D3AA */
    r->d[2] = 0x1u;                                                      /* 0x05D3AC */
    push_long(m, r, 0x05D3B4u);                                          /* 0x05D3AE */
    if (Gl_002CCA(m, r) < 0) return -1;
    r->pc = 0x05E9BAu;                                      /* 0x05D3B4 */
    return 0;
L_05D3B8:
    wr16(m, r->a[4] + 0x46u, 0x30u);                                     /* 0x05D3B8 */
    wr32(m, r->a[4] + 0x4u, 0x5D3CCu);                                   /* 0x05D3BE */
    wr16(m, r->a[4] + 0xBAu, 0x80u);                                     /* 0x05D3C6 */
L_05D3CC:
    if ((int16_t)(rd16(m, r->a[4] + 0x26u) - 0x80u) < 0) goto L_05D3D8;  /* 0x05D3CC..0x05D3D2 */
    wr32(m, r->a[4] + 0x64u, 0);                                         /* 0x05D3D4 */
L_05D3D8:
    r->d[0] = 0x7E00u;                                                   /* 0x05D3D8 */
    r->d[0] = r->d[0] - 0x3000u;                                         /* 0x05D3DE */
    if ((int32_t)(r->d[0] - rd32(m, r->a[4] + 0x10u)) < 0) goto L_05D404; /* 0x05D3E4..0x05D3E8 */
    wr8(m, r->a[4] + 0x87u, 0xFF);                                       /* 0x05D3EA */
    wr32(m, r->a[4] + 0x4u, 0x5D436u);                                   /* 0x05D3EE */
    wr16(m, r->a[4] + 0xBAu, 0x2A30u);                                   /* 0x05D3F6 */
    wr16(m, r->a[4] + 0x12Cu, 0x80u);                                    /* 0x05D3FC */
    goto L_05D436;                                                       /* 0x05D402 */
L_05D404:
    r->pc = 0x05E9BAu;                                      /* 0x05D404 */
    return 0;
L_05D408:
    if ((uint8_t)(rd8(m, r->a[4] + 0x12Cu) & 1u) != 0) goto L_05D442;    /* 0x05D408..0x05D40E */
    r->a[0] = 0x5D0EAu;                                                  /* 0x05D410 */
    r->d[0] = set_word(r->d[0], 0x4C04u);                                /* 0x05D414 */
    r->d[1] = 0xEu;                                                      /* 0x05D418 */
    r->d[2] = 0x1u;                                                      /* 0x05D41A */
    push_long(m, r, 0x05D422u);                                          /* 0x05D41C */
    if (Gl_002CCA(m, r) < 0) return -1;
    r->a[0] = 0x5D108u;                                                  /* 0x05D422 */
    r->d[0] = set_word(r->d[0], 0x4C44u);                                /* 0x05D426 */
    r->d[1] = 0xEu;                                                      /* 0x05D42A */
    r->d[2] = 0x1u;                                                      /* 0x05D42C */
    push_long(m, r, 0x05D434u);                                          /* 0x05D42E */
    if (Gl_002CCA(m, r) < 0) return -1;
    goto L_05D442;                                                       /* 0x05D434 */

    /* Reduce vertical speed near the end of the descent. */
L_05D436:
    if ((int16_t)rd16(m, r->a[4] + 0x12Cu) < 0) goto L_05D442;           /* 0x05D436..0x05D43A */
    wr16(m, r->a[4] + 0x12Cu, rd16(m, r->a[4] + 0x12Cu) - 0x1u);         /* 0x05D43C */
    if ((int16_t)rd16(m, r->a[4] + 0x12Cu) >= 0) goto L_05D408;          /* 0x05D440 */
L_05D442:
    if ((int16_t)(rd16(m, r->a[4] + 0x26u) - 0x80u) < 0) goto L_05D44E;  /* 0x05D442..0x05D448 */
    wr32(m, r->a[4] + 0x64u, 0);                                         /* 0x05D44A */
L_05D44E:
    if ((int32_t)(rd32(m, r->a[4] + 0x10u) - 0x3C0u) >= 0) { r->pc = 0x05E9B0u; return 0; } /* 0x05D44E..0x05D456 */
    wr32(m, r->a[4] + 0x20u, rd32(m, r->a[4] + 0x20u) + 0x8u);           /* 0x05D45A */
    if ((int32_t)(rd32(m, r->a[4] + 0x10u) - 0x100u) >= 0) { r->pc = 0x05E9B0u; return 0; } /* 0x05D45E..0x05D466 */
    wr32(m, r->a[4] + 0x10u, 0);                                         /* 0x05D46A */
    wr32(m, r->a[4] + 0x20u, 0);                                         /* 0x05D46E */
    wr8(m, r->a[4] + 0x86u, 0xFF);                                       /* 0x05D472 */
    r->a[0] = 0x5D0EAu;                                                  /* 0x05D476 */
    r->d[0] = set_word(r->d[0], 0x4C04u);                                /* 0x05D47A */
    r->d[1] = 0xEu;                                                      /* 0x05D47E */
    push_long(m, r, 0x05D486u);                                          /* 0x05D480 */
    if (Gl_002C50(m, r) < 0) return -1;
    r->a[0] = 0x5D108u;                                                  /* 0x05D486 */
    r->d[0] = set_word(r->d[0], 0x4C44u);                                /* 0x05D48A */
    r->d[1] = 0xEu;                                                      /* 0x05D48E */
    push_long(m, r, 0x05D496u);                                          /* 0x05D490 */
    if (Gl_002C50(m, r) < 0) return -1;
    wr32(m, r->a[4] + 0x4u, 0x5D4B4u);                                   /* 0x05D496 */
    push_long(m, r, 0x62CF8u);                                           /* 0x05D49E */
    push_word(m, r, 0x1u);                                               /* 0x05D4A4 */
    push_long(m, r, 0x05D4AEu);                                          /* 0x05D4A8 */
    if (Gl_0016AA(m, r) < 0) return -1;
    r->a[7] = r->a[7] + 0x6u;                                            /* 0x05D4AE */
    wr32(m, r->a[4] + 0x64u, 0);                                         /* 0x05D4B0 */
L_05D4B4:
    wr8(m, r->a[4] + 0x76u, 0);                                          /* 0x05D4B4 */
    wr8(m, r->a[4] + 0x74u, 0);                                          /* 0x05D4B8 */
    if (rd8(m, r->a[4] + 0x7Eu) == 0xF0u) goto L_05D4C8;                 /* 0x05D4BC..0x05D4C2 */
    wr8(m, r->a[4] + 0x7Eu, rd8(m, r->a[4] + 0x7Eu) - 0x4u);             /* 0x05D4C4 */
L_05D4C8:
    wr8(m, r->a[4] + 0x80u, rd8(m, r->a[4] + 0x80u) + 0x4u);             /* 0x05D4C8 */
    if (rd8(m, r->a[4] + 0x80u) != 0xC0u) { r->pc = 0x05E9B0u; return 0; } /* 0x05D4CC..0x05D4D2 */
    wr32(m, r->a[4] + 0x4u, 0x5D4EAu);                                   /* 0x05D4D6 */
    wr32(m, r->a[4] + 0x64u, 0xFFFFFFD0u);                               /* 0x05D4DE */
    wr16(m, r->a[4] + 0x9Cu, 0);                                         /* 0x05D4E6 */

    /* Track the player and advance the paired angle table. */
L_05D4EA:
    push_long(m, r, 0x05D4F0u);                                          /* 0x05D4EA */
    if (sub_03A8EA(m, r) < 0) return -1;
    wr32(m, r->a[4] + 0x120u, r->a[1]);                                  /* 0x05D4F0 */
    wr32(m, r->a[4] + 0x60u, 0);                                         /* 0x05D4F4 */
    r->d[2] = 0x60u;                                                     /* 0x05D4F8 */
    r->d[0] = 0x0u;                                                      /* 0x05D4FA */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[4] + 0x24u));     /* 0x05D4FC */
    r->d[1] = set_word(r->d[1], r->d[0]);                                /* 0x05D500 */
    if ((int16_t)r->d[1] >= 0) goto L_05D508;                            /* 0x05D502 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x05D504 */
    r->d[2] = 0u - r->d[2];                                              /* 0x05D506 */
L_05D508:
    if ((int16_t)(r->d[0] - 0xCu) < 0) goto L_05D512;                    /* 0x05D508..0x05D50C */
    wr32(m, r->a[4] + 0x60u, r->d[2]);                                   /* 0x05D50E */
L_05D512:
    wr8(m, r->a[4] + 0x74u, 0);                                          /* 0x05D512 */
    wr8(m, r->a[4] + 0x76u, 0);                                          /* 0x05D516 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x9Cu));               /* 0x05D51A */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);                        /* 0x05D51E */
    r->d[1] = 0x5u;                                                      /* 0x05D522 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[5] - 0x5CF0u));             /* 0x05D524 */
    r->d[2] = set_word(r->d[2], (int16_t)r->d[2] >> 0x2u);               /* 0x05D528 */
    r->d[2] = set_word(r->d[2], r->d[2] & 0x3u);                         /* 0x05D52A */
    r->d[1] = set_word(r->d[1], r->d[1] - r->d[2]);                      /* 0x05D52E */
    if ((int16_t)(r->d[0] - r->d[1]) < 0) goto L_05D56E;                 /* 0x05D530..0x05D532 */
    wr8(m, r->a[4] + 0x9Du, 0);                                          /* 0x05D534 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x9Cu)); /* 0x05D538 */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);                        /* 0x05D53C */
    wr8(m, r->a[4] + 0x9Cu, rd8(m, r->a[4] + 0x9Cu) + 0x1u);             /* 0x05D540 */
    r->a[0] = 0x5D70Au;                                                  /* 0x05D544 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + 4 * (int16_t)r->d[0])); /* 0x05D548 */
    if ((int16_t)r->d[1] < 0) goto L_05D576;                             /* 0x05D54C */
    wr8(m, r->a[4] + 0x80u, r->d[1]);                                    /* 0x05D54E */
    r->d[1] = set_word(r->d[1], r->d[1] - 0x100u);                       /* 0x05D552 */
    if ((int16_t)r->d[1] >= 0) goto L_05D55C;                            /* 0x05D556 */
    wr8(m, r->a[4] + 0x76u, 0xFF);                                       /* 0x05D558 */
L_05D55C:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[0] + 2 + 4 * (int16_t)r->d[0])); /* 0x05D55C */
    wr8(m, r->a[4] + 0x7Eu, r->d[2]);                                    /* 0x05D560 */
    r->d[2] = set_word(r->d[2], r->d[2] - 0x100u);                       /* 0x05D564 */
    if ((int16_t)r->d[2] >= 0) goto L_05D56E;                            /* 0x05D568 */
    wr8(m, r->a[4] + 0x74u, 0xFF);                                       /* 0x05D56A */
L_05D56E:
    wr8(m, r->a[4] + 0x9Du, rd8(m, r->a[4] + 0x9Du) + 0x1u);             /* 0x05D56E */
    r->pc = 0x05E7E0u;                                      /* 0x05D572 */
    return 0;
L_05D576:
    wr32(m, r->a[4] + 0x4u, 0x5D59Au);                                   /* 0x05D576 */
    wr32(m, r->a[4] + 0x64u, 0xFFFFFF20u);                               /* 0x05D57E */
    wr8(m, r->a[4] + 0x26Cu, 0xFF);                                      /* 0x05D586 */
    wr8(m, r->a[4] + 0x74u, 0);                                          /* 0x05D58A */
    wr8(m, r->a[4] + 0x76u, 0);                                          /* 0x05D58E */
    wr16(m, r->a[4] + 0xD0u, 0);                                         /* 0x05D592 */
    wr16(m, r->a[4] + 0xD2u, 0);                                         /* 0x05D596 */
L_05D59A:
    if ((int16_t)(rd16(m, r->a[4] + 0x26u) - 0x28u) >= 0) goto L_05D5BE; /* 0x05D59A..0x05D5A0 */
    wr32(m, r->a[4] + 0x4u, 0x5D5E0u);                                   /* 0x05D5A2 */
    wr8(m, r->a[4] + 0x84u, 0xFF);                                       /* 0x05D5AA */
    wr32(m, r->a[4] + 0x64u, 0x40u);                                     /* 0x05D5AE */
    wr8(m, r->a[4] + 0x26Cu, 0);                                         /* 0x05D5B6 */
    goto L_05D5E0;                                                       /* 0x05D5BA */
L_05D5BE:
    wr32(m, r->a[4] + 0x60u, 0);                                         /* 0x05D5BE */
    r->d[2] = 0x60u;                                                     /* 0x05D5C2 */
    r->d[0] = 0x0u;                                                      /* 0x05D5C4 */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[4] + 0x24u));     /* 0x05D5C6 */
    if ((int16_t)r->d[0] >= 0) goto L_05D5D0;                            /* 0x05D5CA */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x05D5CC */
    r->d[2] = 0u - r->d[2];                                              /* 0x05D5CE */
L_05D5D0:
    if ((int16_t)(r->d[0] - 0x8u) < 0) { r->pc = 0x05E9B0u; return 0; }  /* 0x05D5D0..0x05D5D4 */
    wr32(m, r->a[4] + 0x60u, r->d[2]);                                   /* 0x05D5D8 */
    r->pc = 0x05E9B0u;                                      /* 0x05D5DC */
    return 0;
L_05D5E0:
    if (rd8(m, r->a[4] + 0x85u) == 0) goto L_05D69A;                     /* 0x05D5E0..0x05D5E4 */
    wr32(m, r->a[4] + 0x4u, 0x5D602u);                                   /* 0x05D5E8 */
    wr32(m, r->a[4] + 0x64u, 0x280u);                                    /* 0x05D5F0 */
    wr32(m, r->a[4] + 0x60u, 0);                                         /* 0x05D5F8 */
    wr16(m, r->a[5] - 0x5CE2u, 0x1u);                                    /* 0x05D5FC */
L_05D602:
    if ((int16_t)(rd16(m, r->a[4] + 0x26u) - 0x60u) < 0) goto L_05D69A;  /* 0x05D602..0x05D608 */
    wr32(m, r->a[4] + 0x4u, 0x5D620u);                                   /* 0x05D60C */
    wr32(m, r->a[4] + 0x64u, 0x0u);                                      /* 0x05D614 */
    wr8(m, r->a[4] + 0xE8u, 0xFF);                                       /* 0x05D61C */
L_05D620:
    if (rd8(m, r->a[4] + 0xE9u) != 0) goto L_05D69A;                     /* 0x05D620..0x05D624 */
    wr32(m, r->a[4] + 0x4u, 0x5D62Eu);                                   /* 0x05D626 */

    /* Read one byte of the 56-frame sweep. */
L_05D62E:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0xECu));               /* 0x05D62E */
    r->a[0] = 0x5D6D2u;                                                  /* 0x05D632 */
    wr8(m, r->a[4] + 0xEAu, rd8(m, r->a[0] + (int16_t)r->d[0]));         /* 0x05D636 */
    r->d[0] = set_word(r->d[0], r->d[0] + 0x1u);                         /* 0x05D63C */
    wr16(m, r->a[4] + 0xECu, r->d[0]);                                   /* 0x05D63E */
    if ((uint16_t)r->d[0] < 0x38u) goto L_05D69A;                        /* 0x05D642..0x05D646 */
    wr16(m, r->a[4] + 0x84u, 0);                                         /* 0x05D648 */
    wr16(m, r->a[4] + 0xD0u, 0);                                         /* 0x05D64C */
    wr16(m, r->a[4] + 0xD2u, 0);                                         /* 0x05D650 */
    wr16(m, r->a[4] + 0xEAu, 0);                                         /* 0x05D654 */
    wr16(m, r->a[4] + 0xECu, 0);                                         /* 0x05D658 */
    wr16(m, r->a[4] + 0xEEu, 0);                                         /* 0x05D65C */
    wr16(m, r->a[4] + 0xD6u, 0);                                         /* 0x05D660 */
    wr16(m, r->a[4] + 0xD4u, 0);                                         /* 0x05D664 */
    wr32(m, r->a[4] + 0x4u, 0x5D78Cu);                                   /* 0x05D668 */
    wr16(m, r->a[4] + 0x15Cu, 0x140u);                                   /* 0x05D670 */
    push_long(m, r, 0x05D67Au);                                          /* 0x05D676 */
    if (Gl_06265A(m, r) < 0) return -1;
    wr32(m, r->a[4] + 0x64u, 0xFFFFFF40u);                               /* 0x05D67A */
    wr8(m, r->a[4] + 0x26Cu, 0xFF);                                      /* 0x05D682 */
    wr16(m, r->a[4] + 0xE0u, 0x60u);                                     /* 0x05D686 */
    wr16(m, r->a[4] + 0xD8u, 0x1u);                                      /* 0x05D68C */
    push_long(m, r, 0x05D696u);                                          /* 0x05D692 */
    if (Gl_060AE2(m, r) < 0) return -1;
    goto L_05D78C;                                                       /* 0x05D696 */
L_05D69A:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[4] + 0x80u)); /* 0x05D69A */
    r->d[0] = set_word(r->d[0], r->d[0] & 0xFFu);                        /* 0x05D69E */
    if ((int16_t)r->d[0] <= (int16_t)0x60u) goto L_05D6AC;               /* 0x05D6A2..0x05D6A6 */
    wr8(m, r->a[4] + 0x80u, rd8(m, r->a[4] + 0x80u) - 0x2u);             /* 0x05D6A8 */
L_05D6AC:
    if ((int8_t)(rd8(m, r->a[4] + 0x7Eu) - 0x20u) >= 0) goto L_05D6B8;   /* 0x05D6AC..0x05D6B2 */
    wr8(m, r->a[4] + 0x7Eu, rd8(m, r->a[4] + 0x7Eu) + 0x2u);             /* 0x05D6B4 */
L_05D6B8:
    wr32(m, r->a[4] + 0x60u, 0);                                         /* 0x05D6B8 */
    r->d[2] = 0x60u;                                                     /* 0x05D6BC */
    r->d[0] = 0x0u;                                                      /* 0x05D6BE */
    r->d[0] = set_word(r->d[0], r->d[0] - rd16(m, r->a[4] + 0x24u));     /* 0x05D6C0 */
    if ((int16_t)r->d[0] >= 0) goto L_05D6CA;                            /* 0x05D6C4 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x05D6C6 */
    r->d[2] = 0u - r->d[2];                                              /* 0x05D6C8 */
L_05D6CA:
    wr32(m, r->a[4] + 0x60u, r->d[2]);                                   /* 0x05D6CA */
    r->pc = 0x05E9B0u;                                      /* 0x05D6CE */
    return 0;

    /* DATA 0x05D6D2-0x05D709: sweep bytes indexed at 0x05D636. */
    /* DATA 0x05D70A-0x05D78B: paired words at 0x05D548 and 0x05D55C, terminated by FFFF. */
    /* Rotate the wings, then count down to the next phase. */
L_05D78C:
    if ((int16_t)(rd16(m, r->a[4] + 0x26u) - 0x80u) < 0) goto L_05D7DE;  /* 0x05D78C..0x05D792 */
    wr32(m, r->a[4] + 0x60u, 0);                                         /* 0x05D794 */
    r->d[2] = 0xFFFFFFA0u;                                               /* 0x05D798 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x24u));               /* 0x05D79A */
    if ((int16_t)r->d[0] >= 0) goto L_05D7A4;                            /* 0x05D79E */
    r->d[2] = 0u - r->d[2];                                              /* 0x05D7A0 */
    r->d[0] = set_word(r->d[0], 0u - r->d[0]);                           /* 0x05D7A2 */
L_05D7A4:
    if ((int16_t)(r->d[0] - 0x8u) < 0) goto L_05D7AE;                    /* 0x05D7A4..0x05D7A8 */
    wr32(m, r->a[4] + 0x60u, r->d[2]);                                   /* 0x05D7AA */
L_05D7AE:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x7Eu));               /* 0x05D7AE */
    r->d[1] = set_word(r->d[1], 0x400u);                                 /* 0x05D7B2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(0xE0u);                /* 0x05D7B6 */
    push_long(m, r, 0x05D7C0u);                                          /* 0x05D7BA */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, r->a[4] + 0x7Eu, r->d[0]);                                   /* 0x05D7C0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x80u));               /* 0x05D7C4 */
    r->d[1] = set_word(r->d[1], 0x400u);                                 /* 0x05D7C8 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)(0xA0u);                /* 0x05D7CC */
    push_long(m, r, 0x05D7D6u);                                          /* 0x05D7D0 */
    if (Gl_03A982(m, r) < 0) return -1;
    wr16(m, r->a[4] + 0x80u, r->d[0]);                                   /* 0x05D7D6 */
    r->pc = 0x05E9B0u;                                      /* 0x05D7DA */
    return 0;
L_05D7DE:
    wr32(m, r->a[4] + 0x4u, 0x5D7ECu);                                   /* 0x05D7DE */
    wr16(m, r->a[4] + 0xE0u, 0x40u);                                     /* 0x05D7E6 */
L_05D7EC:
    wr16(m, r->a[4] + 0xE0u, rd16(m, r->a[4] + 0xE0u) - 0x1u);           /* 0x05D7EC */
    if ((int16_t)rd16(m, r->a[4] + 0xE0u) >= 0) goto L_05D802;           /* 0x05D7F0 */
    wr32(m, r->a[4] + 0x4u, 0x5D82Cu);                                   /* 0x05D7F2 */
    wr16(m, r->a[4] + 0xE0u, 0x20u);                                     /* 0x05D7FA */
    goto L_05D82C;                                                       /* 0x05D800 */
L_05D802:
    if ((int16_t)(rd16(m, r->a[4] + 0xE0u) - 0x10u) >= 0) goto L_05D80E; /* 0x05D802..0x05D808 */
    push_long(m, r, 0x05D80Eu);                                          /* 0x05D80A */
    if (Gl_060BB2(m, r) < 0) return -1;
L_05D80E:
    push_long(m, r, 0x05D812u);                                          /* 0x05D80E */
    if (Gl_062686(m, r) < 0) return -1;
    wr32(m, r->a[4] + 0x64u, 0);                                         /* 0x05D812 */
    if ((int16_t)(rd16(m, r->a[4] + 0x26u) - 0x58u) >= 0) { r->pc = 0x05E9B0u; return 0; } /* 0x05D816..0x05D81C */
    wr32(m, r->a[4] + 0x64u, 0xC0u);                                     /* 0x05D820 */
    r->pc = 0x05E9B0u;                                      /* 0x05D828 */
    return 0;
L_05D82C:
    wr16(m, r->a[4] + 0xE0u, rd16(m, r->a[4] + 0xE0u) - 0x1u);           /* 0x05D82C */
    if ((int16_t)rd16(m, r->a[4] + 0xE0u) >= 0) goto L_05D852;           /* 0x05D830 */
    wr32(m, r->a[4] + 0x4u, 0x5D85Eu);                                   /* 0x05D834 */
    wr16(m, r->a[4] + 0xE0u, rd16(m, r->a[4] + 0xB8u));                  /* 0x05D83C */
    wr16(m, r->a[4] + 0xE0u, rd16(m, r->a[4] + 0xE0u) + 0x23u);          /* 0x05D842 */
    wr32(m, r->a[4] + 0x64u, 0);                                         /* 0x05D848 */
    wr8(m, r->a[4] + 0x26Cu, 0);                                         /* 0x05D84C */
    goto L_05D85E;                                                       /* 0x05D850 */
L_05D852:
    push_long(m, r, 0x05D856u);                                          /* 0x05D852 */
    if (Gl_060BB2(m, r) < 0) return -1;
    push_long(m, r, 0x05D85Au);                                          /* 0x05D856 */
    if (Gl_062686(m, r) < 0) return -1;
    r->pc = 0x05E7D4u;                                      /* 0x05D85A */
    return 0;
L_05D85E:
    wr16(m, r->a[4] + 0xE0u, rd16(m, r->a[4] + 0xE0u) - 0x1u);           /* 0x05D85E */
    if ((int16_t)rd16(m, r->a[4] + 0xE0u) >= 0) { r->pc = 0x05D882u; return 0; } /* 0x05D862 */
    r->pc = 0x05D864u;
    return 0;
}

int Gl_05D144(const f3mem_t *m, f3regs_t *r)
{
    int init = r->pc < 0x05D346u || r->pc >= 0x05D864u;
    if (boss_phase(m, r) < 0) return -1;
    if (!init || r->pc != 0x05E9BAu) return 0;
    r->pc = rd32(m, r->a[7]);
    return sub_05E9BA(m, r);
}
