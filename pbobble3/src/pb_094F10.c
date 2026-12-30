/* ROM 0x094F10: render character select timer, region prompt, portraits, stat bars, cursors, and WAIT blink. */
#include "pb_auto.h"

/* ROM 0x094FD8: select player-mode X position and draw the countdown timer via Pb_0960AC. */
static int sub_094FD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t mode = rd16(m, a5 + 0x302Cu);
    uint16_t x;
    int rc;

    if (mode == 3u) {                           /* 0x094FD8..0x094FDE cmpi.w #$3, $302c(a5) ; beq.b $94ffc */
        x = 0x0090u;                            /* 0x094FFC move.w #$90, d1 */
    } else if (mode == 1u) {                    /* 0x094FE8..0x094FEE cmpi.w #$1, $302c(a5) ; beq.b $95004 */
        x = 0x0038u;                            /* 0x094FE0 move.w #$38, d1 */
    } else {
        x = 0x00E8u;                            /* 0x094FF0 move.w #$e8, d1 */
    }
    r->d[1] = set_word(r->d[1], x);
    r->d[2] = set_word(r->d[2], 0x0094u);       /* 0x094FE4/0x094FF4/0x095000 move.w #$94, d2 */

    push_long(m, r, 0x00095008u);               /* 0x095004 bsr.w $960ac */
    if ((rc = Pb_0960AC(m, r)) < 0) return rc;
    r->a[7] += 4u;                              /* 0x095008 rts */
    return 0;
}

/* ROM 0x09500A: draw region text prompt (non-Japan) and 2P player labels when both players are active. */
static int sub_09500A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd16(m, 0x001FFFFEu) != 1u) {           /* 0x09500A..0x095012 cmpi.w #$1, $1ffffe.l ; beq.b $9502c */
        r->a[0] = 0x000961DDu;                  /* 0x095014 lea.l $961dd.l, a0 */
        r->d[0] = set_word(r->d[0], 0x0020u);   /* 0x09501A move.w #$20, d0 */
        r->d[1] = set_word(r->d[1], 0x0008u);   /* 0x09501E move.w #$8, d1 */
        r->d[2] = set_word(r->d[2], 0x01A3u);   /* 0x095022 move.w #$1a3, d2 */
        push_long(m, r, 0x0009502Cu);           /* 0x095026 jsr $8a8fa.l */
        if ((rc = Pb_08A8FA(m, r)) < 0) return rc;
    }

    if (rd16(m, a5 + 0x302Cu) == 3u) {          /* 0x09502C..0x095032 cmpi.w #$3, $302c(a5) ; bne.b $9507c */
        push_word(m, r, 0u);                    /* 0x095034..0x095048 P1 label sprite */
        push_word(m, r, 0x01A1u);
        push_word(m, r, 0x0040u);
        push_word(m, r, 0x0078u);
        push_word(m, r, 0u);
        push_long(m, r, 0x0001EFC2u);
        push_long(m, r, 0x00095054u);           /* 0x09504E jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x095054 lea.l $e(a7), a7 */

        push_word(m, r, 0u);                    /* 0x095058..0x09506C P2 label sprite */
        push_word(m, r, 0x01A1u);
        push_word(m, r, 0x0048u);
        push_word(m, r, 0x0080u);
        push_word(m, r, 0u);
        push_long(m, r, 0x0001F028u);
        push_long(m, r, 0x00095078u);           /* 0x095072 jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x095078 lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                              /* 0x09507C rts */
    return 0;
}

