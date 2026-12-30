/* ROM 0x098818: reset object/task state, trigger mode sound via Pb_003C72, init palette/priority rows, and arm A5+0x30CA = 0x09887C. */
#include "pb_auto.h"

/* ROM 0x08A516: reset sorted-sprite queue count A5+0xA0C. */
static int sub_08A516(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x0A0Cu, 0u);                 /* 0x08A516 clr.w $a0c(a5) */
    r->a[7] += 4u;                                  /* 0x08A51A rts */
    return 0;
}

/* ROM 0x0989CE: reset task/object queues, register background task 0x098A0C in slot 0, and clear A5+0x30D4/30D2. */
static int sub_0989CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    wr8(m, a5 + 0x30D4u, 0u);                       /* 0x0989CE sf.b $30d4(a5) */
    push_long(m, r, 0x000989D8u);                   /* 0x0989D2 jsr $8a62a.l */
    if ((rc = Pb_08A62A(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000989DEu);                   /* 0x0989D8 jsr $8a480.l */
    if ((rc = Pb_08A480(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x000989E4u);                   /* 0x0989DE jsr $8a516.l */
    sub_08A516(m, r);

    r->d[0] = 0u;                                   /* 0x0989E4 moveq #$0, d0 */
    r->a[0] = 0x00098A0Cu;                          /* 0x0989E6 lea.l $98a0c.l, a0 */
    push_long(m, r, 0x000989F2u);                   /* 0x0989EC jsr $8a648.l */
    if ((rc = Pb_08A648(m, r)) < 0) {
        return rc;
    }

    wr16(m, a5 - 0x03F6u, 0xFFFFu);                 /* 0x0989F2 move.w #$ffff, -$3f6(a5) */
    wr16(m, a5 + 0x30D2u, 0u);                      /* 0x0989F8 clr.w $30d2(a5) */
    r->a[7] += 4u;                                  /* 0x0989FC rts */
    return 0;
}

/* ROM 0x08C2F2: fill palette-RAM words [arg0..arg1] with packed nibbles arg2..arg5. */
static int sub_08C2F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint32_t save_sp;
    uint32_t a0;
    uint16_t d0w, d1w, d6w, d7w;

    push_long(m, r, r->a[6]);                       /* 0x08C2F2 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    save_sp = a6 - 20u;                             /* 0x08C2F6 movem.l d0-d1/d6-d7/a0, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[6]);
    wr32(m, save_sp + 12u, r->d[7]);
    wr32(m, save_sp + 16u, r->a[0]);

    a0 = 0x00627600u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x08C2FA..0x08C300 */
    d0w = rd16(m, a6 + 12u);                        /* 0x08C304 move.w $c(a6), d0 */
    d1w = rd16(m, a6 + 14u);                        /* 0x08C308 move.w $e(a6), d1 */
    d0w = (uint16_t)((d0w & 0xFF0Fu) | ((d1w & 0x000Fu) << 4)); /* 0x08C30C bfins d1, d0{24:4} */
    d1w = rd16(m, a6 + 16u);                        /* 0x08C310 move.w $10(a6), d1 */
    d0w = (uint16_t)((d0w & 0xF0FFu) | ((d1w & 0x000Fu) << 8)); /* 0x08C314 bfins d1, d0{20:4} */
    d1w = rd16(m, a6 + 18u);                        /* 0x08C318 move.w $12(a6), d1 */
    d0w = (uint16_t)((d0w & 0x0FFFu) | ((d1w & 0x000Fu) << 12)); /* 0x08C31C bfins d1, d0{16:4} */

    d6w = rd16(m, a6 + 8u);                         /* 0x08C320 move.w $8(a6), d6 */
    d7w = rd16(m, a6 + 10u);                        /* 0x08C324 move.w $a(a6), d7 */
    a0 += (uint32_t)(int32_t)(int16_t)d6w * 2u;     /* 0x08C328 lea.l (a0, d6.w*2), a0 */
    d7w = (uint16_t)(d7w - d6w);                    /* 0x08C32C sub.w d6, d7 */

    for (;;) {
        wr16(m, a0, d0w);                           /* 0x08C32E move.w d0, (a0)+ */
        a0 += 2u;
        d7w--;                                      /* 0x08C330 dbra d7, $8c32e */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C334 movem.l (a7)+, d0-d1/d6-d7/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[6] = rd32(m, save_sp + 8u);
    r->d[7] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[7] = a6;                                   /* 0x08C338 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08C33A rts */
    return 0;
}

/* ROM 0x08BA40: map layer index D0.w & 3 to dirty-bit index via ROM table 0x08BA4E. */
static int sub_08BA40(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x08BA40 andi.w #$3, d0 */

    r->d[0] = rd32(m, 0x0008BA4Eu + (uint32_t)d0w * 4u); /* 0x08BA44 move.l $8ba4e(pc, d0.w*4), d0 */
    r->a[7] += 4u;                                  /* 0x08BA4C rts */
    return 0;
}

/* ROM 0x08BB36: compute priority-RAM pointer A0 for layer D0.w & 7, scroll A5-0x626, and row D1.w. */
static int sub_08BB36(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 7u);        /* 0x08BB36 andi.w #$7, d0 */
    uint32_t a0 = rd32(m, 0x0008BB4Cu + (uint32_t)d0w * 4u); /* 0x08BB3A movea.l $8bb4c(pc, d0.w*4), a0 */
    int16_t d1s = (int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x08BB42 adda.w -$626(a5), a0 */
    a0 += (uint32_t)(int32_t)d1s;                   /* 0x08BB46 adda.w d1, a0 */
    a0 += (uint32_t)(int32_t)d1s;                   /* 0x08BB48 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BB4A rts */
    return 0;
}

/* ROM 0x08C222: set low nibble of priority-RAM rows [arg1..arg2] on layer arg0 to arg3. */
static int sub_08C222(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t save_sp;
    uint32_t inner_sp;
    uint16_t d0w, d1w, d2w;
    uint32_t a0;

    push_long(m, r, r->a[6]);                       /* 0x08C222 link.w a6, #$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    save_sp = a6 - 16u;                             /* 0x08C226 movem.l d0-d2/a0, -(a7) */
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));  /* 0x08C22A move.w $8(a6), d0 */
    push_long(m, r, 0x0008C232u);                   /* 0x08C22E bsr.w $8ba40 */
    sub_08BA40(m, r);

    inner_sp = r->a[7] - 12u;                       /* 0x08C232 movem.l d0-d1/a0, -(a7) */
    r->a[7] = inner_sp;
    wr32(m, inner_sp + 0u, r->d[0]);
    wr32(m, inner_sp + 4u, r->d[1]);
    wr32(m, inner_sp + 8u, r->a[0]);

    a0 = a5 + 0x2E18u;                              /* 0x08C236 lea.l $2e18(a5), a0 */
    d0w = (uint16_t)r->d[0];
    push_word(m, r, d0w);                           /* 0x08C23A move.w d0, -(a7) */
    d0w = rd16(m, r->a[7]);                         /* 0x08C23C move.w (a7)+, d0 */
    r->a[7] += 2u;
    d1w = (uint16_t)(d0w >> 3);                     /* 0x08C23E..0x08C240 */
    a0 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x08C242 adda.w d1, a0 */
    d0w &= 7u;                                      /* 0x08C244 andi.w #$7, d0 */
    wr8(m, a0, rd8(m, a0) | (uint8_t)(1u << d0w));  /* 0x08C248 bset.b d0, (a0) */

    r->d[0] = rd32(m, inner_sp + 0u);               /* 0x08C24A movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, inner_sp + 4u);
    r->a[0] = rd32(m, inner_sp + 8u);
    r->a[7] = inner_sp + 12u;

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));  /* 0x08C24E move.w $8(a6), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a6 + 10u)); /* 0x08C252 move.w $a(a6), d1 */
    push_long(m, r, 0x0008C25Au);                   /* 0x08C256 bsr.w $8bb36 */
    sub_08BB36(m, r);

    a0 = r->a[0];
    d2w = rd16(m, a6 + 12u);                        /* 0x08C25A move.w $c(a6), d2 */
    d2w = (uint16_t)(d2w - (uint16_t)r->d[1]);      /* 0x08C25E sub.w d1, d2 */
    d0w = rd16(m, a6 + 14u);                        /* 0x08C260 move.w $e(a6), d0 */

    for (;;) {
        d1w = rd16(m, a0);                          /* 0x08C264 move.w (a0), d1 */
        d1w = (uint16_t)((d1w & 0xFFF0u) | (d0w & 0x000Fu)); /* 0x08C266 bfins d0, d1{28:4} */
        wr16(m, a0, d1w);                           /* 0x08C26A move.w d1, (a0)+ */
        a0 += 2u;
        d2w--;                                      /* 0x08C26C dbra d2, $8c264 */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C270 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[7] = a6;                                   /* 0x08C274 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08C276 rts */
    return 0;
}

int Pb_098818(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    int rc;

    push_long(m, r, 0x0009881Eu);                   /* 0x098818 jsr $989ce.l */
    if ((rc = sub_0989CE(m, r)) < 0) {
        return rc;
    }

    r->a[0] = 0x0009890Eu;                          /* 0x09881E lea.l $9890e(pc), a0 */
    d0w = rd16(m, 0x0041F776u);                     /* 0x098822 move.w $41f776.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0w * 2u)); /* 0x098828 */
    push_long(m, r, 0x00098832u);                   /* 0x09882C jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x098832 lea.l $2(a7), a7 */

    push_word(m, r, 0x0003u);                       /* 0x098836 move.w #$3, -(a7) */
    push_word(m, r, 0x000Du);                       /* 0x09883A move.w #$d, -(a7) */
    push_word(m, r, 0x000Du);                       /* 0x09883E move.w #$d, -(a7) */
    push_word(m, r, 0x000Du);                       /* 0x098842 move.w #$d, -(a7) */
    push_word(m, r, 0x00E7u);                       /* 0x098846 move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09884A move.w #$0, -(a7) */
    push_long(m, r, 0x00098854u);                   /* 0x09884E jsr $8c2f2.l */
    sub_08C2F2(m, r);
    r->a[7] += 12u;                                 /* 0x098854 lea.l $c(a7), a7 */

    push_word(m, r, 0x0005u);                       /* 0x098858 move.w #$5, -(a7) */
    push_word(m, r, 0x00E7u);                       /* 0x09885C move.w #$e7, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x098860 move.w #$0, -(a7) */
    push_word(m, r, 0x0002u);                       /* 0x098864 move.w #$2, -(a7) */
    push_long(m, r, 0x0009886Eu);                   /* 0x098868 jsr $8c222.l */
    sub_08C222(m, r);
    r->a[7] += 8u;                                  /* 0x09886E lea.l $8(a7), a7 */

    wr32(m, r->a[5] + 0x30CAu, 0x0009887Cu);        /* 0x098872 move.l #$9887c, $30ca(a5) */
    r->a[7] += 4u;                                  /* 0x09887A rts */
    return 0;
}
