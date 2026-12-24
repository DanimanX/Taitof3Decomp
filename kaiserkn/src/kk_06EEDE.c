/* ROM 0x06EEDE: draw 4-character name entry/ranking string via tilemap helper 0x04813E (when A5+0x6A7C != 0) or sprites via Kk_003E3C. */
#include "kk_auto.h"

/* ROM 0x04813E: draw NUL-terminated ASCII string at (A1) into tilemap at (A0) using Kk_048146. */
static int helper_04813E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    int rc;

    for (;;) {
        r->d[0] &= 0xFFFF0000u;                                    /* 0x04813E clr.w d0 */
        d0w = (uint16_t)rd8(m, r->a[1]++);                         /* 0x048140 move.b (a1)+,d0 */
        r->d[0] |= d0w;
        if (d0w == 0u) {                                           /* 0x048142 bne.b $4813c */
            break;
        }
        push_long(m, r, 0x0004813Eu);                              /* 0x04813C bsr.b $48146 */
        rc = Kk_048146(m, r);
        if (rc < 0) return rc;
    }
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x048144 rts */
    return 0;
}

static uint16_t letter_tile(uint16_t ch)
{
    ch = (uint16_t)(ch + 0x1345u);                                 /* 0x06EFDC */
    return (uint16_t)(ch - 0x0041u);                               /* 0x06EFE0 */
}