/* ROM 0x0954A4: draw the 8 character thumbnail icons with availability-colored frames per bitmask D0. */
static int sub_0954A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00095516u;                  /* 0x0954A4 lea.l $95516(pc), a0 */
    uint32_t a1 = 0x00095536u;                  /* 0x0954A8 lea.l $95536(pc), a1 */
    uint16_t d6w = 0x0018u;                     /* 0x0954AC move.w #$18, d6 */
    uint32_t d7 = 0u;                           /* 0x0954B0 moveq #$0, d7 */
    int rc;

    r->d[6] = set_word(r->d[6], d6w);
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;

    while ((int16_t)(uint16_t)d7 < 8) {         /* 0x09550E..0x095512 cmpi.w #$8, d7 ; blt.b $954b2 */
        uint16_t d5w;

        push_word(m, r, 0u);                    /* 0x0954B2..0x0954C4 */
        push_word(m, r, 0x0166u);
        push_word(m, r, 0x00B4u);
        push_word(m, r, d6w);
        push_word(m, r, 0u);
        push_long(m, r, 0x0001F06Au);
        push_long(m, r, 0x000954D0u);           /* 0x0954CA jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x0954D0 lea.l $e(a7), a7 */

        d5w = rd16(m, a1);                      /* 0x0954D4 move.w (a1), d5 */
        if ((r->d[0] & (1u << (d7 & 31u))) == 0u) { /* 0x0954D6..0x0954D8 btst.l d7, d0 ; bne.b $954de */
            d5w = rd16(m, a1 + 2u);             /* 0x0954DA move.w $2(a1), d5 */
        }
        r->d[5] = set_word(r->d[5], d5w);

        push_long(m, r, r->d[6]);               /* 0x0954DE movem.l d6, -(a7) */
        d6w = (uint16_t)(d6w + 8u);             /* 0x0954E2 addq.w #$8, d6 */
        r->d[6] = set_word(r->d[6], d6w);

        push_word(m, r, 0u);                    /* 0x0954E4..0x0954F4 */
        push_word(m, r, d5w);
        push_word(m, r, 0x00BCu);
        push_word(m, r, d6w);
        push_word(m, r, 0u);
        push_long(m, r, rd32(m, a0));
        push_long(m, r, 0x000954FCu);           /* 0x0954F6 jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x0954FC lea.l $e(a7), a7 */

        r->d[6] = rd32(m, r->a[7]);             /* 0x095500 movem.l (a7)+, d6 */
        r->a[7] += 4u;
        d6w = (uint16_t)((uint16_t)r->d[6] + 0x20u); /* 0x095504 addi.w #$20, d6 */
        r->d[6] = set_word(r->d[6], d6w);
        a0 += 4u;                               /* 0x095508 addq.w #$4, a0 */
        a1 += 4u;                               /* 0x09550A addq.w #$4, a1 */
        r->a[0] = a0;
        r->a[1] = a1;
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u)); /* 0x09550C addq.w #$1, d7 */
        r->d[7] = d7;
    }

    r->a[7] += 4u;                              /* 0x095514 rts */
    return 0;
}

