/* ROM 0x094EC4: update character select UI: countdown, P1/P2 cursor input/confirm, borders, icons, portraits, names, and READY indicators. */
#include "pb_auto.h"

/* ROM 0x094FD8: draw countdown digit at mode-dependent X via Pb_0960AC. */
static int sPb_094FD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t mode = rd16(m, a5 + 0x302Cu);          /* 0x094FD8 cmpi.w #$3, $302c(a5) */
    uint16_t d1w, d2w;

    if (mode == 3u) {                               /* 0x094FDE beq.b $94ffc */
        d1w = 0x0090u;                              /* 0x094FFC move.w #$90, d1 */
        d2w = 0x0094u;                              /* 0x095000 move.w #$94, d2 */
    } else if (mode == 1u) {                        /* 0x094FE8..0x094FEE cmpi.w #$1, $302c(a5) ; beq.b $95004 */
        d1w = 0x0038u;                              /* 0x094FE0 move.w #$38, d1 */
        d2w = 0x0094u;                              /* 0x094FE4 move.w #$94, d2 */
    } else {
        d1w = 0x00E8u;                              /* 0x094FF0 move.w #$e8, d1 */
        d2w = 0x0094u;                              /* 0x094FF4 move.w #$94, d2 */
    }
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x00095008u);                   /* 0x095004 bsr.w $960ac */
    if (Pb_0960AC(m, r) < 0) return -1;
    r->a[7] += 4u;                                  /* 0x095008 rts */
    return 0;
}

/* ROM 0x094F82: check player D0.w confirm button (bit 4 of port table 0x080880); lock selection and trigger SFX 0x15 if pressed. */
static int sPb_094F82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t ptr_addr = 0x00080880u + (uint32_t)((int32_t)(int16_t)d0w * 4);
    uint8_t d1b = rd8(m, rd32(m, ptr_addr));        /* 0x094F88 move.b ([a0, d0.w * 4]), d1 */
    uint32_t a0 = a5 + 0x3038u + (uint32_t)((int32_t)(int16_t)d0w * 2); /* 0x094F8C..0x094F90 */
    uint32_t a1 = a5 + 0x305Eu + (uint32_t)((int32_t)(int16_t)d0w * 2); /* 0x094F94..0x094F98 */
    uint16_t d2w = rd16(m, a5 - 0x03F0u);           /* 0x094F9C move.w -$3f0(a5), d2 */
    uint32_t d2 = set_word(r->d[2], d2w);
    uint32_t bit = 1u << (d0w & 31u);

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = d2;

    if ((d2 & bit) == 0u) {                         /* 0x094FA0..0x094FA2 btst.l d0, d2 ; beq.b $94fd0 */
        r->d[0] = 0u;                               /* 0x094FD0 moveq #$0, d0 */
        r->a[7] += 4u;                              /* 0x094FD2 rts */
        return 0;
    }
    if ((d1b & 0x10u) == 0u) {                      /* 0x094FA4..0x094FA8 btst.b #$4, d1 ; beq.b $94fd4 */
        r->d[0] = 1u;                               /* 0x094FD4 moveq #$1, d0 */
        r->a[7] += 4u;                              /* 0x094FD6 rts */
        return 0;
    }

    wr16(m, a1, rd16(m, a0));                       /* 0x094FAA move.w (a0), (a1) */
    d2 &= ~bit;                                     /* 0x094FAC bclr.b d0, d2 */
    r->d[2] = d2;
    wr16(m, a5 - 0x03F0u, (uint16_t)d2);            /* 0x094FAE move.w d2, -$3f0(a5) */

    push_word(m, r, 0x0015u);                       /* 0x094FB2 move.w #$15, -(a7) */
    push_long(m, r, 0x00094FBCu);                   /* 0x094FB6 jsr $3c72.l */
    if (Pb_003C72(m, r) < 0) return -1;
    r->a[7] += 2u;                                  /* 0x094FBC lea.l $2(a7), a7 */

    if (rd16(m, a5 + 0x3058u) == 0u) {              /* 0x094FC0..0x094FC4 tst.w $3058(a5) ; bne.w $94fd0 */
        wr16(m, a5 + 0x3058u, (uint16_t)((uint16_t)r->d[0] + 1u)); /* 0x094FC8..0x094FCC */
    }
    r->d[0] = 0u;                                   /* 0x094FD0 moveq #$0, d0 */
    r->a[7] += 4u;                                  /* 0x094FD2 rts */
    return 0;
}

