/* ROM 0x0ABCE6: Draw timer/countdown warning icon sprite on screen when mode==2. */
#include "pb_auto.h"

/* ROM 0x0AE092: Look up animation frame sprite pointer A1 and palette D2 from table 0x0C80DC. */
static int pb_0AE092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    int32_t idx;
    uint16_t d2;

    a1 = 0x000C80DCu;                               /* 0x0AE092 lea.l $c80dc.l, a1 */
    idx = (int32_t)(int16_t)(r->d[2] & 0xFFFFu);
    a1 = rd32(m, a1 + (uint32_t)(idx * 4));         /* 0x0AE098 movea.l (a1, d2.w * 4), a1 */
    d2 = rd16(m, a1);                               /* 0x0AE09C move.w (a1), d2 */
    r->d[2] = set_word(r->d[2], d2);
    if (d2 == 0xFFFFu) {                            /* 0x0AE09E cmpi.w #$ffff, d2 */
        d2 = (uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x108u); /* 0x0AE0A4 (no capture reaches it yet, not counted) */
        r->d[2] = d2;
    }
    a1 += 4u;                                       /* 0x0AE0B2 adda.l #$4, a1 */
    idx = (int32_t)(int16_t)(r->d[3] & 0xFFFFu);
    a1 = rd32(m, a1 + (uint32_t)(idx * 4));         /* 0x0AE0B8 movea.l (a1, d3.w * 4), a1 */
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0AE0BC rts */
    return 0;
}

/* ROM 0x0ADF38: Adjust sprite coordinates (D0, D1) for 2P versus mode layout. */
static int pb_0ADF38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1, a2;
    uint16_t d2, d3;

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0ADF38 cmpi.w #$2, $41f76e.l */
        r->a[7] -= 16u;                             /* 0x0ADF42 movem.l d2-d3/a1-a2, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[2]);
        wr32(m, r->a[7] + 4u, r->d[3]);
        wr32(m, r->a[7] + 8u, r->a[1]);
        wr32(m, r->a[7] + 12u, r->a[2]);

        a2 = 0x000ADF8Eu;                           /* 0x0ADF46 lea.l $adf8e.l, a2 */
        d2 = (uint16_t)rd8(m, a0 + 0x3Fu);          /* 0x0ADF4C..0x0ADF4E */
        a2 += (uint32_t)(int32_t)(int16_t)(d2 << 3); /* 0x0ADF52..0x0ADF54 */
        d2 = (uint16_t)(rd16(m, 0x0041F802u) + rd16(m, a2 + 4u)); /* 0x0ADF56..0x0ADF5C */
        a1 = 0x000AF594u;                           /* 0x0ADF60 lea.l $af594.l, a1 */
        d3 = (uint16_t)rd8(m, a0 + 0x3Fu);          /* 0x0ADF66..0x0ADF68 */
        a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d3 * 4)); /* 0x0ADF6C */
        d2 = (uint16_t)(d2 - rd16(m, a1 + 8u));     /* 0x0ADF70 sub.w $8(a1), d2 */
        r->d[1] = set_word(r->d[1], (uint16_t)((r->d[1] & 0xFFFFu) + d2)); /* 0x0ADF74 add.w d2, d1 */
        if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {  /* 0x0ADF76 btst.b #$7, $41f83e.l */
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, a2))); /* 0x0ADF80 */
        } else {
            r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, a2 + 2u))); /* 0x0ADF84 */
        }

        r->d[2] = rd32(m, r->a[7] + 0u);            /* 0x0ADF88 movem.l (a7)+, d2-d3/a1-a2 */
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[2] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;
    }
    r->a[7] += 4u;                                  /* 0x0ADF8C rts */
    return 0;
}

/* ROM 0x0AE008: Add playfield scroll offset and submit sprite via 0x002A70. */
static int pb_0AE008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;                                 /* 0x0AE008 movem.l d0-d3, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, 0x0041F784u)); /* 0x0AE00C */
    r->d[0] = set_word(r->d[0], d0);
    d1 = (uint16_t)((r->d[1] & 0xFFFFu) + rd16(m, 0x0041F786u)); /* 0x0AE012 */
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)(r->d[3] & 0xFFFFu)); /* 0x0AE018 */
    push_word(m, r, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x0AE01A */
    push_word(m, r, d1);                            /* 0x0AE01C */
    push_word(m, r, d0);                            /* 0x0AE01E */
    push_word(m, r, 0u);                            /* 0x0AE020 */
    push_long(m, r, r->a[1]);                       /* 0x0AE024 */
    push_long(m, r, 0x000AE02Cu);                   /* 0x0AE026 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;                                 /* 0x0AE02C lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE030 movem.l (a7)+, d0-d3 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                  /* 0x0AE034 rts */
    return 0;
}

