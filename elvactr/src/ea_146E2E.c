/* ROM 0x146E2E: HUD/sound refresh for the 0x16AE tile strip — when the
 * A5+0x3726 marker is clear it repaints the six 0x6276..0x62B6 tile words,
 * clears the 0x416180 cue block and flushes the pending sound commands. */
#include "ea_auto.h"

/* 0x000D38: clear 32 entries of 0x416180, 6 bytes apart. */
static void h_000D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0e = r->d[0], a0e = r->a[0];
    uint32_t a0 = 0x416180u;
    uint32_t d0 = 0x1Fu;

    for (;;) {                                       /* 0x000D44 clr.w (a0) */
        wr16(m, a0, 0u);
        a0 += 6u;                                    /* 0x000D46 */
        d0 = set_word(d0, (uint16_t)(d0 - 1u));
        if ((d0 & 0xFFFFu) == 0xFFFFu)               /* 0x000D4A dbra */
            break;
    }
    r->d[0] = d0e;                                   /* 0x000D4E movem.l (a7)+ */
    r->a[0] = a0e;
    r->a[7] += 4u;                                   /* 0x000D52 rts */
}

/* 0x003136: play one pending sound command (arg) from the A5-0x7EB4 table
 * through the 0x316E byte dispatch. */
static void h_003136(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 28u;                     /* 0x003136 movem.l */
    uint32_t sd0 = r->d[0], sd1 = r->d[1], sd2 = r->d[2];
    uint32_t sa0 = r->a[0], sa1 = r->a[1], sa2 = r->a[2], sa3 = r->a[3];
    uint32_t a0, a1, d0, d1;
    uint32_t entry;

    r->a[7] = sp;
    wr32(m, sp + 0u, sd0);
    wr32(m, sp + 4u, sd1);
    wr32(m, sp + 8u, sd2);
    wr32(m, sp + 12u, sa0);
    wr32(m, sp + 16u, sa1);
    wr32(m, sp + 20u, sa2);
    wr32(m, sp + 24u, sa3);

    d0 = set_word(r->d[0], rd16(m, sp + 0x20u));     /* 0x00313A (4,a7 at call) */
    a1 = 0xC00000u;                                  /* 0x00313E */
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a1 + 0x480u) >> 1));
    a0 = rd32(m, a5 - 0x7EB4u);                      /* 0x00314A */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 4u);
    d0 = set_word(d0, 0u);                           /* 0x003152 moveq #0,d0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0);            /* 0x003154 move.b (a0)+ */
    a0 += 1u;
    entry = 0x316Eu + (uint32_t)(d0 & 0xFFFFu) * 2u; /* 0x003156 table word */
    d0 = set_word(d0, rd16(m, entry));
    entry = 0x316Eu + (d0 & 0xFFFFu);                /* 0x00315E jsr target */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;

    if (entry == 0x3178u) {                          /* 0x003178 */
        uint32_t d2, a2;
        r->d[0] = set_word(r->d[0], 0u);             /* 0x003178 moveq #0,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) |
                  ((r->d[0] & 0xFFu) & 0x7Fu);       /* 0x00317C andi.b */
        a2 = a5 - 0x7EACu;
        d2 = (r->d[2] & 0xFFFFFF00u) |
             rd8(m, a2 + (r->d[0] & 0xFFu));         /* 0x003184 move.b */
        r->d[2] = d2;
        if ((d2 & 0xFFu) != 0) {                     /* 0x003188 beq */
            wr8(m, a2 + (r->d[0] & 0xFFu), 0u);      /* 0x00318A */
            a2 = a5 - 0x7E2Cu;
            wr16(m, a2, 0x0486u); a2 += 2u;
            wr8(m, a2, (uint8_t)d2); a2 += 1u;
            wr8(m, a2, 0u); a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x31A0u);
            Ea_002E8C(m, r);
            a2 = a5 - 0x7E2Cu;
            wr16(m, a2, 0x0382u); a2 += 2u;
            wr8(m, a2, (uint8_t)d2); a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x31AEu);
            Ea_002E8C(m, r);
        }
    } else if (entry == 0x31B0u) {                   /* 0x0031B0 */
        uint32_t a2, a3, d0;
        d0 = set_word(r->d[0], 0u);                  /* 0x0031B0 moveq #0,d0 */
        d0 = (d0 & 0xFFFFFF00u) | rd8(m, a0);
        d0 = set_word(d0, (uint16_t)(d0 - 1u));      /* 0x0031B4 subi.w */
        d0 = set_word(d0, (uint16_t)(d0 << 3));      /* 0x0031B8 asl.w */
        d0 = (d0 & 0xFFFFFF00u) |
             ((uint8_t)((d0 & 0xFFu) + rd8(m, a0 + 2u))); /* 0x0031BA add.b */
        r->d[0] = d0;
        a3 = a5 - 0x6152u +
             (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 2u;
        if (rd16(m, a3) != 0) {                      /* 0x0031C4 beq */
            a2 = a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);
            d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);
            r->d[0] = d0;
            if ((d0 & 0xFFu) != 0) {                 /* 0x0031D0 beq */
                wr16(m, a3, 0u);                     /* 0x0031D2 */
                wr8(m, a2, 0u);
                a2 = a5 - 0x7E2Cu;
                wr16(m, a2, 0x058Fu); a2 += 2u;
                wr8(m, a2, rd8(m, a0)); a2 += 1u;
                wr8(m, a2, rd8(m, a0 + 2u)); a2 += 1u;
                wr8(m, a2, (uint8_t)d0); a2 += 1u;
                r->a[2] = a2;
                push_long(m, r, 0x31EAu);
                Ea_002E8C(m, r);
            }
        }
    }
    /* 0x0031EC: the remaining table entries are a bare rts. */

    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] << 1)); /* 0x003162 */
    wr16(m, a1 + 0x480u, (uint16_t)r->d[1]);         /* 0x003164 */

    r->d[0] = rd32(m, sp + 0u);                      /* 0x003168 movem.l (a7)+ */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[1] = rd32(m, sp + 16u);
    r->a[2] = rd32(m, sp + 20u);
    r->a[3] = rd32(m, sp + 24u);
    r->a[7] = sp + 28u + 4u;                         /* pop frame + rts */
}

