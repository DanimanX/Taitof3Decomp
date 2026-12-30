/* ROM 0x09A098: update character portrait animation object A4, cycling palette if anim 5 and transitioning or silencing on flag/timer expiry. */
#include "pb_auto.h"

/* ROM 0x003E00: stop/release sound command from table A5-0x1B5C[arg0]. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint16_t idx, d1w, disp;
    uint32_t a0, target;
    uint8_t cmd;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    idx = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 move.w $1c(a7),d0 */
    d1w = (uint16_t)(rd16(m, 0x00C00480u) >> 1);    /* 0x003E08..0x003E12 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x003E18 */
    cmd = rd8(m, a0);                               /* 0x003E1C..0x003E1E */
    a0 += 1u;
    disp = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)(uint16_t)cmd * 2)); /* 0x003E20 */
    target = (uint32_t)((int32_t)0x00003E38 + (int32_t)(int16_t)disp);

    r->d[0] = disp;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = 0x00C00000u;

    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc,d0.w) */
    switch (target) {
    case 0x00003E42u: {
        /* 0x003E42 (no capture reaches it yet, not counted) */
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu); /* 0x003E42..0x003E46 */
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003E4A */
        uint8_t cached = rd8(m, a2 + ch);           /* 0x003E4E */
        r->d[0] = ch;
        r->a[2] = a2;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | cached;
        if (cached != 0u) {                         /* 0x003E52 */
            wr8(m, a2 + ch, 0u);                    /* 0x003E54 */
            a2 = a5 - 0x1AD4u;                      /* 0x003E58 */
            wr16(m, a2, 0x0486u);                   /* 0x003E5C */
            wr8(m, a2 + 2u, cached);                /* 0x003E60 */
            wr8(m, a2 + 3u, 0u);                    /* 0x003E62 */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);           /* 0x003E66 */
            if (Pb_003C32(m, r) < 0)
                return -1;

            a2 = a5 - 0x1AD4u;                      /* 0x003E6A */
            wr16(m, a2, 0x0382u);                   /* 0x003E6E */
            wr8(m, a2 + 2u, cached);                /* 0x003E72 */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);           /* 0x003E74 */
            if (Pb_003C32(m, r) < 0)
                return -1;
        }
        r->a[7] += 4u;                              /* 0x003E78 rts */
        break;
    }
    case 0x00003E7Au:
        if (Pb_003E7A(m, r) < 0)                    /* 0x003E7A */
            return -1;
        break;
    case 0x00003EAAu:
        /* 0x003EAA (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                              /* 0x003EAA rts */
        break;
    default:
        return -1;
    }

    wr16(m, 0x00C00480u, (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x003E2C..0x003E2E */
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* ROM 0x099E0E: draw all sprite entries in active frame list A4+4->+4 via Pb_002A70. */
static int sub_099E0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 4u);                 /* 0x099E0E movea.l $4(a4),a0 */
    uint16_t d0w = rd16(m, a4 + 0x20u);             /* 0x099E16 move.w $20(a4),d0 */

    a0 = rd32(m, a0 + 4u);                          /* 0x099E12 movea.l $4(a0),a0 */
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);

    for (;;) {
        uint32_t d1 = rd32(m, r->a[0]);             /* 0x099E1A move.l (a0)+,d1 */
        uint16_t d2w, d3w, d4w, d5w;

        r->a[0] += 4u;
        r->d[1] = d1;
        if (d1 == 0u)                               /* 0x099E1C beq.b $99e64 */
            break;

        d2w = rd16(m, r->a[0]);                     /* 0x099E1E move.w (a0)+,d2 */
        d3w = rd16(m, r->a[0] + 2u);                /* 0x099E20 move.w (a0)+,d3 */
        d4w = rd16(m, r->a[0] + 4u);                /* 0x099E22 move.w (a0)+,d4 */
        d5w = rd16(m, r->a[0] + 6u);                /* 0x099E24 move.w (a0)+,d5 */
        r->a[0] += 8u;

        d5w ^= (uint16_t)r->d[0];                   /* 0x099E26 eor.w d0,d5 */
        if (d5w != 0u) {                            /* 0x099E28..0x099E2A tst.w d5 ; beq.b $99e3e */
            uint8_t d6b = (uint8_t)(1u + rd8(m, d1 + 1u)); /* 0x099E2C..0x099E30 */
            uint16_t d6w = (uint16_t)((uint16_t)d6b << 4); /* 0x099E34 lsl.w #$4,d6 */
            r->a[1] = d1;
            r->d[6] = set_word((r->d[6] & 0xFFFFFF00u) | d6b, d6w);
            d2w = (uint16_t)(d2w + d6w);            /* 0x099E36 add.w d6,d2 */
            d2w = (uint16_t)(-(int16_t)d2w);        /* 0x099E38 neg.w d2 */
            d2w = (uint16_t)(d2w + 0x00A0u);        /* 0x099E3A addi.w #$a0,d2 */
        }

        d2w = (uint16_t)(d2w + rd16(m, a4 + 0x08u)); /* 0x099E3E add.w $8(a4),d2 */
        d3w = (uint16_t)(d3w + rd16(m, a4 + 0x0Cu)); /* 0x099E42 add.w $c(a4),d3 */
        d4w = (uint16_t)(d4w + rd16(m, a4 + 0x22u)); /* 0x099E46 add.w $22(a4),d4 */

        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[5] = set_word(r->d[5], d5w);

        push_word(m, r, d5w);                       /* 0x099E4A move.w d5,-(a7) */
        push_word(m, r, d4w);                       /* 0x099E4C move.w d4,-(a7) */
        push_word(m, r, d3w);                       /* 0x099E4E move.w d3,-(a7) */
        push_word(m, r, d2w);                       /* 0x099E50 move.w d2,-(a7) */
        push_word(m, r, 0x0000u);                   /* 0x099E52 move.w #$0,-(a7) */
        push_long(m, r, d1);                        /* 0x099E56 move.l d1,-(a7) */
        push_long(m, r, 0x00099E5Eu);               /* 0x099E58 jsr $2a70.l */
        if (Pb_002A70(m, r) < 0)
            return -1;
        r->a[7] += 0x0Eu;                           /* 0x099E5E lea.l $e(a7),a7 */
    }

    r->a[7] += 4u;                                  /* 0x099E64 rts */
    return 0;
}