/* ROM 0x0ADFDE: Adjust for 2P layout via 0x0ADF38 and submit unflipped sprite via 0x0AE008. */
static int pb_0ADFDE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000ADFE2u);                   /* 0x0ADFDE bsr.w $adf38 */
    if (pb_0ADF38(m, r) < 0) return -1;

    push_long(m, r, r->d[3]);                       /* 0x0ADFE2 movem.l d3, -(a7) */
    r->d[3] &= 0xFFFFFF00u;                         /* 0x0ADFE6 clr.b d3 */
    push_long(m, r, 0x000ADFEAu);                   /* 0x0ADFE8 bsr.b $ae008 */
    if (pb_0AE008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);                     /* 0x0ADFEA movem.l (a7)+, d3 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0ADFEE rts */
    return 0;
}

int Pb_0ABCE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0, d1, d3;

    r->a[7] -= 20u;                                 /* 0x0ABCE6 movem.l a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (rd16(m, 0x0041F772u) == 2u) {               /* 0x0ABCEA..0x0ABCF2 */
        d3 = 0u;                                    /* 0x0ABCF6 clr.w d3 */
        d1 = 0u;                                    /* 0x0ABCF8 clr.w d1 */
        d0 = (uint16_t)(0x0258u - rd16(m, a0 + 0x54u)); /* 0x0ABCFA..0x0ABCFE */
        r->d[3] = set_word(r->d[3], d3);
        r->d[1] = set_word(r->d[1], d1);
        r->d[0] = set_word(r->d[0], d0);

        int matched = 0;
        for (;;) {
            d1 = (uint16_t)(d1 + 0x1Eu);            /* 0x0ABD02 addi.w #$1e, d1 */
            r->d[1] = set_word(r->d[1], d1);
            if (d0 == d1) {                         /* 0x0ABD06..0x0ABD08 */
                matched = 1;
                break;
            }
            if (d0 < d1) {                          /* 0x0ABD0A bcs.b $abd48 */
                break;
            }
            d3 = (uint16_t)(d3 + 1u);               /* 0x0ABD0C addi.w #$1, d3 */
            r->d[3] = set_word(r->d[3], d3);
            if (d3 >= 0x0Cu) {                      /* 0x0ABD10..0x0ABD14 */
                goto exit_pop;
            }
        }

        if (matched) {                              /* 0x0ABD1C */
            if (d0 == 0x1Eu || d0 == 0x5Au || d0 == 0x96u || d0 == 0xD2u || d0 == 0x10Eu) {
                push_word(m, r, 0x001Au);           /* 0x0ABD3A move.w #$1a, -(a7) */
                push_long(m, r, 0x000ABD44u);       /* 0x0ABD3E jsr $3c72.l */
                if (Pb_003C72(m, r) < 0) return -1;
                r->a[7] += 2u;                      /* 0x0ABD44 lea.l $2(a7), a7 */
            }
        }

        if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {  /* 0x0ABD48 btst.b #$7, $41f83e.l */
            d3 = (uint16_t)(d3 + 0x0Cu);            /* 0x0ABD52 addi.w #$c, d3 */
            r->d[3] = set_word(r->d[3], d3);
            d0 = 0x0080u;                           /* 0x0ABD56 move.w #$80, d0 */
        } else {
            d0 = 0xFFF0u;                           /* 0x0ABD66 move.w #$fff0, d0 */
        }
        if (rd16(m, 0x0041F76Eu) == 1u) {           /* 0x0ABD5A / 0x0ABD6A */
            d0 = (uint16_t)(d0 + 0x48u);            /* 0x0ABD74 addi.w #$48, d0 */
        }
        r->d[0] = set_word(r->d[0], d0);
        r->d[1] = set_word(r->d[1], 0x00B0u);       /* 0x0ABD78 move.w #$b0, d1 */

        uint8_t char_id = rd8(m, a0 + 0x3Fu);       /* 0x0ABD7C..0x0ABD92 */
        if (char_id == 9u || char_id == 0u || char_id == 2u) {
            r->d[2] = set_word(r->d[2], 0x001Au);   /* 0x0ABD94 move.w #$1a, d2 */
        } else {
            r->d[2] = set_word(r->d[2], 0x0037u);   /* 0x0ABD9A move.w #$37, d2 */
        }
        push_long(m, r, 0x000ABDA4u);               /* 0x0ABD9E jsr $ae092.l */
        if (pb_0AE092(m, r) < 0) return -1;
        push_long(m, r, 0x000ABDAAu);               /* 0x0ABDA4 jsr $adfde.l */
        if (pb_0ADFDE(m, r) < 0) return -1;
    }

exit_pop:
    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0ABD16 movem.l (a7)+, a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                  /* 0x0ABD1A rts */
    return 0;
}