/* ROM 0x094F34: poll P1 and P2 confirm/cursor inputs and step active player character selections via Pb_0959A0. */
static int sPb_094F34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 + 0x302Du) & 0x01u) != 0u) {     /* 0x094F34..0x094F3A btst.b #$0, $302d(a5) ; beq.b $94f5a */
        r->d[0] = set_word(r->d[0], 0u);            /* 0x094F3C move.w #$0, d0 */
        push_long(m, r, 0x00094F44u);               /* 0x094F40 bsr.w $94f82 */
        if (sPb_094F82(m, r) < 0) return -1;
        if (r->d[0] != 0u) {                        /* 0x094F44 beq.b $94f5a */
            r->d[0] = set_word(r->d[0], 0u);        /* 0x094F46 move.w #$0, d0 */
            r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x3038u)); /* 0x094F4A move.w $3038(a5), d1 */
            r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x3036u)); /* 0x094F4E move.w $3036(a5), d2 */
            push_long(m, r, 0x00094F56u);           /* 0x094F52 bsr.w $959a0 */
            if (Pb_0959A0(m, r) < 0) return -1;
            wr16(m, a5 + 0x3038u, (uint16_t)r->d[1]); /* 0x094F56 move.w d1, $3038(a5) */
        }
    }

    if ((rd8(m, a5 + 0x302Du) & 0x02u) != 0u) {     /* 0x094F5A..0x094F60 btst.b #$1, $302d(a5) ; beq.b $94f80 */
        r->d[0] = set_word(r->d[0], 1u);            /* 0x094F62 move.w #$1, d0 */
        push_long(m, r, 0x00094F6Au);               /* 0x094F66 bsr.w $94f82 */
        if (sPb_094F82(m, r) < 0) return -1;
        if (r->d[0] != 0u) {                        /* 0x094F6A beq.b $94f80 */
            r->d[0] = set_word(r->d[0], 1u);        /* 0x094F6C move.w #$1, d0 */
            r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x303Au)); /* 0x094F70 move.w $303a(a5), d1 */
            r->d[2] = set_word(r->d[2], rd16(m, a5 + 0x3036u)); /* 0x094F74 move.w $3036(a5), d2 */
            push_long(m, r, 0x00094F7Cu);           /* 0x094F78 bsr.w $959a0 */
            if (Pb_0959A0(m, r) < 0) return -1;
            wr16(m, a5 + 0x303Au, (uint16_t)r->d[1]); /* 0x094F7C move.w d1, $303a(a5) */
        }
    }

    r->a[7] += 4u;                                  /* 0x094F80 rts */
    return 0;
}

