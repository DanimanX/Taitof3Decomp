/* ROM 0x053588: task segment calling Kk_056C4C, Kk_0055B2, and 0x00A974 (which steps line-RAM banks at 0x626200 and yields at 0x000A86). */
#include "kk_auto.h"

/* ROM 0x00A974: run the first fade-in pass over 7x32 words of line RAM at 0x626200 + (A5-0x7EF8), then yield at 0x000A86. */
static int helper_00A974(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d3w = 0x0000u;                                        /* 0x00A974 moveq #$0, d3 */
    uint16_t d4w = 0x000Fu;                                        /* 0x00A976 moveq #$f, d4 */
    uint16_t d5w = 0x001Fu;                                        /* 0x00A978 move.w #$1f, d5 */
    uint16_t d6w;
    uint16_t d7w;

    r->d[3] = 0u;
    r->d[4] = 0x0000000Fu;
    r->d[5] = set_word(r->d[5], d5w);

    a0 = 0x00626200u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x00A97C..0x00A982 */
    d6w = 6u;                                                      /* 0x00A986 moveq #$6, d6 */
    for (;;) {
        d7w = 0x000Fu;                                             /* 0x00A988 moveq #$f, d7 */
        for (;;) {
            if ((int16_t)d7w <= (int16_t)d3w) {                    /* 0x00A98A..0x00A98C cmp.w d3, d7 ; bgt.b $a9b6 */
                d1w = rd16(m, a0);                                 /* 0x00A98E move.w (a0), d1 */
                if (d1w != 0xFFFFu) {                              /* 0x00A990..0x00A994 cmpi.w #$ffff, d1 ; beq.b $a9b6 */
                    if (d6w == 6u && (int16_t)d7w > 7) {           /* 0x00A996..0x00A9A0 (no capture reaches it yet, not counted) */
                        if (d1w != 0x0FFFu) {                      /* 0x00A9A2..0x00A9A6 */
                            d1w = (uint16_t)(d1w + 0x0101u);       /* 0x00A9A8 */
                            wr16(m, a0, d1w);                      /* 0x00A9AC */
                        }
                    } else {
                        d1w = (uint16_t)(d1w + 0x1111u);           /* 0x00A9B0 addi.w #$1111, d1 */
                        wr16(m, a0, d1w);                          /* 0x00A9B4 move.w d1, (a0) */
                    }
                }
            }
            a0 += 2u;                                              /* 0x00A9B6 addq.w #$2, a0 */
            if (d7w-- == 0u) {                                     /* 0x00A9B8 dbra d7, $a98a */
                break;
            }
        }

        d7w = 0x000Fu;                                             /* 0x00A9BC moveq #$f, d7 */
        for (;;) {
            if ((int16_t)d7w >= (int16_t)d4w) {                    /* 0x00A9BE..0x00A9C0 cmp.w d4, d7 ; blt.b $a9d0 */
                d1w = rd16(m, a0);                                 /* 0x00A9C2 move.w (a0), d1 */
                if (d1w != 0xFFFFu) {                              /* 0x00A9C4..0x00A9C8 cmpi.w #$ffff, d1 ; beq.b $a9d0 */
                    d1w = (uint16_t)(d1w + 0x1111u);               /* 0x00A9CA addi.w #$1111, d1 */
                    wr16(m, a0, d1w);                              /* 0x00A9CE move.w d1, (a0) */
                }
            }
            a0 += 2u;                                              /* 0x00A9D0 addq.w #$2, a0 */
            if (d7w-- == 0u) {                                     /* 0x00A9D2 dbra d7, $a9be */
                break;
            }
        }

        if (d6w-- == 0u) {                                         /* 0x00A9D6 dbra d6, $a988 */
            break;
        }
    }

    r->a[0] = a0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[6] = 0x0000FFFFu;                                         /* moveq set high word 0, dbra ended at FFFF */
    r->d[7] = 0x0000FFFFu;

    push_word(m, r, 1u);                                           /* 0x00A9DA move.w #$1, -(a7) */
    push_long(m, r, 0x0000A9E2u);                                  /* 0x00A9DE jsr $a86.w (task yield) */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_053588(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x053958u) {
        /* The second fade caller resumes here after the display reset. */
        push_long(m, r, 0x05395Eu);                                /* 0x053958 jsr $a974.l */
        r->pc = 0x00A974u;
        return 0;
    }

    if (r->pc == 0x053598u) {
        push_word(m, r, 0x3Bu);                                    /* 0x053598 */
        push_long(m, r, 0x0535A0u);                                /* 0x05359C */
        r->pc = 0x000B56u;
        return 0;
    }

    push_long(m, r, 0x0005358Cu);                                  /* 0x053588 jsr $56c4c(pc) */
    if (Kk_056C4C(m, r) < 0)
        return -1;

    push_long(m, r, 0x00053592u);                                  /* 0x05358C jsr $55b2.l */
    if (Kk_0055B2(m, r) < 0)
        return -1;

    push_long(m, r, 0x00053598u);                                  /* 0x053592 jsr $a974.l */
    return helper_00A974(m, r);                                    /* yields at 0x000A86 */
}