/* 0x003200: flush the two A5-0x6171/-0x6152 cue tables and the pending
 * A5-0x7EAC bytes into the sound DPRAM ring. */
static void h_003200(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 36u;                     /* 0x003200 movem.l */
    uint32_t sd0 = r->d[0], sd1 = r->d[1], sd2 = r->d[2], sd3 = r->d[3],
             sd4 = r->d[4];
    uint32_t sa0 = r->a[0], sa1 = r->a[1], sa2 = r->a[2], sa3 = r->a[3];
    uint32_t a1, d1, d2, d3, d4;

    r->a[7] = sp;
    wr32(m, sp + 0u, sd0);
    wr32(m, sp + 4u, sd1);
    wr32(m, sp + 8u, sd2);
    wr32(m, sp + 12u, sd3);
    wr32(m, sp + 16u, sd4);
    wr32(m, sp + 20u, sa0);
    wr32(m, sp + 24u, sa1);
    wr32(m, sp + 28u, sa2);
    wr32(m, sp + 32u, sa3);

    a1 = 0xC00000u;                                  /* 0x003204 */
    d1 = set_word(sd1, (uint16_t)(rd16(m, a1 + 0x480u) >> 1));
    d3 = 0u;                                         /* 0x003210 moveq #0,d3 */
    r->d[0] = 0u;                                    /* 0x003212 moveq #0,d0 */
    d2 = set_word(sd2, 0x007Fu);                     /* 0x003214 moveq #$7f,d2 */

    for (;;) {                                       /* 0x003216 */
        uint32_t a2 = a5 - 0x7EACu;
        uint32_t d4b = rd8(m, a2 + (d3 & 0xFFFFu));
        if (d4b != 0) {                              /* 0x00321E beq */
            wr8(m, a2 + (d3 & 0xFFFFu), 0u);         /* 0x003220 */
            a2 = a5 - 0x7E2Cu;
            wr16(m, a2, 0x0486u); a2 += 2u;          /* 0x003228 */
            wr8(m, a2, (uint8_t)d4b); a2 += 1u;
            wr8(m, a2, 0u); a2 += 1u;
            r->d[1] = d1;
            r->d[2] = d2;
            r->d[3] = d3;
            r->a[1] = a1;
            r->a[2] = a2;
            push_long(m, r, 0x3236u);
            Ea_002E8C(m, r);
            d1 = r->d[1];
            a2 = a5 - 0x7E2Cu;
            wr16(m, a2, 0x0382u); a2 += 2u;          /* 0x00323A */
            wr8(m, a2, (uint8_t)d4b); a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x3244u);
            Ea_002E8C(m, r);
            d1 = r->d[1];
        }
        d3 = set_word(d3, (uint16_t)(d3 + 1u));      /* 0x003244 */
        d2 = set_word(d2, (uint16_t)(d2 - 1u));
        if ((d2 & 0xFFFFu) == 0xFFFFu)               /* 0x003246 dbra */
            break;
    }

    d2 = set_word(sd2, 0x0001u);                     /* 0x00324A */
    d4 = set_word(sd4, 0x0004u);                     /* 0x00324E */
    for (;;) {                                       /* 0x003294 dbra d4 */
        d3 = set_word(sd3, 0x0001u);                 /* 0x003254 */
        for (;;) {                                   /* 0x003256 */
            uint32_t a2, a3, d0;
            d0 = set_word(sd0, (uint16_t)d2);
            d0 = set_word(d0, (uint16_t)(d0 - 1u));  /* 0x003258 */
            d0 = set_word(d0, (uint16_t)(d0 << 3));  /* 0x00325C */
            d0 = (d0 & 0xFFFFFF00u) |
                 ((uint8_t)((d0 & 0xFFu) + (d3 & 0xFFu))); /* 0x00325E add.b */
            a3 = a5 - 0x6152u +
                 (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 2u;
            if (rd16(m, a3) != 0) {                  /* 0x003266 */
                a2 = a5 - 0x6171u +
                     (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);
                d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);
                if ((d0 & 0xFFu) != 0) {             /* 0x003272 beq */
                    wr16(m, a3, 0u);                 /* 0x003274 */
                    wr8(m, a2, 0u);
                    a2 = a5 - 0x7E2Cu;
                    wr16(m, a2, 0x058Fu); a2 += 2u;  /* 0x00327C */
                    wr8(m, a2, (uint8_t)d2); a2 += 1u;
                    wr8(m, a2, (uint8_t)d3); a2 += 1u;
                    wr8(m, a2, (uint8_t)d0); a2 += 1u;
                    r->d[0] = d0;
                    r->d[1] = d1;
                    r->d[2] = d2;
                    r->d[3] = d3;
                    r->a[1] = a1;
                    r->a[2] = a2;
                    push_long(m, r, 0x328Au);
                    Ea_002E8C(m, r);
                    d1 = r->d[1];
                }
            }
            d3 = set_word(d3, (uint16_t)(d3 + 1u));  /* 0x00328A */
            if ((uint16_t)d3 > 0x0008u)              /* 0x003290 bls */
                break;
        }
        d2 = set_word(d2, (uint16_t)(d2 + 1u));      /* 0x003292 */
        d4 = set_word(d4, (uint16_t)(d4 - 1u));
        if ((d4 & 0xFFFFu) == 0xFFFFu)               /* 0x003294 dbra */
            break;
    }

    d1 = set_word(d1, (uint16_t)(d1 << 1));          /* 0x003298 add.w d1,d1 */
    wr16(m, a1 + 0x480u, (uint16_t)d1);              /* 0x00329A */

    r->d[0] = rd32(m, sp + 0u);                      /* 0x00329E movem.l (a7)+ */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->a[0] = rd32(m, sp + 20u);
    r->a[1] = rd32(m, sp + 24u);
    r->a[2] = rd32(m, sp + 28u);
    r->a[3] = rd32(m, sp + 32u);
    r->a[7] = sp + 36u + 4u;                         /* pop frame + rts */
}