/* ROM 0x09500A: draw select screen title banner and (in 2P VS mode) the VS graphic. */
static int sPb_09500A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, 0x001FFFFEu) != 1u) {               /* 0x09500A..0x095012 cmpi.w #$1, $1ffffe.l ; beq.b $9502c */
        r->a[0] = 0x000961DDu;                      /* 0x095014 lea.l $961dd.l, a0 */
        r->d[0] = set_word(r->d[0], 0x0020u);       /* 0x09501A move.w #$20, d0 */
        r->d[1] = set_word(r->d[1], 0x0008u);       /* 0x09501E move.w #$8, d1 */
        r->d[2] = set_word(r->d[2], 0x01A3u);       /* 0x095022 move.w #$1a3, d2 */
        push_long(m, r, 0x0009502Cu);               /* 0x095026 jsr $8a8fa.l */
        if (Pb_08A8FA(m, r) < 0) return -1;
    }

    if (rd16(m, a5 + 0x302Cu) == 3u) {              /* 0x09502C..0x095032 cmpi.w #$3, $302c(a5) ; bne.b $9507c */
        push_word(m, r, 0x0000u);                   /* 0x095034 */
        push_word(m, r, 0x01A1u);                   /* 0x095038 */
        push_word(m, r, 0x0040u);                   /* 0x09503C */
        push_word(m, r, 0x0078u);                   /* 0x095040 */
        push_word(m, r, 0x0000u);                   /* 0x095044 */
        push_long(m, r, 0x0001EFC2u);               /* 0x095048 */
        push_long(m, r, 0x00095054u);               /* 0x09504E jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x095054 lea.l $e(a7), a7 */

        push_word(m, r, 0x0000u);                   /* 0x095058 */
        push_word(m, r, 0x01A1u);                   /* 0x09505C */
        push_word(m, r, 0x0048u);                   /* 0x095060 */
        push_word(m, r, 0x0080u);                   /* 0x095064 */
        push_word(m, r, 0x0000u);                   /* 0x095068 */
        push_long(m, r, 0x0001F028u);               /* 0x09506C */
        push_long(m, r, 0x00095078u);               /* 0x095072 jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x095078 lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x09507C rts */
    return 0;
}

/* ROM 0x0954A4: draw the 8 character select icon boxes at X=0x18..0xF8, Y=0xB4/0xBC. */
static int sPb_0954A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t a0 = 0x00095516u;                      /* 0x0954A4 lea.l $95516(pc), a0 */
    uint32_t a1 = 0x00095536u;                      /* 0x0954A8 lea.l $95536(pc), a1 */
    uint16_t d6w = 0x0018u;                         /* 0x0954AC move.w #$18, d6 */
    uint16_t d7w = 0u;                              /* 0x0954B0 moveq #$0, d7 */
    uint16_t d5w;

    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = 0u;
    r->a[0] = a0;
    r->a[1] = a1;

    do {                                            /* 0x0954B2..0x095512 */
        push_word(m, r, 0x0000u);                   /* 0x0954B2 */
        push_word(m, r, 0x0166u);                   /* 0x0954B6 */
        push_word(m, r, 0x00B4u);                   /* 0x0954BA */
        push_word(m, r, d6w);                       /* 0x0954BE */
        push_word(m, r, 0x0000u);                   /* 0x0954C0 */
        push_long(m, r, 0x0001F06Au);               /* 0x0954C4 */
        push_long(m, r, 0x000954D0u);               /* 0x0954CA jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x0954D0 lea.l $e(a7), a7 */

        d5w = rd16(m, a1);                          /* 0x0954D4 move.w (a1), d5 */
        if ((d0 & (1u << (d7w & 31u))) == 0u) {     /* 0x0954D6..0x0954D8 btst.l d7, d0 ; bne.b $954de */
            /* 0x0954DA (no capture reaches it yet, not counted) */
            d5w = rd16(m, a1 + 2u);                 /* 0x0954DA move.w $2(a1), d5 */
        }
        r->d[5] = set_word(r->d[5], d5w);

        push_long(m, r, r->d[6]);                   /* 0x0954DE movem.l d6, -(a7) */
        d6w = (uint16_t)(d6w + 8u);                 /* 0x0954E2 addq.w #$8, d6 */
        r->d[6] = set_word(r->d[6], d6w);

        push_word(m, r, 0x0000u);                   /* 0x0954E4 */
        push_word(m, r, d5w);                       /* 0x0954E8 */
        push_word(m, r, 0x00BCu);                   /* 0x0954EA */
        push_word(m, r, d6w);                       /* 0x0954EE */
        push_word(m, r, 0x0000u);                   /* 0x0954F0 */
        push_long(m, r, rd32(m, a0));               /* 0x0954F4 */
        push_long(m, r, 0x000954FCu);               /* 0x0954F6 jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x0954FC lea.l $e(a7), a7 */

        r->d[6] = rd32(m, r->a[7]);                 /* 0x095500 movem.l (a7)+, d6 */
        r->a[7] += 4u;
        d6w = (uint16_t)((uint16_t)r->d[6] + 0x20u); /* 0x095504 addi.w #$20, d6 */
        r->d[6] = set_word(r->d[6], d6w);
        a0 += 4u;                                   /* 0x095508 addq.w #$4, a0 */
        a1 += 4u;                                   /* 0x09550A addq.w #$4, a1 */
        r->a[0] = a0;
        r->a[1] = a1;
        d7w = (uint16_t)(d7w + 1u);                 /* 0x09550C addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);
    } while ((int16_t)d7w < 8);                     /* 0x09550E..0x095512 cmpi.w #$8, d7 ; blt.b $954b2 */

    r->a[7] += 4u;                                  /* 0x095514 rts */
    return 0;
}