int Kk_06EEDE(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x06EFE4u) goto L_06EFE4;
    if (r->pc == 0x06EFC0u) {
        /* Inject after the repeated space test. The first already skips spaces. */
        r->d[0] = set_word(r->d[0], 0x0040u);                      /* 0x06EFC0 */
        r->d[0] = set_word(r->d[0], letter_tile((uint16_t)r->d[0])); /* 0x06EFC4 bra */
        r->pc = 0x06EFE4u;
        return 0;
    }

    uint32_t a5 = r->a[5];
    uint32_t regs[13];
    uint32_t sv[7];
    uint32_t a0, a1, a2, a3;
    uint16_t d1w, d2w;
    uint8_t d0b;
    int i, rc;

    if (rd8(m, a5 + 0x6A7Cu) == 0u) {                              /* 0x06EEDE..0x06EEE2 tst.b $6a7c(a5) ; beq.w $6ef68 */
        /* 0x06EF68 */
        for (i = 4; i >= 0; i--) push_long(m, r, r->a[i]);         /* 0x06EF68 movem.l d0-d7/a0-a4,-(a7) */
        for (i = 7; i >= 0; i--) push_long(m, r, r->d[i]);

        a0 = 0x0006EED6u;                                          /* 0x06EF6C lea.l $6eed6(pc),a0 */
        if ((r->d[0] & 0xFFu) != 0u) {                             /* 0x06EF70..0x06EF74 cmpi.b #0,d0 ; beq */
            a0 += 4u;                                              /* 0x06EF76 addq.w #4,a0 */
        }
        r->a[0] = a0;
        a3 = r->a[1];                                              /* 0x06EF78 movea.l a1,a3 */
        r->a[3] = a3;
        d2w = rd16(m, a0);                                         /* 0x06EF7A move.w (a0),d2 */
        r->d[2] = set_word(r->d[2], d2w);
        r->d[3] = set_word(r->d[3], rd16(m, a0 + 2u));             /* 0x06EF7C move.w $2(a0),d3 */
        d1w = 3u;                                                  /* 0x06EF80 move.w #3,d1 */
        r->d[1] = set_word(r->d[1], d1w);
        a2 = r->a[2];

        for (;;) {
            uint16_t d0w = (uint16_t)rd8(m, a3);                   /* 0x06EF84..0x06EF86 move.b (a3),d0 ; andi.w #$ff,d0 */
            r->d[0] = set_word(r->d[0], d0w);
            if ((uint8_t)d1w != rd8(m, a2 + 2u) &&                 /* 0x06EF8A..0x06EF9A cmp.b $2(a2),d1 ; beq ; '/' ; '#' */
                (d0w & 0xFFu) == 0x2Fu) {
                goto skip_char;
            }
            if ((uint8_t)d1w != rd8(m, a2 + 2u) &&
                (d0w & 0xFFu) == 0x23u) {
                goto skip_char;
            }
            if ((uint8_t)d1w == rd8(m, a2 + 2u) &&                 /* 0x06EF9C..0x06EFA6 */
                rd8(m, a2 + 1u) != 0u) {
                goto skip_char;
            }
            if (rd8(m, a3) == 0x20u) {                             /* 0x06EFA8..0x06EFAC cmpi.b #$20,(a3) ; beq */
                goto skip_char;
            }
            if (rd8(m, a3) == 0x2Eu) {                             /* 0x06EFAE..0x06EFB8 */
                d0w = 0x142Bu;
            } else {
                if (rd8(m, a3) == 0x20u) {                         /* 0x06EFBA..0x06EFBE */
                    d0w = 0x0040u;                                 /* not counted: impossible, 0x06EFA8 has already skipped a space at the same (a3) */
                } else if (rd8(m, a3) == 0x23u) {                  /* 0x06EFC6..0x06EFD0 */
                    d0w = 0x005Cu;
                } else if (rd8(m, a3) == 0x2Fu) {                  /* 0x06EFD2..0x06EFD8 */
                    d0w = 0x005Du;
                }
                d0w = letter_tile(d0w);
            }
            r->d[0] = set_word(r->d[0], d0w);
L_06EFE4:
            r->d[4] = 0x000000FFu;                                 /* 0x06EFE4 move.l #$ff,d4 */
            r->d[5] = set_word(r->d[5], 0x035Au);                  /* 0x06EFEA move.w #$35a,d5 */

            /* 0x06EFEE movem.l d1-d3/a0-a3,-(a7) */
            for (i = 3; i >= 0; i--) push_long(m, r, r->a[i]);
            for (i = 3; i >= 1; i--) push_long(m, r, r->d[i]);

            push_long(m, r, 0x0006EFF8u);                          /* 0x06EFF2 jsr $3e3c.l */
            rc = Kk_003E3C(m, r);
            if (rc < 0) return rc;

            /* 0x06EFF8 movem.l (a7)+,d1-d3/a0-a3 */
            for (i = 0; i < 7; i++) {
                sv[i] = rd32(m, r->a[7]);
                r->a[7] += 4u;
            }
            for (i = 0; i < 3; i++) r->d[1 + i] = sv[i];
            for (i = 0; i < 4; i++) r->a[i] = sv[3 + i];
            a3 = r->a[3];
            a2 = r->a[2];
            d2w = (uint16_t)(r->d[2] & 0xFFFFu);
            d1w = (uint16_t)(r->d[1] & 0xFFFFu);

skip_char:
            a3 += 1u;                                              /* 0x06EFFC addq.w #1,a3 */
            r->a[3] = a3;
            d2w = (uint16_t)(d2w - 0x0010u);                       /* 0x06EFFE subi.w #$10,d2 */
            r->d[2] = set_word(r->d[2], d2w);
            d1w = (uint16_t)(d1w - 1u);                            /* 0x06F002 dbra d1,$6ef84 */
            r->d[1] = set_word(r->d[1], d1w);
            if (d1w == 0xFFFFu) {
                break;
            }
        }

        for (i = 0; i < 13; i++) {                                 /* 0x06F006 movem.l (a7)+,d0-d7/a0-a4 */
            regs[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (i = 0; i < 8; i++) r->d[i] = regs[i];
        for (i = 0; i < 5; i++) r->a[i] = regs[8 + i];
        r->pc = rd32(m, r->a[7]);
        r->a[7] += 4u;                                             /* 0x06F00A rts */
        return 0;
    }

    /* 0x06EEE6 movem.l d0-d7/a0-a4,-(a7) */
    for (i = 4; i >= 0; i--) push_long(m, r, r->a[i]);
    for (i = 7; i >= 0; i--) push_long(m, r, r->d[i]);

    d0b = (uint8_t)(r->d[0] & 0xFFu);
    a0 = 0x0006EECAu;                                              /* 0x06EEEA lea.l $6eeca(pc),a0 */
    if (d0b != 2u) {                                               /* 0x06EEEE..0x06EEF2 cmpi.b #2,d0 ; beq */
        a0 += 4u;                                                  /* 0x06EEF4 addq.w #4,a0 */
        if (d0b != 3u) {                                           /* 0x06EEF6..0x06EEFA cmpi.b #3,d0 ; beq */
            a0 += 4u;                                              /* 0x06EEFC addq.w #4,a0 */
        }
    }
    r->d[2] = (d0b == 2u) ? 0xC45C0000u : 0xC45E0000u;             /* 0x06EEFE..0x06EF0A */
    a0 = rd32(m, a0);                                              /* 0x06EF10 movea.l (a0),a0 */
    r->a[0] = a0;
    a3 = r->a[1];                                                  /* 0x06EF12 movea.l a1,a3 */
    r->a[3] = a3;
    a2 = r->a[2];
    d1w = 3u;                                                      /* 0x06EF14 move.w #3,d1 */
    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        uint8_t ch = rd8(m, a3);                                   /* 0x06EF18 move.b (a3),$6aa6(a5) */
        wr8(m, a5 + 0x6AA6u, ch);
        if ((uint8_t)d1w != rd8(m, a2 + 2u) &&                     /* 0x06EF1C..0x06EF2C */
            (ch == 0x2Fu || ch == 0x23u)) {
            wr8(m, a5 + 0x6AA6u, 0x20u);                           /* 0x06EF3A move.b #$20,$6aa6(a5) */
        } else if ((uint8_t)d1w == rd8(m, a2 + 2u) &&              /* 0x06EF2E..0x06EF38 */
                   rd8(m, a2 + 1u) != 0u) {
            wr8(m, a5 + 0x6AA6u, 0x20u);                           /* 0x06EF3A */
        }
        wr8(m, a5 + 0x6AA7u, 0u);                                  /* 0x06EF40 move.b #0,$6aa7(a5) */
        a1 = a5 + 0x6AA6u;                                         /* 0x06EF46 lea.l $6aa6(a5),a1 */
        r->a[1] = a1;
        r->d[0] = r->d[2];                                         /* 0x06EF4A move.l d2,d0 */

        /* 0x06EF4C movem.l d0-d2/a0-a3,-(a7) */
        for (i = 3; i >= 0; i--) push_long(m, r, r->a[i]);
        for (i = 2; i >= 0; i--) push_long(m, r, r->d[i]);

        push_long(m, r, 0x0006EF56u);                              /* 0x06EF50 jsr $4813e.l */
        rc = helper_04813E(m, r);
        if (rc < 0) return rc;

        /* 0x06EF56 movem.l (a7)+,d0-d2/a0-a3 */
        for (i = 0; i < 7; i++) {
            sv[i] = rd32(m, r->a[7]);
            r->a[7] += 4u;
        }
        for (i = 0; i < 3; i++) r->d[i] = sv[i];
        for (i = 0; i < 4; i++) r->a[i] = sv[3 + i];

        a0 = r->a[0] - 8u;                                         /* 0x06EF5A subq.w #8,a0 */
        r->a[0] = a0;
        a3 = r->a[3] + 1u;                                         /* 0x06EF5C addq.w #1,a3 */
        r->a[3] = a3;
        d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);                /* 0x06EF5E dbra d1,$6ef18 */
        r->d[1] = set_word(r->d[1], d1w);
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    /* 0x06EF62 movem.l (a7)+,d0-d7/a0-a4 */
    for (i = 0; i < 13; i++) {
        regs[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    for (i = 0; i < 8; i++) r->d[i] = regs[i];
    for (i = 0; i < 5; i++) r->a[i] = regs[8 + i];

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x06EF66 rts */
    return 0;
}