/* ROM 0x0953AA: draw selected character portrait(s) via Pb_09543A and Pb_002A70. */
static int sub_0953AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd16(m, a5 + 0x302Cu) == 3u) {          /* 0x0953AA..0x0953B0 cmpi.w #$3, $302c(a5) ; bne.w $95402 */
        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3038u)); /* 0x0953B4 */
        push_long(m, r, 0x000953BCu);           /* 0x0953B8 bsr.w $9543a */
        if ((rc = Pb_09543A(m, r)) < 0) return rc;
        push_word(m, r, (uint16_t)r->d[2]);     /* 0x0953BC..0x0953CC */
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, 0x0030u);
        push_word(m, r, 0x0020u);
        push_word(m, r, 0u);
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x000953D4u);           /* 0x0953CE jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x0953D4 lea.l $e(a7), a7 */

        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x303Au)); /* 0x0953D8 */
        push_long(m, r, 0x000953E0u);           /* 0x0953DC bsr.w $9543a */
        if ((rc = Pb_09543A(m, r)) < 0) return rc;
        r->d[2] ^= 1u;                          /* 0x0953E0 bchg.b #$0, d2 */
        push_word(m, r, (uint16_t)r->d[2]);     /* 0x0953E4..0x0953F4 */
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, 0x0030u);
        push_word(m, r, 0x00C0u);
        push_word(m, r, 0u);
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x000953FCu);           /* 0x0953F6 jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x0953FC lea.l $e(a7), a7 */
    } else {
        uint16_t d3w = (uint16_t)(rd16(m, a5 + 0x302Cu) - 1u); /* 0x095406..0x09540A */
        uint32_t a0 = a5 + 0x3038u;             /* 0x095402 lea.l $3038(a5), a0 */
        r->a[0] = a0;
        r->d[3] = set_word(r->d[3], d3w);
        r->d[0] = set_word(r->d[0], rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d3w * 2u)); /* 0x09540C */
        push_long(m, r, 0x00095414u);           /* 0x095410 bsr.w $9543a */
        if ((rc = Pb_09543A(m, r)) < 0) return rc;
        if (d3w != 0u) {                        /* 0x095414..0x095416 tst.w d3 ; beq.b $9541c */
            r->d[2] ^= 1u;                      /* 0x095418 bchg.b #$0, d2 */
        }
        push_word(m, r, (uint16_t)r->d[2]);     /* 0x09541C..0x09542C */
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, 0x0030u);
        push_word(m, r, 0x0070u);
        push_word(m, r, 0u);
        push_long(m, r, r->d[0]);
        push_long(m, r, 0x00095434u);           /* 0x09542E jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x095434 lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                              /* 0x095438 rts */
    return 0;
}

/* ROM 0x0950C8: draw the 7-glyph character name/stats strip and optional difficulty stars at (D1.w, D2.w). */
static int sub_0950C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, 0x000951A0u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x0950C8..0x0950CC */
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)((uint16_t)r->d[2] + 0x10u); /* 0x0950D0 addi.w #$10, d2 */
    uint16_t d3w = d1w;                         /* 0x0950D4 move.w d1, d3 */
    uint32_t d7 = 6u;                           /* 0x0950D6 moveq #$6, d7 */
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t d0 = 0u;
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t d4w;
    int rc;

    for (;;) {
        uint8_t ch = rd8(m, a0);                /* 0x0950D8..0x0950DA moveq #$0, d0 ; move.b (a0)+, d0 */
        a0 += 1u;
        d0 = (uint32_t)ch;
        if ((ch & 0x80u) != 0u) {               /* 0x0950DC bpl.b $950f0 (no capture reaches it yet, not counted) */
            uint32_t v = (uint32_t)(rd16(m, a5 - 0x0622u) >> 4) & 0x7FFFu; /* 0x0950DE..0x0950E4 */
            uint32_t q = v / 7u;                /* 0x0950EA divu.w #$7, d0 */
            if (q <= 0xFFFFu) {
                v = ((v % 7u) << 16) | q;
            }
            d0 = (v >> 16) | (v << 16);         /* 0x0950EE swap d0 */
        }

        a1 = rd32(m, 0x00095208u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x0950F0..0x0950F8 */
        a2 = 0x00095394u;                       /* 0x0950F4 lea.l $95394(pc), a2 */
        d5w = (uint16_t)((rd16(m, a5 - 0x0622u) & 0x0038u) >> 3); /* 0x0950FC..0x095104 */

        r->d[0] = d0;
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[5] = set_word(r->d[5], d5w);
        r->d[7] = d7;
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;

        push_word(m, r, 0u);                    /* 0x095106..0x095116 */
        push_word(m, r, rd16(m, a2 + (uint32_t)(int32_t)(int16_t)d0 * 2u));
        push_word(m, r, d2w);
        push_word(m, r, d3w);
        push_word(m, r, 0u);
        push_long(m, r, rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d5w * 4u));
        push_long(m, r, 0x00095120u);           /* 0x09511A jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x095120 lea.l $e(a7), a7 */

        d3w = (uint16_t)(d3w + 0x10u);          /* 0x095124 addi.w #$10, d3 */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x095128 dbra d7, $950d8 */
        if ((uint16_t)d7 == 0xFFFFu) {
            break;
        }
    }

    d2w = (uint16_t)(d2w - 4u);                 /* 0x09512C subq.w #$4, d2 */
    if (rd8(m, a0++) != 0u) {                   /* 0x09512E..0x095130 tst.b (a0)+ ; beq.b $95164 */
        d3w = (uint16_t)(d1w + 0x20u);          /* 0x095132..0x095136 */
        d4w = d2w;
        if ((rd8(m, a5 - 0x0621u) & 0x20u) != 0u) { /* 0x09513A..0x095140 btst.b #$5, -$621(a5) ; beq.b $95144 */
            d4w = (uint16_t)(d4w - 4u);         /* 0x095142 subq.w #$4, d4 */
        }
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[7] = d7;
        r->a[0] = a0;

        push_word(m, r, 0u);                    /* 0x095144..0x095154 */
        push_word(m, r, 0x01A7u);
        push_word(m, r, d4w);
        push_word(m, r, d3w);
        push_word(m, r, 0x8000u);
        push_long(m, r, 0x0001E7A2u);
        push_long(m, r, 0x00095160u);           /* 0x09515A jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x095160 lea.l $e(a7), a7 */
    }

    d2w = (uint16_t)(d2w + 0x14u);              /* 0x095164 addi.w #$14, d2 */
    if (rd8(m, a0++) != 0u) {                   /* 0x095168..0x09516A tst.b (a0)+ ; beq.b $9519e */
        d3w = (uint16_t)(d1w + 0x20u);          /* 0x09516C..0x095170 */
        d4w = d2w;
        if ((rd8(m, a5 - 0x0621u) & 0x20u) != 0u) { /* 0x095174..0x09517A btst.b #$5, -$621(a5) ; beq.b $9517e */
            d4w = (uint16_t)(d4w - 4u);         /* 0x09517C subq.w #$4, d4 */
        }
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], d3w);
        r->d[4] = set_word(r->d[4], d4w);
        r->d[7] = d7;
        r->a[0] = a0;

        push_word(m, r, 2u);                    /* 0x09517E..0x09518E */
        push_word(m, r, 0x01A7u);
        push_word(m, r, d4w);
        push_word(m, r, d3w);
        push_word(m, r, 0x8000u);
        push_long(m, r, 0x0001E7A2u);
        push_long(m, r, 0x0009519Au);           /* 0x095194 jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x09519A lea.l $e(a7), a7 */
    }

    r->d[2] = set_word(r->d[2], d2w);
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[7] += 4u;                              /* 0x09519E rts */
    return 0;
}