/* ROM 0x0950C8: draw 7-bar stat meter and optional difficulty stars for character D0.w at (D1.w, D2.w). */
static int sPb_0950C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)((uint16_t)r->d[2] + 0x10u); /* 0x0950D0 addi.w #$10, d2 */
    uint16_t d3w = d1w;                             /* 0x0950D4 move.w d1, d3 */
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w;
    uint16_t d7w = 6u;                              /* 0x0950D6 moveq #$6, d7 */
    uint32_t a0 = rd32(m, 0x000951A0u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0950C8..0x0950CC */
    uint32_t a1, a2;

    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    for (;;) {                                      /* 0x0950D8..0x095128 */
        uint8_t b = rd8(m, a0++);                   /* 0x0950DA move.b (a0)+, d0 */
        uint32_t d0_val = (uint32_t)b;              /* 0x0950D8 moveq #$0, d0 */
        if ((int8_t)b < 0) {                        /* 0x0950DC bpl.b $950f0 */
            /* 0x0950DE..0x0950EE (no capture reaches it yet, not counted) */
            uint16_t t = (uint16_t)(rd16(m, a5 - 0x0622u) >> 4);
            d0_val = ((uint32_t)(t % 7u) << 16) | (uint32_t)(t / 7u);
            d0_val = (d0_val >> 16) | (d0_val << 16);
        }
        a1 = rd32(m, 0x00095208u + (uint32_t)((int32_t)(int16_t)(uint16_t)d0_val * 4)); /* 0x0950F0..0x0950F8 */
        a2 = 0x00095394u;                           /* 0x0950F4 lea.l $95394(pc), a2 */
        d5w = (uint16_t)((rd16(m, a5 - 0x0622u) & 0x0038u) >> 3); /* 0x0950FC..0x095104 */

        r->d[0] = d0_val;
        r->d[5] = set_word(r->d[5], d5w);
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;

        push_word(m, r, 0x0000u);                   /* 0x095106 */
        push_word(m, r, rd16(m, a2 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0_val * 2))); /* 0x09510A */
        push_word(m, r, d2w);                       /* 0x09510E */
        push_word(m, r, d3w);                       /* 0x095110 */
        push_word(m, r, 0x0000u);                   /* 0x095112 */
        push_long(m, r, rd32(m, a1 + (uint32_t)((int32_t)(int16_t)d5w * 4))); /* 0x095116 */
        push_long(m, r, 0x00095120u);               /* 0x09511A jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x095120 lea.l $e(a7), a7 */

        d3w = (uint16_t)(d3w + 0x10u);              /* 0x095124 addi.w #$10, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        if (d7w == 0u) {                            /* 0x095128 dbra d7, $950d8 */
            r->d[7] = set_word(r->d[7], 0xFFFFu);
            break;
        }
        d7w--;
    }

    d2w = (uint16_t)(d2w - 4u);                     /* 0x09512C subq.w #$4, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if (rd8(m, a0++) != 0u) {                       /* 0x09512E..0x095130 tst.b (a0)+ ; beq.b $95164 */
        d3w = d1w;                                  /* 0x095132 move.w d1, d3 */
        d4w = d2w;                                  /* 0x095134 move.w d2, d4 */
        d3w = (uint16_t)(d3w + 0x20u);              /* 0x095136 addi.w #$20, d3 */
        if ((rd8(m, a5 - 0x0621u) & 0x20u) != 0u) { /* 0x09513A..0x095140 btst.b #$5, -$621(a5) ; beq.b $95144 */
            d4w = (uint16_t)(d4w - 4u);             /* 0x095142 subq.w #$4, d4 */
        }
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        push_word(m, r, 0x0000u);                   /* 0x095144 */
        push_word(m, r, 0x01A7u);                   /* 0x095148 */
        push_word(m, r, d4w);                       /* 0x09514C */
        push_word(m, r, d3w);                       /* 0x09514E */
        push_word(m, r, 0x8000u);                   /* 0x095150 */
        push_long(m, r, 0x0001E7A2u);               /* 0x095154 */
        push_long(m, r, 0x00095160u);               /* 0x09515A jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x095160 lea.l $e(a7), a7 */
    }

    d2w = (uint16_t)(d2w + 0x14u);                  /* 0x095164 addi.w #$14, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if (rd8(m, a0++) != 0u) {                       /* 0x095168..0x09516A tst.b (a0)+ ; beq.b $9519e */
        d3w = d1w;                                  /* 0x09516C move.w d1, d3 */
        d4w = d2w;                                  /* 0x09516E move.w d2, d4 */
        d3w = (uint16_t)(d3w + 0x20u);              /* 0x095170 addi.w #$20, d3 */
        if ((rd8(m, a5 - 0x0621u) & 0x20u) != 0u) { /* 0x095174..0x09517A btst.b #$5, -$621(a5) ; beq.b $9517e */
            d4w = (uint16_t)(d4w - 4u);             /* 0x09517C subq.w #$4, d4 */
        }
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        push_word(m, r, 0x0002u);                   /* 0x09517E */
        push_word(m, r, 0x01A7u);                   /* 0x095182 */
        push_word(m, r, d4w);                       /* 0x095186 */
        push_word(m, r, d3w);                       /* 0x095188 */
        push_word(m, r, 0x8000u);                   /* 0x09518A */
        push_long(m, r, 0x0001E7A2u);               /* 0x09518E */
        push_long(m, r, 0x0009519Au);               /* 0x095194 jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x09519A lea.l $e(a7), a7 */
    }
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x09519E rts */
    return 0;
}