/* ROM 0x09A174: stream next palette frame from 0x0C7812[A4+0x24] and ping-pong index by A4+0x26. */
static int sub_09A174(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t idx = rd16(m, a4 + 0x24u);             /* 0x09A17A move.w $24(a4),d0 */
    uint32_t a0 = rd32(m, 0x000C7812u + (uint32_t)((int32_t)(int16_t)idx * 4)); /* 0x09A174..0x09A17E */
    uint32_t d0 = set_word(r->d[0], idx);
    uint16_t d1w = (uint16_t)(rd16(m, a4 + 0x22u) + 1u); /* 0x09A186..0x09A18A */
    int16_t next_idx, max_idx;

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, d0);                            /* 0x09A182 movem.l d0,-(a7) */
    push_word(m, r, 0x0010u);                       /* 0x09A18C move.w #$10,-(a7) */
    push_word(m, r, d1w);                           /* 0x09A190 move.w d1,-(a7) */
    push_long(m, r, a0);                            /* 0x09A192 move.l a0,-(a7) */
    push_long(m, r, 0x0009A19Au);                   /* 0x09A194 jsr $2e0e.l */
    if (Pb_002E0E(m, r) < 0)
        return -1;
    r->a[7] += 8u;                                  /* 0x09A19A lea.l $8(a7),a7 */

    d0 = rd32(m, r->a[7]);                          /* 0x09A19E movem.l (a7)+,d0 */
    r->a[7] += 4u;

    next_idx = (int16_t)((int16_t)(uint16_t)d0 + (int16_t)rd16(m, a4 + 0x26u)); /* 0x09A1A2 */
    if (next_idx < 0) {                             /* 0x09A1A6 bpl.b $9a1ae */
        wr16(m, a4 + 0x26u, (uint16_t)(-(int16_t)rd16(m, a4 + 0x26u))); /* 0x09A1A8 neg.w $26(a4) */
        d0 = 0u;                                    /* 0x09A1AC moveq #0,d0 */
        next_idx = 0;
    } else {
        d0 = set_word(d0, (uint16_t)next_idx);
    }

    max_idx = (int16_t)rd16(m, 0x000C7896u);        /* 0x09A1AE move.w $c7896.l,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)max_idx);
    if (next_idx >= max_idx) {                      /* 0x09A1B4..0x09A1B6 cmp.w d1,d0 ; blt.b $9a1c0 */
        wr16(m, a4 + 0x26u, (uint16_t)(-(int16_t)rd16(m, a4 + 0x26u))); /* 0x09A1B8 neg.w $26(a4) */
        d0 = set_word(d0, (uint16_t)(max_idx - 1)); /* 0x09A1BC..0x09A1BE */
    }
    r->d[0] = d0;
    wr16(m, a4 + 0x24u, (uint16_t)d0);              /* 0x09A1C0 move.w d0,$24(a4) */
    r->a[7] += 4u;                                  /* 0x09A1C4 rts */
    return 0;
}