int Ea_146E2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a4 + 0x02u, (uint16_t)(rd16(m, a4 + 0x02u) + 1u)); /* 0x146E2E */
    if ((int16_t)rd16(m, a4 + 0x02u) >= 0x00B4) {    /* 0x146E32 cmpi/blt */
        if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0) {   /* 0x146E3C btst.b #0 */
            uint32_t d0 = (r->d[0] & 0xFFFFFF00u) |
                          (uint8_t)~rd8(m, a5 - 0x7F48u);
            d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) & 0x30u);
            r->d[0] = d0;
            if ((d0 & 0xFFu) != 0)                   /* 0x146E50 beq */
                wr16(m, a5 + 0x3726u, 0u);           /* 0x146E54 */
        }
        if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0) {   /* 0x146E5A btst.b #1 */
            uint32_t d0 = (r->d[0] & 0xFFFFFF00u) |
                          (uint8_t)~rd8(m, a5 - 0x7F44u);
            d0 = (d0 & 0xFFFFFF00u) | ((d0 & 0xFFu) & 0x30u);
            r->d[0] = d0;
            if ((d0 & 0xFFu) != 0)                   /* 0x146E6E beq */
                wr16(m, a5 + 0x3726u, 0u);           /* 0x146E72 */
        }
    }
    if (rd16(m, a5 + 0x3726u) != 0) {                /* 0x146E78 bne */
        r->a[7] += 4u;
        return 0;
    }

    {
        uint32_t sp = r->a[7] - 52u;                 /* 0x146E80 movem.l */
        uint32_t i;

        r->a[7] = sp;
        for (i = 0; i < 8; i++)
            wr32(m, sp + i * 4u, r->d[i]);
        for (i = 0; i < 5; i++)
            wr32(m, sp + 32u + i * 4u, r->a[i]);
    }

    /* 0x146E84..0x146FB8: repaint the six tile words. */
    if (rd16(m, a5 - 0x7EC2u) == 0)
        wr16(m, 0x627630u, 0x16AEu);                 /* 0x146E8C..0x146E9C */
    else
        wr16(m, 0x6277D0u - 2u, 0x16AEu);            /* 0x146EA4..0x146EB4 */
    if (rd16(m, a5 - 0x7EC2u) == 0)
        wr16(m, 0x627430u, 0x0100u);                 /* 0x146EC0..0x146ED0 */
    else
        wr16(m, 0x6275D0u - 2u, 0x0100u);            /* 0x146ED8..0x146EE8 */
    if (rd16(m, a5 - 0x7EC2u) == 0)
        wr16(m, 0x62B030u, 0x1002u);                 /* 0x146EF4..0x146F04 */
    else
        wr16(m, 0x62B1D0u - 2u, 0x1002u);            /* 0x146F0C..0x146F1C */
    if (rd16(m, a5 - 0x7EC2u) == 0)
        wr16(m, 0x62B230u, 0x1004u);                 /* 0x146F28..0x146F38 */
    else
        wr16(m, 0x62B3D0u - 2u, 0x1004u);            /* 0x146F40..0x146F50 */
    if (rd16(m, a5 - 0x7EC2u) == 0)
        wr16(m, 0x62B430u, 0x1008u);                 /* 0x146F5C..0x146F6C */
    else
        wr16(m, 0x62B5D0u - 2u, 0x1008u);            /* 0x146F74..0x146F84 */
    if (rd16(m, a5 - 0x7EC2u) == 0)
        wr16(m, 0x62B630u, 0x100Cu);                 /* 0x146F90..0x146FA0 */
    else
        wr16(m, 0x62B7D0u - 2u, 0x100Cu);            /* 0x146FA8..0x146FB8 */

    push_long(m, r, 0x146FC2u);                      /* 0x146FBC jsr $d38 */
    h_000D38(m, r);

    push_word(m, r, 0x0068u);                        /* 0x146FC2 */
    push_long(m, r, 0x146FCCu);                      /* 0x146FC6 jsr $3136 */
    h_003136(m, r);
    r->a[7] += 2u;                                   /* 0x146FCC addq.l #2,a7 */

    push_word(m, r, 0x007Fu);                        /* 0x146FCE */
    push_word(m, r, 0x0068u);                        /* 0x146FD2 */
    push_long(m, r, 0x146FDCu);                      /* 0x146FD6 jsr $342e */
    Ea_00342E(m, r);
    r->a[7] += 4u;                                   /* 0x146FDC addq.l #4,a7 */

    push_long(m, r, 0x146FE4u);                      /* 0x146FDE jsr $3200 */
    h_003200(m, r);

    {
        uint32_t sp = r->a[7];                       /* 0x146FE4 movem.l (a7)+ */
        uint32_t i;
        for (i = 0; i < 8; i++)
            r->d[i] = rd32(m, sp + i * 4u);
        for (i = 0; i < 5; i++)
            r->a[i] = rd32(m, sp + 32u + i * 4u);
        r->a[7] = sp + 52u;
    }
    r->a[7] += 4u;                                   /* 0x146FE8 rts */
    return 0;
}