/* ROM 0x09507E: draw character stat meters for P1/P2 (mode 3) or active single player via 0x0950C8. */
static int sPb_09507E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x302Cu) == 3u) {              /* 0x09507E..0x095084 cmpi.w #$3, $302c(a5) ; bne.w $950ac */
        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3038u)); /* 0x095088 */
        r->d[1] = set_word(r->d[1], 0x0018u);       /* 0x09508C */
        r->d[2] = set_word(r->d[2], 0x008Cu);       /* 0x095090 */
        push_long(m, r, 0x00095098u);               /* 0x095094 bsr.w $950c8 */
        if (sPb_0950C8(m, r) < 0) return -1;

        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x303Au)); /* 0x095098 */
        r->d[1] = set_word(r->d[1], 0x00B8u);       /* 0x09509C */
        r->d[2] = set_word(r->d[2], 0x008Cu);       /* 0x0950A0 */
        push_long(m, r, 0x000950A8u);               /* 0x0950A4 bsr.w $950c8 */
        if (sPb_0950C8(m, r) < 0) return -1;
    } else {
        uint32_t a0 = a5 + 0x3038u;                 /* 0x0950AC lea.l $3038(a5), a0 */
        uint16_t d2w = (uint16_t)(rd16(m, a5 + 0x302Cu) - 1u); /* 0x0950B0..0x0950B4 */
        r->a[0] = a0;
        r->d[2] = set_word(r->d[2], d2w);
        r->d[0] = set_word(r->d[0], rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d2w * 2))); /* 0x0950B6 */
        r->d[1] = set_word(r->d[1], 0x0068u);       /* 0x0950BA */
        r->d[2] = set_word(r->d[2], 0x008Cu);       /* 0x0950BE */
        push_long(m, r, 0x000950C6u);               /* 0x0950C2 bsr.w $950c8 */
        if (sPb_0950C8(m, r) < 0) return -1;
    }

    r->a[7] += 4u;                                  /* 0x0950C6 rts */
    return 0;
}