/* ROM 0x09507E: draw character stat strips for active P1/P2 selections via 0x0950C8. */
static int sub_09507E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd16(m, a5 + 0x302Cu) == 3u) {          /* 0x09507E..0x095084 cmpi.w #$3, $302c(a5) ; bne.w $950ac */
        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x3038u)); /* 0x095088 */
        r->d[1] = set_word(r->d[1], 0x0018u);   /* 0x09508C */
        r->d[2] = set_word(r->d[2], 0x008Cu);   /* 0x095090 */
        push_long(m, r, 0x00095098u);           /* 0x095094 bsr.w $950c8 */
        if ((rc = sub_0950C8(m, r)) < 0) return rc;

        r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x303Au)); /* 0x095098 */
        r->d[1] = set_word(r->d[1], 0x00B8u);   /* 0x09509C */
        r->d[2] = set_word(r->d[2], 0x008Cu);   /* 0x0950A0 */
        push_long(m, r, 0x000950A8u);           /* 0x0950A4 bsr.w $950c8 */
        if ((rc = sub_0950C8(m, r)) < 0) return rc;
    } else {
        uint32_t a0 = a5 + 0x3038u;             /* 0x0950AC lea.l $3038(a5), a0 */
        uint16_t d2w = (uint16_t)(rd16(m, a5 + 0x302Cu) - 1u); /* 0x0950B0..0x0950B4 */
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d2w * 2u)); /* 0x0950B6 */
        r->d[1] = set_word(r->d[1], 0x0068u);   /* 0x0950BA */
        r->d[2] = set_word(r->d[2], 0x008Cu);   /* 0x0950BE */
        push_long(m, r, 0x000950C6u);           /* 0x0950C2 bsr.w $950c8 */
        if ((rc = sub_0950C8(m, r)) < 0) return rc;
    }

    r->a[7] += 4u;                              /* 0x0950C6 rts */
    return 0;
}