int Pb_09A098(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    if (rd8(m, a5 + 0x30E2u) != 0u) {               /* 0x09A098..0x09A09C tst.b $30e2(a5) ; bne.w $9a152 */
        uint16_t d0w = (uint16_t)(((rd16(m, a4 + 0x2Au) << 1) + rd16(m, a4 + 0x28u)) << 1); /* 0x09A156..0x09A160 */
        r->a[0] = 0x0009A53Au;                      /* 0x09A152 lea.l $9a53a(pc),a0 */
        r->d[0] = set_word(r->d[0], d0w);
        push_word(m, r, rd16(m, 0x0009A53Au + (uint32_t)(int32_t)(int16_t)d0w)); /* 0x09A162 */
        push_long(m, r, 0x0009A16Cu);               /* 0x09A166 jsr $3e00.l */
        if (sub_003E00(m, r) < 0)
            return -1;
        r->a[7] += 2u;                              /* 0x09A16C lea.l $2(a7),a7 */
        wr32(m, a6, 0u);                            /* 0x09A170 clr.l (a6) */
        r->a[7] += 4u;                              /* 0x09A172 rts */
        return 0;
    }

    if (rd16(m, a4 + 0x2Au) == 5u) {                /* 0x09A0A0..0x09A0A6 cmpi.w #$5,$2a(a4) ; bne.b $9a0ac */
        push_long(m, r, 0x0009A0ACu);               /* 0x09A0A8 bsr.w $9a174 */
        if (sub_09A174(m, r) < 0)
            return -1;
    }

    push_long(m, r, a4);                            /* 0x09A0AC move.l a4,-(a7) */
    push_long(m, r, 0x0009A0B4u);                   /* 0x09A0AE jsr $8a436.l */
    if (Pb_08A436(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                  /* 0x09A0B4 addq.w #$4,a7 */

    push_long(m, r, 0x0009A0BAu);                   /* 0x09A0B6 bsr.w $99e0e */
    if (sub_099E0E(m, r) < 0)
        return -1;

    {
        uint16_t cnt = (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u); /* 0x09A0BA subq.w #$1,$2c(a4) */
        wr16(m, a4 + 0x2Cu, cnt);
        if ((int16_t)cnt >= 0) {                    /* 0x09A0BE bpl.b $9a090 */
            wr32(m, a6, 0x0009A098u);               /* 0x09A090 move.l #$9a098,(a6) */
            r->a[7] += 4u;                          /* 0x09A096 rts */
            return 0;
        }
    }

    {
        uint16_t d1w = (uint16_t)(7u + rd16(m, a4 + 0x28u)); /* 0x09A0C0..0x09A0C4 */
        uint32_t d0;
        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, r->d[0]);                   /* 0x09A0C8 movem.l d0,-(a7) */
        d0 = rd32(m, a5 - 0x3EEu);                  /* 0x09A0CC move.l -$3ee(a5),d0 */
        d0 |= (1u << (d1w & 31u));                  /* 0x09A0D0 bset.b d1,d0 */
        wr32(m, a5 - 0x3EEu, d0);                   /* 0x09A0D2 move.l d0,-$3ee(a5) */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x09A0D6 movem.l (a7)+,d0 */
        r->a[7] += 4u;
        wr32(m, a6, 0x0009A0E2u);                   /* 0x09A0DA move.l #$9a0e2,(a6) */
        r->a[7] += 4u;                              /* 0x09A0E0 rts */
        return 0;
    }
}