/* ROM 0x0953AA: draw character portraits for P1/P2 (mode 3) or active single player via Pb_09543A and Pb_002A70. */
static int sPb_0953AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x302Cu) == 3u) {              /* 0x0953AA..0x0953B0 cmpi.w #$3, $302c(a5) ; bne.w $95402 */
        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3038u)); /* 0x0953B4 */
        push_long(m, r, 0x000953BCu);               /* 0x0953B8 bsr.w $9543a */
        if (Pb_09543A(m, r) < 0) return -1;
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x0953BC */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x0953BE */
        push_word(m, r, 0x0030u);                   /* 0x0953C0 */
        push_word(m, r, 0x0020u);                   /* 0x0953C4 */
        push_word(m, r, 0x0000u);                   /* 0x0953C8 */
        push_long(m, r, r->d[0]);                   /* 0x0953CC */
        push_long(m, r, 0x000953D4u);               /* 0x0953CE jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x0953D4 lea.l $e(a7), a7 */

        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x303Au)); /* 0x0953D8 */
        push_long(m, r, 0x000953E0u);               /* 0x0953DC bsr.w $9543a */
        if (Pb_09543A(m, r) < 0) return -1;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | ((uint8_t)r->d[2] ^ 0x01u); /* 0x0953E0 bchg.b #$0, d2 */
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x0953E4 */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x0953E6 */
        push_word(m, r, 0x0030u);                   /* 0x0953E8 */
        push_word(m, r, 0x00C0u);                   /* 0x0953EC */
        push_word(m, r, 0x0000u);                   /* 0x0953F0 */
        push_long(m, r, r->d[0]);                   /* 0x0953F4 */
        push_long(m, r, 0x000953FCu);               /* 0x0953F6 jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x0953FC lea.l $e(a7), a7 */
    } else {
        uint32_t a0 = a5 + 0x3038u;                 /* 0x095402 lea.l $3038(a5), a0 */
        uint16_t d3w = (uint16_t)(rd16(m, a5 + 0x302Cu) - 1u); /* 0x095406..0x09540A */
        r->a[0] = a0;
        r->d[3] = set_word(r->d[3], d3w);
        r->d[0] = set_word(r->d[0], rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d3w * 2))); /* 0x09540C */
        push_long(m, r, 0x00095414u);               /* 0x095410 bsr.w $9543a */
        if (Pb_09543A(m, r) < 0) return -1;
        if ((uint16_t)r->d[3] != 0u) {              /* 0x095414..0x095416 tst.w d3 ; beq.b $9541c */
            r->d[2] = (r->d[2] & 0xFFFFFF00u) | ((uint8_t)r->d[2] ^ 0x01u); /* 0x095418 bchg.b #$0, d2 */
        }
        push_word(m, r, (uint16_t)r->d[2]);         /* 0x09541C */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x09541E */
        push_word(m, r, 0x0030u);                   /* 0x095420 */
        push_word(m, r, 0x0070u);                   /* 0x095424 */
        push_word(m, r, 0x0000u);                   /* 0x095428 */
        push_long(m, r, r->d[0]);                   /* 0x09542C */
        push_long(m, r, 0x00095434u);               /* 0x09542E jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x095434 lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x095438 rts */
    return 0;
}