/* ROM 0x095556: draw P1/P2 selection cursors (combined 1P/2P cursor if both hover on the same character). */
static int sub_095556(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t mode = rd16(m, a5 + 0x302Cu);
    uint16_t p1 = rd16(m, a5 + 0x3038u);
    uint16_t p2 = rd16(m, a5 + 0x303Au);
    uint8_t flags3ef = rd8(m, a5 - 0x03EFu);
    uint8_t flags621 = rd8(m, a5 - 0x0621u);
    int rc;

    if (mode == 3u) {                           /* 0x095556..0x09555C */
        r->d[0] = set_word(r->d[0], p1);        /* 0x095560 */
        r->d[1] = set_word(r->d[1], p2);        /* 0x095564 */
    }
    if (mode == 3u && p1 == p2) {               /* 0x095568..0x09556A */
        uint32_t d0 = (uint32_t)p1 * 0x20u;     /* 0x09556E mulu.w #$20, d0 */
        uint16_t d0w = (uint16_t)(d0 + 0x18u);  /* 0x095572 addi.w #$18, d0 */
        uint16_t d1w = 0x00B4u;                 /* 0x095576 move.w #$b4, d1 */
        d0 = set_word(d0, d0w);
        r->d[0] = d0;
        r->d[1] = set_word(r->d[1], d1w);

        push_word(m, r, 0u);                    /* 0x09557A..0x09558A */
        push_word(m, r, 0x01A0u);
        push_word(m, r, d1w);
        push_word(m, r, d0w);
        push_word(m, r, 0u);
        push_long(m, r, 0x0001F174u);
        push_long(m, r, 0x00095596u);           /* 0x095590 jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                         /* 0x095596 lea.l $e(a7), a7 */

        if ((flags621 & 0x02u) != 0u && (flags3ef & 0x01u) == 0u) { /* 0x09559A..0x0955AA */
            push_word(m, r, 0u);                /* 0x0955AC..0x0955BC */
            push_word(m, r, 0x01A0u);
            push_word(m, r, d1w);
            push_word(m, r, d0w);
            push_word(m, r, 0u);
            push_long(m, r, 0x0001F0DCu);
            push_long(m, r, 0x000955C8u);       /* 0x0955C2 jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
            r->a[7] += 14u;                     /* 0x0955C8 lea.l $e(a7), a7 */
        }
        if ((flags621 & 0x02u) != 0u && (flags3ef & 0x02u) == 0u) { /* 0x0955CC..0x0955DC */
            push_word(m, r, 0u);                /* 0x0955DE..0x0955EE */
            push_word(m, r, 0x01A0u);
            push_word(m, r, d1w);
            push_word(m, r, d0w);
            push_word(m, r, 0u);
            push_long(m, r, 0x0001F14Eu);
            push_long(m, r, 0x000955FAu);       /* 0x0955F4 jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
            r->a[7] += 14u;                     /* 0x0955FA lea.l $e(a7), a7 */
        }
    } else {
        uint8_t active = rd8(m, a5 + 0x302Du);
        if ((active & 0x01u) != 0u) {           /* 0x095602..0x095608 btst.b #$0, $302d(a5) ; beq.b $95654 */
            uint32_t d2 = 0x0001F090u;          /* 0x09560A move.l #$1f090, d2 */
            uint32_t d0;
            uint16_t d0w, d1w;
            if ((flags3ef & 0x01u) == 0u && (flags621 & 0x02u) != 0u) { /* 0x095610..0x09561E */
                d2 = 0x0001F0B6u;               /* 0x095622 move.l #$1f0b6, d2 */
            }
            d0 = (uint32_t)p1 * 0x20u;          /* 0x095628..0x09562C */
            d0w = (uint16_t)(d0 + 0x18u);       /* 0x095630 addi.w #$18, d0 */
            d1w = 0x00B4u;                      /* 0x095634 move.w #$b4, d1 */
            d0 = set_word(d0, d0w);
            r->d[0] = d0;
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = d2;

            push_word(m, r, 0u);                /* 0x095638..0x095648 */
            push_word(m, r, 0x01A0u);
            push_word(m, r, d1w);
            push_word(m, r, d0w);
            push_word(m, r, 0u);
            push_long(m, r, d2);
            push_long(m, r, 0x00095650u);       /* 0x09564A jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
            r->a[7] += 14u;                     /* 0x095650 lea.l $e(a7), a7 */
        }
        if ((active & 0x02u) != 0u) {           /* 0x095654..0x09565A btst.b #$1, $302d(a5) ; beq.b $956a6 */
            uint32_t d2 = 0x0001F102u;          /* 0x09565C move.l #$1f102, d2 */
            uint32_t d0;
            uint16_t d0w, d1w;
            if ((flags3ef & 0x02u) == 0u && (flags621 & 0x02u) != 0u) { /* 0x095662..0x095670 */
                d2 = 0x0001F128u;               /* 0x095674 move.l #$1f128, d2 */
            }
            d0 = (uint32_t)p2 * 0x20u;          /* 0x09567A..0x09567E */
            d0w = (uint16_t)(d0 + 0x18u);       /* 0x095682 addi.w #$18, d0 */
            d1w = 0x00B4u;                      /* 0x095686 move.w #$b4, d1 */
            d0 = set_word(d0, d0w);
            r->d[0] = d0;
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = d2;

            push_word(m, r, 0u);                /* 0x09568A..0x09569A */
            push_word(m, r, 0x01A0u);
            push_word(m, r, d1w);
            push_word(m, r, d0w);
            push_word(m, r, 0u);
            push_long(m, r, d2);
            push_long(m, r, 0x000956A2u);       /* 0x09569C jsr $2a70.l */
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
            r->a[7] += 14u;                     /* 0x0956A2 lea.l $e(a7), a7 */
        }
    }

    r->a[7] += 4u;                              /* 0x0956A6 rts */
    return 0;
}