/* ROM 0x095556: draw P1/P2 (or shared 1P2P) selection cursor borders around the icon row. */
static int sPb_095556(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;

    if (rd16(m, a5 + 0x302Cu) == 3u && rd16(m, a5 + 0x3038u) == rd16(m, a5 + 0x303Au)) { /* 0x095556..0x09556A */
        d0w = (uint16_t)(rd16(m, a5 + 0x3038u) * 0x20u + 0x18u); /* 0x09556E..0x095572 */
        d1w = 0x00B4u;                              /* 0x095576 move.w #$b4, d1 */
        r->d[0] = (uint32_t)d0w;                    /* mulu.w sets full long, addi.w #0x18 */
        r->d[1] = set_word(r->d[1], d1w);

        push_word(m, r, 0x0000u);                   /* 0x09557A */
        push_word(m, r, 0x01A0u);                   /* 0x09557E */
        push_word(m, r, d1w);                       /* 0x095582 */
        push_word(m, r, d0w);                       /* 0x095584 */
        push_word(m, r, 0x0000u);                   /* 0x095586 */
        push_long(m, r, 0x0001F174u);               /* 0x09558A */
        push_long(m, r, 0x00095596u);               /* 0x095590 jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x095596 lea.l $e(a7), a7 */

        if ((rd8(m, a5 - 0x0621u) & 0x02u) != 0u && (rd8(m, a5 - 0x03EFu) & 0x01u) == 0u) { /* 0x09559A..0x0955AA */
            push_word(m, r, 0x0000u);               /* 0x0955AC */
            push_word(m, r, 0x01A0u);               /* 0x0955B0 */
            push_word(m, r, d1w);                   /* 0x0955B4 */
            push_word(m, r, d0w);                   /* 0x0955B6 */
            push_word(m, r, 0x0000u);               /* 0x0955B8 */
            push_long(m, r, 0x0001F0DCu);           /* 0x0955BC */
            push_long(m, r, 0x000955C8u);           /* 0x0955C2 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) return -1;
            r->a[7] += 14u;                         /* 0x0955C8 lea.l $e(a7), a7 */
        }
        if ((rd8(m, a5 - 0x0621u) & 0x02u) != 0u && (rd8(m, a5 - 0x03EFu) & 0x02u) == 0u) { /* 0x0955CC..0x0955DC */
            push_word(m, r, 0x0000u);               /* 0x0955DE */
            push_word(m, r, 0x01A0u);               /* 0x0955E2 */
            push_word(m, r, d1w);                   /* 0x0955E6 */
            push_word(m, r, d0w);                   /* 0x0955E8 */
            push_word(m, r, 0x0000u);               /* 0x0955EA */
            push_long(m, r, 0x0001F14Eu);           /* 0x0955EE */
            push_long(m, r, 0x000955FAu);           /* 0x0955F4 jsr $2a70.l */
            if (Pb_002A70(m, r) < 0) return -1;
            r->a[7] += 14u;                         /* 0x0955FA lea.l $e(a7), a7 */
        }
        r->a[7] += 4u;                              /* 0x0956A6 rts */
        return 0;
    }

    if ((rd8(m, a5 + 0x302Du) & 0x01u) != 0u) {     /* 0x095602..0x095608 btst.b #$0, $302d(a5) ; beq.b $95654 */
        uint32_t d2 = 0x0001F090u;                  /* 0x09560A move.l #$1f090, d2 */
        if ((rd8(m, a5 - 0x03EFu) & 0x01u) == 0u && (rd8(m, a5 - 0x0621u) & 0x02u) != 0u) { /* 0x095610..0x09561E */
            d2 = 0x0001F0B6u;                       /* 0x095622 move.l #$1f0b6, d2 */
        }
        d0w = (uint16_t)(rd16(m, a5 + 0x3038u) * 0x20u + 0x18u); /* 0x095628..0x095630 */
        d1w = 0x00B4u;                              /* 0x095634 */
        r->d[0] = (uint32_t)d0w;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = d2;
        push_word(m, r, 0x0000u);                   /* 0x095638 */
        push_word(m, r, 0x01A0u);                   /* 0x09563C */
        push_word(m, r, d1w);                       /* 0x095640 */
        push_word(m, r, d0w);                       /* 0x095642 */
        push_word(m, r, 0x0000u);                   /* 0x095644 */
        push_long(m, r, d2);                        /* 0x095648 */
        push_long(m, r, 0x00095650u);               /* 0x09564A jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x095650 lea.l $e(a7), a7 */
    }

    if ((rd8(m, a5 + 0x302Du) & 0x02u) != 0u) {     /* 0x095654..0x09565A btst.b #$1, $302d(a5) ; beq.b $956a6 */
        uint32_t d2 = 0x0001F102u;                  /* 0x09565C move.l #$1f102, d2 */
        if ((rd8(m, a5 - 0x03EFu) & 0x02u) == 0u && (rd8(m, a5 - 0x0621u) & 0x02u) != 0u) { /* 0x095662..0x095670 */
            d2 = 0x0001F128u;                       /* 0x095674 move.l #$1f128, d2 */
        }
        d0w = (uint16_t)(rd16(m, a5 + 0x303Au) * 0x20u + 0x18u); /* 0x09567A..0x095682 */
        d1w = 0x00B4u;                              /* 0x095686 */
        r->d[0] = (uint32_t)d0w;
        r->d[1] = set_word(r->d[1], d1w);
        r->d[2] = d2;
        push_word(m, r, 0x0000u);                   /* 0x09568A */
        push_word(m, r, 0x01A0u);                   /* 0x09568E */
        push_word(m, r, d1w);                       /* 0x095692 */
        push_word(m, r, d0w);                       /* 0x095694 */
        push_word(m, r, 0x0000u);                   /* 0x095696 */
        push_long(m, r, d2);                        /* 0x09569A */
        push_long(m, r, 0x000956A2u);               /* 0x09569C jsr $2a70.l */
        if (Pb_002A70(m, r) < 0) return -1;
        r->a[7] += 14u;                             /* 0x0956A2 lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                                  /* 0x0956A6 rts */
    return 0;
}

int Pb_094EC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x03F4u)); /* 0x094EC4 move.w -$3f4(a5), d0 */
    push_long(m, r, 0x00094ECCu);                   /* 0x094EC8 bsr.w $94fd8 */
    if (sPb_094FD8(m, r) < 0) return -1;

    push_long(m, r, 0x00094ED0u);                   /* 0x094ECC bsr.w $94f34 */
    if (sPb_094F34(m, r) < 0) return -1;

    push_long(m, r, 0x00094ED4u);                   /* 0x094ED0 bsr.w $9500a */
    if (sPb_09500A(m, r) < 0) return -1;

    r->d[0] = 0xFFFFFFFFu;                          /* 0x094ED4 moveq #$ff, d0 */
    push_long(m, r, 0x00094EDAu);                   /* 0x094ED6 bsr.w $954a4 */
    if (sPb_0954A4(m, r) < 0) return -1;

    push_long(m, r, 0x00094EDEu);                   /* 0x094EDA bsr.w $9507e */
    if (sPb_09507E(m, r) < 0) return -1;

    push_long(m, r, 0x00094EE2u);                   /* 0x094EDE bsr.w $953aa */
    if (sPb_0953AA(m, r) < 0) return -1;

    push_long(m, r, 0x00094EE6u);                   /* 0x094EE2 bsr.w $95556 */
    if (sPb_095556(m, r) < 0) return -1;

    push_long(m, r, 0x00094EEAu);                   /* 0x094EE6 bsr.w $96154 */
    if (Pb_096154(m, r) < 0) return -1;

    r->a[7] += 4u;                                  /* 0x094EEA rts */
    return 0;
}