int Pb_094F10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    r->d[0] = 0u;                               /* 0x094F10 moveq #$0, d0 */
    push_long(m, r, 0x00094F16u);               /* 0x094F12 bsr.w $94fd8 */
    if ((rc = sub_094FD8(m, r)) < 0) return rc;

    push_long(m, r, 0x00094F1Au);               /* 0x094F16 bsr.w $9500a */
    if ((rc = sub_09500A(m, r)) < 0) return rc;

    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x03EEu)); /* 0x094F1A move.w -$3ee(a5), d0 */
    push_long(m, r, 0x00094F22u);               /* 0x094F1E bsr.w $954a4 */
    if ((rc = sub_0954A4(m, r)) < 0) return rc;

    push_long(m, r, 0x00094F26u);               /* 0x094F22 bsr.w $953aa */
    if ((rc = sub_0953AA(m, r)) < 0) return rc;

    push_long(m, r, 0x00094F2Au);               /* 0x094F26 bsr.w $9507e */
    if ((rc = sub_09507E(m, r)) < 0) return rc;

    push_long(m, r, 0x00094F2Eu);               /* 0x094F2A bsr.w $95556 */
    if ((rc = sub_095556(m, r)) < 0) return rc;

    push_long(m, r, 0x00094F32u);               /* 0x094F2E bsr.w $96154 */
    if ((rc = Pb_096154(m, r)) < 0) return rc;

    r->a[7] += 4u;                              /* 0x094F32 rts */
    return 0;
}
