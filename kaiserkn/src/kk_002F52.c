/* ROM 0x002F52: draw a metasprite: a (rows+1) x (columns+1) block of 16x16 cells into sprite RAM.
 *
 * In:  A0 = first 16-byte sprite entry; A1 = shape stream; D2/D3 = x/y (12 bits), D4 = attribute
 *      (bits 0-7 colour, bit 8 flip x, bit 9 flip y), D5 = zoom word.
 * Out: A0 = entry after the last cell, A1 = end of the stream.
 * Shape stream: rows-1 (byte), columns-1 (byte), base tile (long), then words:
 *      0 = empty cell, tile offset, 0xEnnn t = tile t nnn+1 times, 0xFnnn t = tiles t, t+1, .. t+nnn.
 * Entry: +0 tile low, +2 zoom, +4 x, +6 y, +8 attribute/chain bits, +0xA tile bits 16-17.
 * D5 holds the active run: high word = cells left, low word = step (1: same tile, -1: next tile).
 * The hardware chains the cells in stream order, so a flipped block is written backwards; the ROM has
 * one copy of the code for each flip (0x002F78, 0x0032C6, 0x00366A, 0x003A16) and for each shape
 * (block, one column, one row, one cell). */
#include "kk_auto.h"

#define LO(x) ((uint16_t)(x))

static inline uint32_t swap_w(uint32_t v) { return (v << 16) | (v >> 16); }

/* dbra: decrement the low word, true while it did not wrap to 0xFFFF */
static inline int dbra(uint32_t *d)
{
    *d = set_word(*d, (uint16_t)(*d - 1u));
    return LO(*d) != 0xFFFFu;
}

static inline uint32_t adda_w(uint32_t a, uint32_t d) { return a + (uint32_t)(int32_t)(int16_t)d; }

int Kk_002F52(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2, a3;
    int resumed = 0;

    /* The game never enters in the middle: these entries only exist to validate the nine dead run steps,
     * at their `tst.w d5` with D5 != 0. */
    switch (r->pc) {
    case 0x002FA8u: a2 = r->a[2]; resumed = 1; goto dead_002FAC;
    case 0x0031FCu: a2 = r->a[2]; resumed = 1; goto dead_003200;
    case 0x003124u: a2 = r->a[2]; resumed = 1; goto dead_003128;
    case 0x003546u: a2 = r->a[2]; resumed = 1; goto dead_00354A;
    case 0x003456u: a2 = r->a[2]; resumed = 1; goto dead_00345A;
    case 0x00394Cu: a2 = r->a[2]; resumed = 1; goto dead_003950;
    case 0x00380Eu: a2 = r->a[2]; resumed = 1; goto dead_003812;
    case 0x003CFAu: a2 = r->a[2]; resumed = 1; goto dead_003CFE;
    case 0x003BB0u: a2 = r->a[2]; resumed = 1; goto dead_003BB4;
    default: break;
    }

    push_long(m, r, r->a[3]);                                            /* 0x002F52 movem.l a2-a3,-(a7) */
    push_long(m, r, r->a[2]);
    d2 = set_word(d2, d2 & 0x0FFFu);                                     /* 0x002F56 */
    d3 = set_word(d3, d3 & 0x0FFFu);                                     /* 0x002F5A */
    d4 = set_word(d4, d4 & 0x03FFu);                                     /* 0x002F5E */
    d0 = set_word(d0, LO(d4) >> 8);                                      /* 0x002F62, 0x002F64 */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));                              /* 0x002F66 */
    if (LO(d0) == 0u) goto flip_x;                                       /* 0x002F68 */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));                              /* 0x002F6C */
    if (LO(d0) == 0u) goto flip_y;                                       /* 0x002F6E */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));                              /* 0x002F72 */
    if (LO(d0) == 0u) goto flip_xy;                                      /* 0x002F74 */

    /* ---- no flip ---- */
    wr16(m, a0 + 4u, LO(d2));                                            /* 0x002F78 movem.w d2-d3,$4(a0) */
    wr16(m, a0 + 6u, LO(d3));
    wr16(m, a0 + 2u, LO(d5));                                            /* 0x002F7E */
    d5 = 0u;                                                             /* 0x002F82 */
    d3 = 0u;                                                             /* 0x002F84, 0x002F86 */
    d2 = rd8(m, a1); a1 += 1u;                                           /* 0x002F88 */
    if (d2 != 0u) {                                                      /* 0x002F8A */
        d3 = rd8(m, a1); a1 += 1u;                                       /* 0x002F8E */
        if (d3 != 0u) {                                                  /* 0x002F90 */
            /* rows x columns */
            a2 = rd32(m, a1); a1 += 4u;                                  /* 0x002F94 */
            d1 = set_word(d1, LO(d3));                                   /* 0x002F96 */
            d3 = (d3 << 16) | d3;                                        /* 0x002F98, 0x002F9A */
            d4 = set_word(d4, d4 | 0x0800u);                             /* 0x002F9C */
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x002FA0 */
            d4 = set_word(d4, 0x7C00u);                                  /* 0x002FA4 */
            /* 0x002FA8, 0x002FAA: tst.w d5 / beq always taken, d5 was cleared just above: */
            if (0) {                                                         /* dead in the game: D5 is always 0 here (captured by entering at 0x002FA8 with D5 != 0) */
dead_002FAC:
                if (LO(d5) & 0x8000u)                                        /* 0x002FAC bpl */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));                  /* 0x002FAE next tile */
                d5 = swap_w(d5);                                             /* 0x002FB0 */
                d5 = set_word(d5, (uint16_t)(d5 - 1u));                      /* 0x002FB2 */
                if (LO(d5) == 0u)                                            /* 0x002FB4 */
                    d5 = 0u;                                                 /* 0x002FB6 run finished */
                d5 = swap_w(d5);                                             /* 0x002FB8 */
                goto have_002FAC;                                            /* 0x002FBA bra */
            }
            d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                    /* 0x002FBC move.w (a1)+,d0 */
            if (LO(d0) & 0x8000u) {                                      /* 0x002FBE bpl */
                uint32_t run = 0u;
                if (LO(d0) >= 0xF000u)                                   /* 0x002FC0, 0x002FC4 0xFnnn: ascending tiles */
                    run = 0xFFFFFFFFu;                                   /* 0x002FD0 moveq #-1,d5 */
                else if (LO(d0) >= 0xE000u)                              /* 0x002FC6, 0x002FCA 0xEnnn: the same tile */
                    run = 1u;                                            /* 0x002FCC, 0x002FCE moveq #1,d5 */
                if (run != 0u) {
                    d5 = swap_w(run);                                    /* 0x002FD2 */
                    d5 = set_word(d5, LO(d0) & 0x0FFFu);                 /* 0x002FD4, 0x002FD6 repeat count */
                    d5 = swap_w(d5);                                     /* 0x002FDA */
                    d0 = set_word(d0, rd16(m, a1)); a1 += 2u;            /* 0x002FDC */
                }
            }
have_002FAC:
            if (LO(d0) != 0u) {                                          /* 0x002FDE, 0x002FE0 */
                d0 &= 0xFFFFu;                                           /* 0x002FE2 */
                a3 = a2 + d0;                                            /* 0x002FE8, 0x002FEA */
                wr16(m, a0, (uint16_t)a3);                               /* 0x002FEC, 0x002FEE exg d0,a3 */
                wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));         /* 0x002FF0, 0x002FF2, 0x002FF6 */
                /* 0x002FFA move.l a3,d0: the tile offset is back in d0; 0x002FFC bra */
            } else {
                wr16(m, a0, 0u);                                         /* 0x002FFE empty cell */
            }
            /* 0x003000 bra $30c6 */
            for (;;) {
                a0 += 0x10u;                                             /* 0x0030C6 */
                if (dbra(&d3)) {                                         /* 0x0030CA */
                    if (LO(d5) != 0u) {                                  /* 0x00306A, 0x00306C run active? */
                        if (LO(d5) & 0x8000u)                            /* 0x00306E bpl */
                            d0 = set_word(d0, (uint16_t)(d0 + 1u));      /* 0x003070 next tile */
                        d5 = swap_w(d5);                                 /* 0x003072 */
                        d5 = set_word(d5, (uint16_t)(d5 - 1u));          /* 0x003074 */
                        if (LO(d5) == 0u)                                /* 0x003076 */
                            d5 = 0u;                                     /* 0x003078 run finished */
                        d5 = swap_w(d5);                                 /* 0x00307A, 0x00307C */
                    } else {
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x00307E move.w (a1)+,d0 */
                        if (LO(d0) & 0x8000u) {                          /* 0x003080 bpl */
                            uint32_t run = 0u;
                            if (LO(d0) >= 0xF000u)                       /* 0x003082, 0x003086 0xFnnn: ascending tiles */
                                run = 0xFFFFFFFFu;                       /* 0x003092 moveq #-1,d5 */
                            else if (LO(d0) >= 0xE000u)                  /* 0x003088, 0x00308C 0xEnnn: the same tile */
                                run = 1u;                                /* 0x00308E, 0x003090 moveq #1,d5 */
                            if (run != 0u) {
                                d5 = swap_w(run);                        /* 0x003094 */
                                d5 = set_word(d5, LO(d0) & 0x0FFFu);     /* 0x003096, 0x003098 repeat count */
                                d5 = swap_w(d5);                         /* 0x00309C */
                                d0 = set_word(d0, rd16(m, a1)); a1 += 2u; /* 0x00309E */
                            }
                        }
                    }
                    if (LO(d0) != 0u) {                                  /* 0x0030A0, 0x0030A2 */
                        d0 &= 0xFFFFu;                                   /* 0x0030A4 */
                        a3 = a2 + d0;                                    /* 0x0030AA, 0x0030AC */
                        wr16(m, a0, (uint16_t)a3);                       /* 0x0030AE, 0x0030B0 exg d0,a3 */
                        wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u)); /* 0x0030B2, 0x0030B4, 0x0030B8 */
                        /* 0x0030BC move.l a3,d0: the tile offset is back in d0; 0x0030BE bra */
                    } else {
                        wr16(m, a0, 0u);                                 /* 0x0030C0 empty cell */
                    }
                    wr16(m, a0 + 8u, LO(d4));                            /* 0x0030C2 */
                    continue;
                }
                if (!dbra(&d2)) break;                                   /* 0x0030CE */
                if (LO(d5) != 0u) {                                      /* 0x003004, 0x003006 run active? */
                    if (LO(d5) & 0x8000u)                                /* 0x003008 bpl */
                        d0 = set_word(d0, (uint16_t)(d0 + 1u));          /* 0x00300A next tile */
                    d5 = swap_w(d5);                                     /* 0x00300C */
                    d5 = set_word(d5, (uint16_t)(d5 - 1u));              /* 0x00300E */
                    if (LO(d5) == 0u)                                    /* 0x003010 */
                        d5 = 0u;                                         /* 0x003012 run finished */
                    d5 = swap_w(d5);                                     /* 0x003014, 0x003016 */
                } else {
                    d0 = set_word(d0, rd16(m, a1)); a1 += 2u;            /* 0x003018 move.w (a1)+,d0 */
                    if (LO(d0) & 0x8000u) {                              /* 0x00301A bpl */
                        uint32_t run = 0u;
                        if (LO(d0) >= 0xF000u)                           /* 0x00301C, 0x003020 0xFnnn: ascending tiles */
                            run = 0xFFFFFFFFu;                           /* 0x00302C moveq #-1,d5 */
                        else if (LO(d0) >= 0xE000u)                      /* 0x003022, 0x003026 0xEnnn: the same tile */
                            run = 1u;                                    /* 0x003028, 0x00302A moveq #1,d5 */
                        if (run != 0u) {
                            d5 = swap_w(run);                            /* 0x00302E */
                            d5 = set_word(d5, LO(d0) & 0x0FFFu);         /* 0x003030, 0x003032 repeat count */
                            d5 = swap_w(d5);                             /* 0x003036 */
                            d0 = set_word(d0, rd16(m, a1)); a1 += 2u;    /* 0x003038 */
                        }
                    }
                }
                if (LO(d0) != 0u) {                                      /* 0x00303A, 0x00303C */
                    d0 &= 0xFFFFu;                                       /* 0x00303E */
                    a3 = a2 + d0;                                        /* 0x003044, 0x003046 */
                    wr16(m, a0, (uint16_t)a3);                           /* 0x003048, 0x00304A exg d0,a3 */
                    wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));     /* 0x00304C, 0x00304E, 0x003052 */
                    /* 0x003056 move.l a3,d0: the tile offset is back in d0; 0x003058 bra */
                } else {
                    wr16(m, a0, 0u);                                     /* 0x00305A empty cell */
                }
                wr16(m, a0 + 8u, 0xCC00u);                               /* 0x00305C: first cell of a row */
                d1 = swap_w(d3);                                         /* 0x003062, 0x003064 */
                d3 = set_word(d3, LO(d1));                               /* 0x003066, 0x003068 */
            }
            wr16(m, a0 - 8u, 0x7400u);                                   /* 0x0030D2 */
            goto out;                                                    /* 0x0030D8, 0x0030DC */
        }
        /* one column */
        a2 = rd32(m, a1); a1 += 4u;                                      /* 0x0031EE */
        d4 = set_word(d4, d4 | 0x0800u);                                 /* 0x0031F0 */
        wr16(m, a0 + 8u, LO(d4));                                        /* 0x0031F4 */
        d4 = set_word(d4, 0xCC00u);                                      /* 0x0031F8 */
        /* 0x0031FC, 0x0031FE: tst.w d5 / beq always taken, d5 was cleared just above: */
        if (0) {                                                             /* dead in the game: D5 is always 0 here (captured by entering at 0x0031FC with D5 != 0) */
dead_003200:
            if (LO(d5) & 0x8000u)                                            /* 0x003200 bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                      /* 0x003202 next tile */
            d5 = swap_w(d5);                                                 /* 0x003204 */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                          /* 0x003206 */
            if (LO(d5) == 0u)                                                /* 0x003208 */
                d5 = 0u;                                                     /* 0x00320A run finished */
            d5 = swap_w(d5);                                                 /* 0x00320C */
            goto have_003200;                                                /* 0x00320E bra */
        }
        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                        /* 0x003210 move.w (a1)+,d0 */
        if (LO(d0) & 0x8000u) {                                          /* 0x003212 bpl */
            uint32_t run = 0u;
            if (LO(d0) >= 0xF000u)                                       /* 0x003214, 0x003218 0xFnnn: ascending tiles */
                run = 0xFFFFFFFFu;                                       /* 0x003224 moveq #-1,d5 */
            else if (LO(d0) >= 0xE000u)                                  /* 0x00321A, 0x00321E 0xEnnn: the same tile */
                run = 1u;                                                /* 0x003220, 0x003222 moveq #1,d5 */
            if (run != 0u) {
                d5 = swap_w(run);                                        /* 0x003226 */
                d5 = set_word(d5, LO(d0) & 0x0FFFu);                     /* 0x003228, 0x00322A repeat count */
                d5 = swap_w(d5);                                         /* 0x00322E */
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x003230 */
            }
        }
have_003200:
        if (LO(d0) != 0u) {                                              /* 0x003232, 0x003234 */
            d0 &= 0xFFFFu;                                               /* 0x003236 */
            a3 = a2 + d0;                                                /* 0x00323C, 0x00323E */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x003240, 0x003242 exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x003244, 0x003246, 0x00324A */
            /* 0x00324E move.l a3,d0: the tile offset is back in d0; 0x003250 bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x003252 empty cell */
        }
        /* 0x003254 bra $32b2 */
        while (a0 += 0x10u, dbra(&d2)) {                                 /* 0x0032B2, 0x0032B6 */
            if (LO(d5) != 0u) {                                          /* 0x003256, 0x003258 run active? */
                if (LO(d5) & 0x8000u)                                    /* 0x00325A bpl */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x00325C next tile */
                d5 = swap_w(d5);                                         /* 0x00325E */
                d5 = set_word(d5, (uint16_t)(d5 - 1u));                  /* 0x003260 */
                if (LO(d5) == 0u)                                        /* 0x003262 */
                    d5 = 0u;                                             /* 0x003264 run finished */
                d5 = swap_w(d5);                                         /* 0x003266, 0x003268 */
            } else {
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x00326A move.w (a1)+,d0 */
                if (LO(d0) & 0x8000u) {                                  /* 0x00326C bpl */
                    uint32_t run = 0u;
                    if (LO(d0) >= 0xF000u)                               /* 0x00326E, 0x003272 0xFnnn: ascending tiles */
                        run = 0xFFFFFFFFu;                               /* 0x00327E moveq #-1,d5 */
                    else if (LO(d0) >= 0xE000u)                          /* 0x003274, 0x003278 0xEnnn: the same tile */
                        run = 1u;                                        /* 0x00327A, 0x00327C moveq #1,d5 */
                    if (run != 0u) {
                        d5 = swap_w(run);                                /* 0x003280 */
                        d5 = set_word(d5, LO(d0) & 0x0FFFu);             /* 0x003282, 0x003284 repeat count */
                        d5 = swap_w(d5);                                 /* 0x003288 */
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x00328A */
                    }
                }
            }
            if (LO(d0) != 0u) {                                          /* 0x00328C, 0x00328E */
                d0 &= 0xFFFFu;                                           /* 0x003290 */
                a3 = a2 + d0;                                            /* 0x003296, 0x003298 */
                wr16(m, a0, (uint16_t)a3);                               /* 0x00329A, 0x00329C exg d0,a3 */
                wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));         /* 0x00329E, 0x0032A0, 0x0032A4 */
                /* 0x0032A8 move.l a3,d0: the tile offset is back in d0; 0x0032AA bra */
            } else {
                wr16(m, a0, 0u);                                         /* 0x0032AC empty cell */
            }
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x0032AE */
        }
        wr16(m, a0 - 8u, 0xC400u);                                       /* 0x0032BA */
        goto out;                                                        /* 0x0032C0, 0x0032C4 */
    }
    d3 = rd8(m, a1); a1 += 1u;                                           /* 0x003112 */
    if (d3 != 0u) {                                                      /* 0x003114 */
        /* one row */
        a2 = rd32(m, a1); a1 += 4u;                                      /* 0x003116 */
        d4 = set_word(d4, d4 | 0x0800u);                                 /* 0x003118 */
        wr16(m, a0 + 8u, LO(d4));                                        /* 0x00311C */
        d4 = set_word(d4, 0x7C00u);                                      /* 0x003120 */
        /* 0x003124, 0x003126: tst.w d5 / beq always taken, d5 was cleared just above: */
        if (0) {                                                             /* dead in the game: D5 is always 0 here (captured by entering at 0x003124 with D5 != 0) */
dead_003128:
            if (LO(d5) & 0x8000u)                                            /* 0x003128 bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                      /* 0x00312A next tile */
            d5 = swap_w(d5);                                                 /* 0x00312C */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                          /* 0x00312E */
            if (LO(d5) == 0u)                                                /* 0x003130 */
                d5 = 0u;                                                     /* 0x003132 run finished */
            d5 = swap_w(d5);                                                 /* 0x003134 */
            goto have_003128;                                                /* 0x003136 bra */
        }
        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                        /* 0x003138 move.w (a1)+,d0 */
        if (LO(d0) & 0x8000u) {                                          /* 0x00313A bpl */
            uint32_t run = 0u;
            if (LO(d0) >= 0xF000u)                                       /* 0x00313C, 0x003140 0xFnnn: ascending tiles */
                run = 0xFFFFFFFFu;                                       /* 0x00314C moveq #-1,d5 */
            else if (LO(d0) >= 0xE000u)                                  /* 0x003142, 0x003146 0xEnnn: the same tile */
                run = 1u;                                                /* 0x003148, 0x00314A moveq #1,d5 */
            if (run != 0u) {
                d5 = swap_w(run);                                        /* 0x00314E */
                d5 = set_word(d5, LO(d0) & 0x0FFFu);                     /* 0x003150, 0x003152 repeat count */
                d5 = swap_w(d5);                                         /* 0x003156 */
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x003158 */
            }
        }
have_003128:
        if (LO(d0) != 0u) {                                              /* 0x00315A, 0x00315C */
            d0 &= 0xFFFFu;                                               /* 0x00315E */
            a3 = a2 + d0;                                                /* 0x003164, 0x003166 */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x003168, 0x00316A exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x00316C, 0x00316E, 0x003172 */
            /* 0x003176 move.l a3,d0: the tile offset is back in d0; 0x003178 bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x00317A empty cell */
        }
        /* 0x00317C bra $31da */
        while (a0 += 0x10u, dbra(&d3)) {                                 /* 0x0031DA, 0x0031DE */
            if (LO(d5) != 0u) {                                          /* 0x00317E, 0x003180 run active? */
                if (LO(d5) & 0x8000u)                                    /* 0x003182 bpl */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x003184 next tile */
                d5 = swap_w(d5);                                         /* 0x003186 */
                d5 = set_word(d5, (uint16_t)(d5 - 1u));                  /* 0x003188 */
                if (LO(d5) == 0u)                                        /* 0x00318A */
                    d5 = 0u;                                             /* 0x00318C run finished */
                d5 = swap_w(d5);                                         /* 0x00318E, 0x003190 */
            } else {
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x003192 move.w (a1)+,d0 */
                if (LO(d0) & 0x8000u) {                                  /* 0x003194 bpl */
                    uint32_t run = 0u;
                    if (LO(d0) >= 0xF000u)                               /* 0x003196, 0x00319A 0xFnnn: ascending tiles */
                        run = 0xFFFFFFFFu;                               /* 0x0031A6 moveq #-1,d5 */
                    else if (LO(d0) >= 0xE000u)                          /* 0x00319C, 0x0031A0 0xEnnn: the same tile */
                        run = 1u;                                        /* 0x0031A2, 0x0031A4 moveq #1,d5 */
                    if (run != 0u) {
                        d5 = swap_w(run);                                /* 0x0031A8 */
                        d5 = set_word(d5, LO(d0) & 0x0FFFu);             /* 0x0031AA, 0x0031AC repeat count */
                        d5 = swap_w(d5);                                 /* 0x0031B0 */
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x0031B2 */
                    }
                }
            }
            if (LO(d0) != 0u) {                                          /* 0x0031B4, 0x0031B6 */
                d0 &= 0xFFFFu;                                           /* 0x0031B8 */
                a3 = a2 + d0;                                            /* 0x0031BE, 0x0031C0 */
                wr16(m, a0, (uint16_t)a3);                               /* 0x0031C2, 0x0031C4 exg d0,a3 */
                wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));         /* 0x0031C6, 0x0031C8, 0x0031CC */
                /* 0x0031D0 move.l a3,d0: the tile offset is back in d0; 0x0031D2 bra */
            } else {
                wr16(m, a0, 0u);                                         /* 0x0031D4 empty cell */
            }
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x0031D6 */
        }
        wr16(m, a0 - 8u, 0x7400u);                                       /* 0x0031E2 */
        goto out;                                                        /* 0x0031E8, 0x0031EC */
    }
    /* one cell */
    a2 = rd32(m, a1); a1 += 4u;                                          /* 0x0030DE */
    d0 = set_word(d0, rd16(m, a1));                                      /* 0x0030E0 */
    if (LO(d0) != 0u) {                                                  /* 0x0030E2, 0x0030E4 */
        d0 &= 0xFFFFu;                                                   /* 0x0030E6 */
        a3 = a2 + d0;                                                    /* 0x0030EC, 0x0030EE */
        wr16(m, a0, (uint16_t)a3);                                       /* 0x0030F0, 0x0030F2 exg d0,a3 */
        wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));                 /* 0x0030F4, 0x0030F6, 0x0030FA */
        /* 0x0030FE move.l a3,d0: the tile offset is back in d0; 0x003100 bra */
    } else {
        wr16(m, a0, 0u);                                                 /* 0x003102 empty cell */
    }
    wr16(m, a0 + 8u, LO(d4));                                            /* 0x003104 */
    a0 += 0x10u;                                                         /* 0x003108 */
    goto out;                                                            /* 0x00310C, 0x003110 */

flip_x:
    d7 = (d3 << 16) | LO(d2);                                            /* 0x0032C6, 0x0032C8, 0x0032CA */
    d3 = 0u;                                                             /* 0x0032CC, 0x0032CE */
    d2 = rd8(m, a1); a1 += 1u;                                           /* 0x0032D0 */
    if (d2 != 0u) {                                                      /* 0x0032D2 */
        d3 = rd8(m, a1); a1 += 1u;                                       /* 0x0032D6 */
        if (d3 != 0u) {                                                  /* 0x0032D8 */
            a2 = rd32(m, a1); a1 += 4u;                                  /* 0x0032DC */
            wr16(m, a0 + 2u, LO(d5));                                    /* 0x0032DE */
            d7 = swap_w(d7);                                             /* 0x0032E2 */
            wr32(m, a0 + 4u, d7);                                        /* 0x0032E4 */
            d5 = 0u;                                                     /* 0x0032E8 */
            d4 = set_word(d4, d4 | 0x0900u);                             /* 0x0032EA */
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x0032EE */
            d4 = set_word(d4, 0x7D00u);                                  /* 0x0032F2 */
            d6 = set_word(d6, (uint16_t)((d3 + 1u) << 4));               /* 0x0032F6, 0x0032F8, 0x0032FA */
            d0 = (uint32_t)LO(d6) * LO(d2);                              /* 0x0032FC, 0x0032FE */
            a0 = adda_w(a0, d0);                                         /* 0x003300: last row first */
            d7 = set_word(d7, LO(d0));                                   /* 0x003302 */
            d7 = set_word(d7, (uint16_t)(d7 + d6));                      /* 0x003304 */
            d6 = set_word(d6, (uint16_t)(d6 + d6));                      /* 0x003306 */
            d3 = set_word(d3, (uint16_t)(d3 - 1u));                      /* 0x003308 */
            d1 = set_word(d1, LO(d3));                                   /* 0x00330A */
            d3 = (d3 << 16) | LO(d1);                                    /* 0x00330C, 0x00330E */
            for (;;) {                                                   /* 0x003310 bra $3314 */
                if (LO(d5) != 0u) {                                      /* 0x003314, 0x003316 run active? */
                    if (LO(d5) & 0x8000u)                                /* 0x003318 bpl */
                        d0 = set_word(d0, (uint16_t)(d0 + 1u));          /* 0x00331A next tile */
                    d5 = swap_w(d5);                                     /* 0x00331C */
                    d5 = set_word(d5, (uint16_t)(d5 - 1u));              /* 0x00331E */
                    if (LO(d5) == 0u)                                    /* 0x003320 */
                        d5 = 0u;                                         /* 0x003322 run finished */
                    d5 = swap_w(d5);                                     /* 0x003324, 0x003326 */
                } else {
                    d0 = set_word(d0, rd16(m, a1)); a1 += 2u;            /* 0x003328 move.w (a1)+,d0 */
                    if (LO(d0) & 0x8000u) {                              /* 0x00332A bpl */
                        uint32_t run = 0u;
                        if (LO(d0) >= 0xF000u)                           /* 0x00332C, 0x003330 0xFnnn: ascending tiles */
                            run = 0xFFFFFFFFu;                           /* 0x00333C moveq #-1,d5 */
                        else if (LO(d0) >= 0xE000u)                      /* 0x003332, 0x003336 0xEnnn: the same tile */
                            run = 1u;                                    /* 0x003338, 0x00333A moveq #1,d5 */
                        if (run != 0u) {
                            d5 = swap_w(run);                            /* 0x00333E */
                            d5 = set_word(d5, LO(d0) & 0x0FFFu);         /* 0x003340, 0x003342 repeat count */
                            d5 = swap_w(d5);                             /* 0x003346 */
                            d0 = set_word(d0, rd16(m, a1)); a1 += 2u;    /* 0x003348 */
                        }
                    }
                }
                if (LO(d0) != 0u) {                                      /* 0x00334A, 0x00334C */
                    d0 &= 0xFFFFu;                                       /* 0x00334E */
                    a3 = a2 + d0;                                        /* 0x003354, 0x003356 */
                    wr16(m, a0, (uint16_t)a3);                           /* 0x003358, 0x00335A exg d0,a3 */
                    wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));     /* 0x00335C, 0x00335E, 0x003362 */
                    /* 0x003366 move.l a3,d0: the tile offset is back in d0; 0x003368 bra */
                } else {
                    wr16(m, a0, 0u);                                     /* 0x00336A empty cell */
                }
                if (LO(d2) != 0u)                                        /* 0x00336C, 0x00336E */
                    wr16(m, a0 + 8u, 0xCD00u);                           /* 0x003370 */
                a0 += 0x10u;                                             /* 0x003376 */
                d1 = swap_w(d3);                                         /* 0x00337A, 0x00337C */
                d3 = set_word(d3, LO(d1));                               /* 0x00337E */
                do {
                    if (LO(d5) != 0u) {                                  /* 0x003380, 0x003382 run active? */
                        if (LO(d5) & 0x8000u)                            /* 0x003384 bpl */
                            d0 = set_word(d0, (uint16_t)(d0 + 1u));      /* 0x003386 next tile */
                        d5 = swap_w(d5);                                 /* 0x003388 */
                        d5 = set_word(d5, (uint16_t)(d5 - 1u));          /* 0x00338A */
                        if (LO(d5) == 0u)                                /* 0x00338C */
                            d5 = 0u;                                     /* 0x00338E run finished */
                        d5 = swap_w(d5);                                 /* 0x003390, 0x003392 */
                    } else {
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x003394 move.w (a1)+,d0 */
                        if (LO(d0) & 0x8000u) {                          /* 0x003396 bpl */
                            uint32_t run = 0u;
                            if (LO(d0) >= 0xF000u)                       /* 0x003398, 0x00339C 0xFnnn: ascending tiles */
                                run = 0xFFFFFFFFu;                       /* 0x0033A8 moveq #-1,d5 */
                            else if (LO(d0) >= 0xE000u)                  /* 0x00339E, 0x0033A2 0xEnnn: the same tile */
                                run = 1u;                                /* 0x0033A4, 0x0033A6 moveq #1,d5 */
                            if (run != 0u) {
                                d5 = swap_w(run);                        /* 0x0033AA */
                                d5 = set_word(d5, LO(d0) & 0x0FFFu);     /* 0x0033AC, 0x0033AE repeat count */
                                d5 = swap_w(d5);                         /* 0x0033B2 */
                                d0 = set_word(d0, rd16(m, a1)); a1 += 2u; /* 0x0033B4 */
                            }
                        }
                    }
                    if (LO(d0) != 0u) {                                  /* 0x0033B6, 0x0033B8 */
                        d0 &= 0xFFFFu;                                   /* 0x0033BA */
                        a3 = a2 + d0;                                    /* 0x0033C0, 0x0033C2 */
                        wr16(m, a0, (uint16_t)a3);                       /* 0x0033C4, 0x0033C6 exg d0,a3 */
                        wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u)); /* 0x0033C8, 0x0033CA, 0x0033CE */
                        /* 0x0033D2 move.l a3,d0: the tile offset is back in d0; 0x0033D4 bra */
                    } else {
                        wr16(m, a0, 0u);                                 /* 0x0033D6 empty cell */
                    }
                    wr16(m, a0 + 8u, LO(d4));                            /* 0x0033D8 */
                    a0 += 0x10u;                                         /* 0x0033DC */
                } while (dbra(&d3));                                     /* 0x0033E0 */
                if (!dbra(&d2)) break;                                   /* 0x0033E4 */
                a0 -= (uint32_t)(int32_t)(int16_t)d6;                    /* 0x003312 suba.w d6,a0: previous row */
            }
            d6 = set_word(d6, LO(d6) >> 1);                              /* 0x0033E8 */
            d7 = set_word(d7, (uint16_t)(d7 - d6));                      /* 0x0033EA */
            a0 = adda_w(a0, d7);                                         /* 0x0033EC */
            wr16(m, a0 - 8u, 0x7500u);                                   /* 0x0033EE */
            goto out;                                                    /* 0x0033F4, 0x0033F8 */
        }
        /* one column, written from the last entry back */
        a2 = rd32(m, a1); a1 += 4u;                                      /* 0x003520 */
        wr16(m, a0 + 2u, LO(d5));                                        /* 0x003522 */
        d7 = swap_w(d7);                                                 /* 0x003526 */
        wr32(m, a0 + 4u, d7);                                            /* 0x003528 */
        d5 = 0u;                                                         /* 0x00352C */
        d4 = set_word(d4, d4 | 0x0900u);                                 /* 0x00352E */
        wr16(m, a0 + 8u, LO(d4));                                        /* 0x003532 */
        d6 = set_word(d6, (uint16_t)(d2 << 4));                          /* 0x003536, 0x003538 */
        a0 = adda_w(a0, d6);                                             /* 0x00353A */
        wr16(m, a0 + 8u, 0xC500u);                                       /* 0x00353C */
        d4 = set_word(d4, 0xCD00u);                                      /* 0x003542 */
        /* 0x003546, 0x003548: tst.w d5 / beq always taken, d5 was cleared just above: */
        if (0) {                                                             /* dead in the game: D5 is always 0 here (captured by entering at 0x003546 with D5 != 0) */
dead_00354A:
            if (LO(d5) & 0x8000u)                                            /* 0x00354A bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                      /* 0x00354C next tile */
            d5 = swap_w(d5);                                                 /* 0x00354E */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                          /* 0x003550 */
            if (LO(d5) == 0u)                                                /* 0x003552 */
                d5 = 0u;                                                     /* 0x003554 run finished */
            d5 = swap_w(d5);                                                 /* 0x003556 */
            goto have_00354A;                                                /* 0x003558 bra */
        }
        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                        /* 0x00355A move.w (a1)+,d0 */
        if (LO(d0) & 0x8000u) {                                          /* 0x00355C bpl */
            uint32_t run = 0u;
            if (LO(d0) >= 0xF000u)                                       /* 0x00355E, 0x003562 0xFnnn: ascending tiles */
                run = 0xFFFFFFFFu;                                       /* 0x00356E moveq #-1,d5 */
            else if (LO(d0) >= 0xE000u)                                  /* 0x003564, 0x003568 0xEnnn: the same tile */
                run = 1u;                                                /* 0x00356A, 0x00356C moveq #1,d5 */
            if (run != 0u) {
                d5 = swap_w(run);                                        /* 0x003570 */
                d5 = set_word(d5, LO(d0) & 0x0FFFu);                     /* 0x003572, 0x003574 repeat count */
                d5 = swap_w(d5);                                         /* 0x003578 */
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x00357A */
            }
        }
have_00354A:
        if (LO(d0) != 0u) {                                              /* 0x00357C, 0x00357E */
            d0 &= 0xFFFFu;                                               /* 0x003580 */
            a3 = a2 + d0;                                                /* 0x003586, 0x003588 */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x00358A, 0x00358C exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x00358E, 0x003590, 0x003594 */
            /* 0x003598 move.l a3,d0: the tile offset is back in d0; 0x00359A bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x00359C empty cell */
        }
        d2 = set_word(d2, (uint16_t)(d2 - 1u));                          /* 0x00359E, 0x0035A0 */
        while (a0 -= 0x10u, dbra(&d2)) {                                 /* 0x0035FE, 0x003602 */
            if (LO(d5) != 0u) {                                          /* 0x0035A2, 0x0035A4 run active? */
                if (LO(d5) & 0x8000u)                                    /* 0x0035A6 bpl */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x0035A8 next tile */
                d5 = swap_w(d5);                                         /* 0x0035AA */
                d5 = set_word(d5, (uint16_t)(d5 - 1u));                  /* 0x0035AC */
                if (LO(d5) == 0u)                                        /* 0x0035AE */
                    d5 = 0u;                                             /* 0x0035B0 run finished */
                d5 = swap_w(d5);                                         /* 0x0035B2, 0x0035B4 */
            } else {
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x0035B6 move.w (a1)+,d0 */
                if (LO(d0) & 0x8000u) {                                  /* 0x0035B8 bpl */
                    uint32_t run = 0u;
                    if (LO(d0) >= 0xF000u)                               /* 0x0035BA, 0x0035BE 0xFnnn: ascending tiles */
                        run = 0xFFFFFFFFu;                               /* 0x0035CA moveq #-1,d5 */
                    else if (LO(d0) >= 0xE000u)                          /* 0x0035C0, 0x0035C4 0xEnnn: the same tile */
                        run = 1u;                                        /* 0x0035C6, 0x0035C8 moveq #1,d5 */
                    if (run != 0u) {
                        d5 = swap_w(run);                                /* 0x0035CC */
                        d5 = set_word(d5, LO(d0) & 0x0FFFu);             /* 0x0035CE, 0x0035D0 repeat count */
                        d5 = swap_w(d5);                                 /* 0x0035D4 */
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x0035D6 */
                    }
                }
            }
            if (LO(d0) != 0u) {                                          /* 0x0035D8, 0x0035DA */
                d0 &= 0xFFFFu;                                           /* 0x0035DC */
                a3 = a2 + d0;                                            /* 0x0035E2, 0x0035E4 */
                wr16(m, a0, (uint16_t)a3);                               /* 0x0035E6, 0x0035E8 exg d0,a3 */
                wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));         /* 0x0035EA, 0x0035EC, 0x0035F0 */
                /* 0x0035F4 move.l a3,d0: the tile offset is back in d0; 0x0035F6 bra */
            } else {
                wr16(m, a0, 0u);                                         /* 0x0035F8 empty cell */
            }
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x0035FA */
        }
        if (LO(d5) != 0u) {                                              /* 0x003606, 0x003608 run active? */
            if (LO(d5) & 0x8000u)                                        /* 0x00360A bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                  /* 0x00360C next tile */
            d5 = swap_w(d5);                                             /* 0x00360E */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                      /* 0x003610 */
            if (LO(d5) == 0u)                                            /* 0x003612 */
                d5 = 0u;                                                 /* 0x003614 run finished */
            d5 = swap_w(d5);                                             /* 0x003616, 0x003618 */
        } else {
            d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                    /* 0x00361A move.w (a1)+,d0 */
            if (LO(d0) & 0x8000u) {                                      /* 0x00361C bpl */
                uint32_t run = 0u;
                if (LO(d0) >= 0xF000u)                                   /* 0x00361E, 0x003622 0xFnnn: ascending tiles */
                    run = 0xFFFFFFFFu;                                   /* 0x00362E moveq #-1,d5 */
                else if (LO(d0) >= 0xE000u)                              /* 0x003624, 0x003628 0xEnnn: the same tile */
                    run = 1u;                                            /* 0x00362A, 0x00362C moveq #1,d5 */
                if (run != 0u) {
                    d5 = swap_w(run);                                    /* 0x003630 */
                    d5 = set_word(d5, LO(d0) & 0x0FFFu);                 /* 0x003632, 0x003634 repeat count */
                    d5 = swap_w(d5);                                     /* 0x003638 */
                    d0 = set_word(d0, rd16(m, a1)); a1 += 2u;            /* 0x00363A */
                }
            }
        }
        if (LO(d0) != 0u) {                                              /* 0x00363C, 0x00363E */
            d0 &= 0xFFFFu;                                               /* 0x003640 */
            a3 = a2 + d0;                                                /* 0x003646, 0x003648 */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x00364A, 0x00364C exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x00364E, 0x003650, 0x003654 */
            /* 0x003658 move.l a3,d0: the tile offset is back in d0; 0x00365A bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x00365C empty cell */
        }
        d6 = set_word(d6, (uint16_t)(d6 + 0x10u));                       /* 0x00365E */
        a0 = adda_w(a0, d6);                                             /* 0x003662 */
        goto out;                                                        /* 0x003664, 0x003668 */
    }
    d3 = rd8(m, a1); a1 += 1u;                                           /* 0x003438 */
    if (d3 != 0u) {                                                      /* 0x00343A */
        /* one row */
        a2 = rd32(m, a1); a1 += 4u;                                      /* 0x00343C */
        wr16(m, a0 + 2u, LO(d5));                                        /* 0x00343E */
        d7 = swap_w(d7);                                                 /* 0x003442 */
        wr32(m, a0 + 4u, d7);                                            /* 0x003444 */
        d5 = 0u;                                                         /* 0x003448 */
        d4 = set_word(d4, d4 | 0x0900u);                                 /* 0x00344A */
        wr16(m, a0 + 8u, LO(d4));                                        /* 0x00344E */
        d4 = set_word(d4, 0x7D00u);                                      /* 0x003452 */
        /* 0x003456, 0x003458: tst.w d5 / beq always taken, d5 was cleared just above: */
        if (0) {                                                             /* dead in the game: D5 is always 0 here (captured by entering at 0x003456 with D5 != 0) */
dead_00345A:
            if (LO(d5) & 0x8000u)                                            /* 0x00345A bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                      /* 0x00345C next tile */
            d5 = swap_w(d5);                                                 /* 0x00345E */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                          /* 0x003460 */
            if (LO(d5) == 0u)                                                /* 0x003462 */
                d5 = 0u;                                                     /* 0x003464 run finished */
            d5 = swap_w(d5);                                                 /* 0x003466 */
            goto have_00345A;                                                /* 0x003468 bra */
        }
        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                        /* 0x00346A move.w (a1)+,d0 */
        if (LO(d0) & 0x8000u) {                                          /* 0x00346C bpl */
            uint32_t run = 0u;
            if (LO(d0) >= 0xF000u)                                       /* 0x00346E, 0x003472 0xFnnn: ascending tiles */
                run = 0xFFFFFFFFu;                                       /* 0x00347E moveq #-1,d5 */
            else if (LO(d0) >= 0xE000u)                                  /* 0x003474, 0x003478 0xEnnn: the same tile */
                run = 1u;                                                /* 0x00347A, 0x00347C moveq #1,d5 */
            if (run != 0u) {
                d5 = swap_w(run);                                        /* 0x003480 */
                d5 = set_word(d5, LO(d0) & 0x0FFFu);                     /* 0x003482, 0x003484 repeat count */
                d5 = swap_w(d5);                                         /* 0x003488 */
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x00348A */
            }
        }
have_00345A:
        if (LO(d0) != 0u) {                                              /* 0x00348C, 0x00348E */
            d0 &= 0xFFFFu;                                               /* 0x003490 */
            a3 = a2 + d0;                                                /* 0x003496, 0x003498 */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x00349A, 0x00349C exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x00349E, 0x0034A0, 0x0034A4 */
            /* 0x0034A8 move.l a3,d0: the tile offset is back in d0; 0x0034AA bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x0034AC empty cell */
        }
        /* 0x0034AE bra $350c */
        while (a0 += 0x10u, dbra(&d3)) {                                 /* 0x00350C, 0x003510 */
            if (LO(d5) != 0u) {                                          /* 0x0034B0, 0x0034B2 run active? */
                if (LO(d5) & 0x8000u)                                    /* 0x0034B4 bpl */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x0034B6 next tile */
                d5 = swap_w(d5);                                         /* 0x0034B8 */
                d5 = set_word(d5, (uint16_t)(d5 - 1u));                  /* 0x0034BA */
                if (LO(d5) == 0u)                                        /* 0x0034BC */
                    d5 = 0u;                                             /* 0x0034BE run finished */
                d5 = swap_w(d5);                                         /* 0x0034C0, 0x0034C2 */
            } else {
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x0034C4 move.w (a1)+,d0 */
                if (LO(d0) & 0x8000u) {                                  /* 0x0034C6 bpl */
                    uint32_t run = 0u;
                    if (LO(d0) >= 0xF000u)                               /* 0x0034C8, 0x0034CC 0xFnnn: ascending tiles */
                        run = 0xFFFFFFFFu;                               /* 0x0034D8 moveq #-1,d5 */
                    else if (LO(d0) >= 0xE000u)                          /* 0x0034CE, 0x0034D2 0xEnnn: the same tile */
                        run = 1u;                                        /* 0x0034D4, 0x0034D6 moveq #1,d5 */
                    if (run != 0u) {
                        d5 = swap_w(run);                                /* 0x0034DA */
                        d5 = set_word(d5, LO(d0) & 0x0FFFu);             /* 0x0034DC, 0x0034DE repeat count */
                        d5 = swap_w(d5);                                 /* 0x0034E2 */
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x0034E4 */
                    }
                }
            }
            if (LO(d0) != 0u) {                                          /* 0x0034E6, 0x0034E8 */
                d0 &= 0xFFFFu;                                           /* 0x0034EA */
                a3 = a2 + d0;                                            /* 0x0034F0, 0x0034F2 */
                wr16(m, a0, (uint16_t)a3);                               /* 0x0034F4, 0x0034F6 exg d0,a3 */
                wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));         /* 0x0034F8, 0x0034FA, 0x0034FE */
                /* 0x003502 move.l a3,d0: the tile offset is back in d0; 0x003504 bra */
            } else {
                wr16(m, a0, 0u);                                         /* 0x003506 empty cell */
            }
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x003508 */
        }
        wr16(m, a0 - 8u, 0x7500u);                                       /* 0x003514 */
        goto out;                                                        /* 0x00351A, 0x00351E */
    }
    /* one cell */
    a2 = rd32(m, a1); a1 += 4u;                                          /* 0x0033FA */
    wr16(m, a0 + 2u, LO(d5));                                            /* 0x0033FC */
    d7 = swap_w(d7);                                                     /* 0x003400 */
    wr32(m, a0 + 4u, d7);                                                /* 0x003402 */
    d0 = set_word(d0, rd16(m, a1));                                      /* 0x003406 */
    if (LO(d0) != 0u) {                                                  /* 0x003408, 0x00340A */
        d0 &= 0xFFFFu;                                                   /* 0x00340C */
        a3 = a2 + d0;                                                    /* 0x003412, 0x003414 */
        wr16(m, a0, (uint16_t)a3);                                       /* 0x003416, 0x003418 exg d0,a3 */
        wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));                 /* 0x00341A, 0x00341C, 0x003420 */
        /* 0x003424 move.l a3,d0: the tile offset is back in d0; 0x003426 bra */
    } else {
        wr16(m, a0, 0u);                                                 /* 0x003428 empty cell */
    }
    wr16(m, a0 + 8u, LO(d4));                                            /* 0x00342A */
    a0 += 0x10u;                                                         /* 0x00342E */
    goto out;                                                            /* 0x003432, 0x003436 */

flip_y:
    d7 = (d3 << 16) | LO(d2);                                            /* 0x00366A, 0x00366C, 0x00366E */
    d3 = 0u;                                                             /* 0x003670, 0x003672 */
    d2 = rd8(m, a1); a1 += 1u;                                           /* 0x003674 */
    if (d2 != 0u) {                                                      /* 0x003676 */
        d3 = rd8(m, a1); a1 += 1u;                                       /* 0x00367A */
        if (d3 != 0u) {                                                  /* 0x00367C */
            a2 = rd32(m, a1); a1 += 4u;                                  /* 0x003680 */
            wr16(m, a0 + 2u, LO(d5));                                    /* 0x003682 */
            d7 = swap_w(d7);                                             /* 0x003686 */
            wr32(m, a0 + 4u, d7);                                        /* 0x003688 */
            d5 = 0u;                                                     /* 0x00368C */
            d4 = set_word(d4, d4 | 0x0A00u);                             /* 0x00368E */
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x003692 */
            d4 = set_word(d4, 0x7E00u);                                  /* 0x003696 */
            d6 = set_word(d6, (uint16_t)((d3 + 1u) << 4));               /* 0x00369A, 0x00369C, 0x00369E */
            d0 = set_word(d0, (uint16_t)(d6 - 0x10u));                   /* 0x0036A0, 0x0036A2 */
            a0 = adda_w(a0, d0);                                         /* 0x0036A6: end of the first row */
            d6 = set_word(d6, (uint16_t)(d6 + d6));                      /* 0x0036A8 */
            d6 = set_word(d6, (uint16_t)(d6 - 0x10u));                   /* 0x0036AA */
            d3 = set_word(d3, (uint16_t)(d3 - 1u));                      /* 0x0036AE */
            d1 = set_word(d1, LO(d3));                                   /* 0x0036B0 */
            d3 = (d3 << 16) | LO(d1);                                    /* 0x0036B2, 0x0036B4 */
            d7 = 0u;                                                     /* 0x0036B6 */
            do {
                d1 = swap_w(d3);                                         /* 0x0036B8, 0x0036BA */
                d3 = set_word(d3, LO(d1));                               /* 0x0036BC */
                do {
                    if (LO(d5) != 0u) {                                  /* 0x0036BE, 0x0036C0 run active? */
                        if (LO(d5) & 0x8000u)                            /* 0x0036C2 bpl */
                            d0 = set_word(d0, (uint16_t)(d0 + 1u));      /* 0x0036C4 next tile */
                        d5 = swap_w(d5);                                 /* 0x0036C6 */
                        d5 = set_word(d5, (uint16_t)(d5 - 1u));          /* 0x0036C8 */
                        if (LO(d5) == 0u)                                /* 0x0036CA */
                            d5 = 0u;                                     /* 0x0036CC run finished */
                        d5 = swap_w(d5);                                 /* 0x0036CE, 0x0036D0 */
                    } else {
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x0036D2 move.w (a1)+,d0 */
                        if (LO(d0) & 0x8000u) {                          /* 0x0036D4 bpl */
                            uint32_t run = 0u;
                            if (LO(d0) >= 0xF000u)                       /* 0x0036D6, 0x0036DA 0xFnnn: ascending tiles */
                                run = 0xFFFFFFFFu;                       /* 0x0036E6 moveq #-1,d5 */
                            else if (LO(d0) >= 0xE000u)                  /* 0x0036DC, 0x0036E0 0xEnnn: the same tile */
                                run = 1u;                                /* 0x0036E2, 0x0036E4 moveq #1,d5 */
                            if (run != 0u) {
                                d5 = swap_w(run);                        /* 0x0036E8 */
                                d5 = set_word(d5, LO(d0) & 0x0FFFu);     /* 0x0036EA, 0x0036EC repeat count */
                                d5 = swap_w(d5);                         /* 0x0036F0 */
                                d0 = set_word(d0, rd16(m, a1)); a1 += 2u; /* 0x0036F2 */
                            }
                        }
                    }
                    if (LO(d0) != 0u) {                                  /* 0x0036F4, 0x0036F6 */
                        d0 &= 0xFFFFu;                                   /* 0x0036F8 */
                        a3 = a2 + d0;                                    /* 0x0036FE, 0x003700 */
                        wr16(m, a0, (uint16_t)a3);                       /* 0x003702, 0x003704 exg d0,a3 */
                        wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u)); /* 0x003706, 0x003708, 0x00370C */
                        /* 0x003710 move.l a3,d0: the tile offset is back in d0; 0x003712 bra */
                    } else {
                        wr16(m, a0, 0u);                                 /* 0x003714 empty cell */
                    }
                    wr16(m, a0 + 8u, LO(d4));                            /* 0x003716 */
                    a0 -= 0x10u;                                         /* 0x00371A */
                } while (dbra(&d3));                                     /* 0x00371E */
                if (LO(d5) != 0u) {                                      /* 0x003722, 0x003724 run active? */
                    if (LO(d5) & 0x8000u)                                /* 0x003726 bpl */
                        d0 = set_word(d0, (uint16_t)(d0 + 1u));          /* 0x003728 next tile */
                    d5 = swap_w(d5);                                     /* 0x00372A */
                    d5 = set_word(d5, (uint16_t)(d5 - 1u));              /* 0x00372C */
                    if (LO(d5) == 0u)                                    /* 0x00372E */
                        d5 = 0u;                                         /* 0x003730 run finished */
                    d5 = swap_w(d5);                                     /* 0x003732, 0x003734 */
                } else {
                    d0 = set_word(d0, rd16(m, a1)); a1 += 2u;            /* 0x003736 move.w (a1)+,d0 */
                    if (LO(d0) & 0x8000u) {                              /* 0x003738 bpl */
                        uint32_t run = 0u;
                        if (LO(d0) >= 0xF000u)                           /* 0x00373A, 0x00373E 0xFnnn: ascending tiles */
                            run = 0xFFFFFFFFu;                           /* 0x00374A moveq #-1,d5 */
                        else if (LO(d0) >= 0xE000u)                      /* 0x003740, 0x003744 0xEnnn: the same tile */
                            run = 1u;                                    /* 0x003746, 0x003748 moveq #1,d5 */
                        if (run != 0u) {
                            d5 = swap_w(run);                            /* 0x00374C */
                            d5 = set_word(d5, LO(d0) & 0x0FFFu);         /* 0x00374E, 0x003750 repeat count */
                            d5 = swap_w(d5);                             /* 0x003754 */
                            d0 = set_word(d0, rd16(m, a1)); a1 += 2u;    /* 0x003756 */
                        }
                    }
                }
                if (LO(d0) != 0u) {                                      /* 0x003758, 0x00375A */
                    d0 &= 0xFFFFu;                                       /* 0x00375C */
                    a3 = a2 + d0;                                        /* 0x003762, 0x003764 */
                    wr16(m, a0, (uint16_t)a3);                           /* 0x003766, 0x003768 exg d0,a3 */
                    wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));     /* 0x00376A, 0x00376C, 0x003770 */
                    /* 0x003774 move.l a3,d0: the tile offset is back in d0; 0x003776 bra */
                } else {
                    wr16(m, a0, 0u);                                     /* 0x003778 empty cell */
                }
                if (d7 == 0u)                                            /* 0x00377A, 0x00377C */
                    d7 = 1u;                                             /* 0x00377E, 0x003780: entry 0 keeps its attribute */
                else
                    wr16(m, a0 + 8u, 0xCE00u);                           /* 0x003782 */
                a0 = adda_w(a0, d6);                                     /* 0x003788 */
            } while (dbra(&d2));                                         /* 0x00378A */
            d6 = set_word(d6, (uint16_t)(d6 + 0x10u));                   /* 0x00378E */
            d6 = set_word(d6, LO(d6) >> 1);                              /* 0x003792 */
            d6 = set_word(d6, (uint16_t)(d6 - 0x10u));                   /* 0x003794 */
            a0 -= (uint32_t)(int32_t)(int16_t)d6;                        /* 0x003798 */
            wr16(m, a0 - 8u, 0x7600u);                                   /* 0x00379A */
            goto out;                                                    /* 0x0037A0, 0x0037A4 */
        }
        /* one column */
        a2 = rd32(m, a1); a1 += 4u;                                      /* 0x003932 */
        wr16(m, a0 + 2u, LO(d5));                                        /* 0x003934 */
        d7 = swap_w(d7);                                                 /* 0x003938 */
        wr32(m, a0 + 4u, d7);                                            /* 0x00393A */
        d5 = 0u;                                                         /* 0x00393E */
        d4 = set_word(d4, d4 | 0x0A00u);                                 /* 0x003940 */
        wr16(m, a0 + 8u, LO(d4));                                        /* 0x003944 */
        d4 = set_word(d4, 0xCE00u);                                      /* 0x003948 */
        /* 0x00394C, 0x00394E: tst.w d5 / beq always taken, d5 was cleared just above: */
        if (0) {                                                             /* dead in the game: D5 is always 0 here (captured by entering at 0x00394C with D5 != 0) */
dead_003950:
            if (LO(d5) & 0x8000u)                                            /* 0x003950 bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                      /* 0x003952 next tile */
            d5 = swap_w(d5);                                                 /* 0x003954 */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                          /* 0x003956 */
            if (LO(d5) == 0u)                                                /* 0x003958 */
                d5 = 0u;                                                     /* 0x00395A run finished */
            d5 = swap_w(d5);                                                 /* 0x00395C */
            goto have_003950;                                                /* 0x00395E bra */
        }
        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                        /* 0x003960 move.w (a1)+,d0 */
        if (LO(d0) & 0x8000u) {                                          /* 0x003962 bpl */
            uint32_t run = 0u;
            if (LO(d0) >= 0xF000u)                                       /* 0x003964, 0x003968 0xFnnn: ascending tiles */
                run = 0xFFFFFFFFu;                                       /* 0x003974 moveq #-1,d5 */
            else if (LO(d0) >= 0xE000u)                                  /* 0x00396A, 0x00396E 0xEnnn: the same tile */
                run = 1u;                                                /* 0x003970, 0x003972 moveq #1,d5 */
            if (run != 0u) {
                d5 = swap_w(run);                                        /* 0x003976 */
                d5 = set_word(d5, LO(d0) & 0x0FFFu);                     /* 0x003978, 0x00397A repeat count */
                d5 = swap_w(d5);                                         /* 0x00397E */
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x003980 */
            }
        }
have_003950:
        if (LO(d0) != 0u) {                                              /* 0x003982, 0x003984 */
            d0 &= 0xFFFFu;                                               /* 0x003986 */
            a3 = a2 + d0;                                                /* 0x00398C, 0x00398E */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x003990, 0x003992 exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x003994, 0x003996, 0x00399A */
            /* 0x00399E move.l a3,d0: the tile offset is back in d0; 0x0039A0 bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x0039A2 empty cell */
        }
        /* 0x0039A4 bra $3a02 */
        while (a0 += 0x10u, dbra(&d2)) {                                 /* 0x003A02, 0x003A06 */
            if (LO(d5) != 0u) {                                          /* 0x0039A6, 0x0039A8 run active? */
                if (LO(d5) & 0x8000u)                                    /* 0x0039AA bpl */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x0039AC next tile */
                d5 = swap_w(d5);                                         /* 0x0039AE */
                d5 = set_word(d5, (uint16_t)(d5 - 1u));                  /* 0x0039B0 */
                if (LO(d5) == 0u)                                        /* 0x0039B2 */
                    d5 = 0u;                                             /* 0x0039B4 run finished */
                d5 = swap_w(d5);                                         /* 0x0039B6, 0x0039B8 */
            } else {
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x0039BA move.w (a1)+,d0 */
                if (LO(d0) & 0x8000u) {                                  /* 0x0039BC bpl */
                    uint32_t run = 0u;
                    if (LO(d0) >= 0xF000u)                               /* 0x0039BE, 0x0039C2 0xFnnn: ascending tiles */
                        run = 0xFFFFFFFFu;                               /* 0x0039CE moveq #-1,d5 */
                    else if (LO(d0) >= 0xE000u)                          /* 0x0039C4, 0x0039C8 0xEnnn: the same tile */
                        run = 1u;                                        /* 0x0039CA, 0x0039CC moveq #1,d5 */
                    if (run != 0u) {
                        d5 = swap_w(run);                                /* 0x0039D0 */
                        d5 = set_word(d5, LO(d0) & 0x0FFFu);             /* 0x0039D2, 0x0039D4 repeat count */
                        d5 = swap_w(d5);                                 /* 0x0039D8 */
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x0039DA */
                    }
                }
            }
            if (LO(d0) != 0u) {                                          /* 0x0039DC, 0x0039DE */
                d0 &= 0xFFFFu;                                           /* 0x0039E0 */
                a3 = a2 + d0;                                            /* 0x0039E6, 0x0039E8 */
                wr16(m, a0, (uint16_t)a3);                               /* 0x0039EA, 0x0039EC exg d0,a3 */
                wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));         /* 0x0039EE, 0x0039F0, 0x0039F4 */
                /* 0x0039F8 move.l a3,d0: the tile offset is back in d0; 0x0039FA bra */
            } else {
                wr16(m, a0, 0u);                                         /* 0x0039FC empty cell */
            }
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x0039FE */
        }
        wr16(m, a0 - 8u, 0xC600u);                                       /* 0x003A0A */
        goto out;                                                        /* 0x003A10, 0x003A14 */
    }
    d3 = rd8(m, a1); a1 += 1u;                                           /* 0x0037E4 */
    if (d3 != 0u) {                                                      /* 0x0037E6 */
        /* one row, written from the last entry back */
        a2 = rd32(m, a1); a1 += 4u;                                      /* 0x0037E8 */
        wr16(m, a0 + 2u, LO(d5));                                        /* 0x0037EA */
        d7 = swap_w(d7);                                                 /* 0x0037EE */
        wr32(m, a0 + 4u, d7);                                            /* 0x0037F0 */
        d5 = 0u;                                                         /* 0x0037F4 */
        d4 = set_word(d4, d4 | 0x0A00u);                                 /* 0x0037F6 */
        wr16(m, a0 + 8u, LO(d4));                                        /* 0x0037FA */
        d6 = set_word(d6, (uint16_t)(d3 << 4));                          /* 0x0037FE, 0x003800 */
        a0 = adda_w(a0, d6);                                             /* 0x003802 */
        wr16(m, a0 + 8u, 0x7600u);                                       /* 0x003804 */
        d4 = set_word(d4, 0x7E00u);                                      /* 0x00380A */
        /* 0x00380E, 0x003810: tst.w d5 / beq always taken, d5 was cleared just above: */
        if (0) {                                                             /* dead in the game: D5 is always 0 here (captured by entering at 0x00380E with D5 != 0) */
dead_003812:
            if (LO(d5) & 0x8000u)                                            /* 0x003812 bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                      /* 0x003814 next tile */
            d5 = swap_w(d5);                                                 /* 0x003816 */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                          /* 0x003818 */
            if (LO(d5) == 0u)                                                /* 0x00381A */
                d5 = 0u;                                                     /* 0x00381C run finished */
            d5 = swap_w(d5);                                                 /* 0x00381E */
            goto have_003812;                                                /* 0x003820 bra */
        }
        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                        /* 0x003822 move.w (a1)+,d0 */
        if (LO(d0) & 0x8000u) {                                          /* 0x003824 bpl */
            uint32_t run = 0u;
            if (LO(d0) >= 0xF000u)                                       /* 0x003826, 0x00382A 0xFnnn: ascending tiles */
                run = 0xFFFFFFFFu;                                       /* 0x003836 moveq #-1,d5 */
            else if (LO(d0) >= 0xE000u)                                  /* 0x00382C, 0x003830 0xEnnn: the same tile */
                run = 1u;                                                /* 0x003832, 0x003834 moveq #1,d5 */
            if (run != 0u) {
                d5 = swap_w(run);                                        /* 0x003838 */
                d5 = set_word(d5, LO(d0) & 0x0FFFu);                     /* 0x00383A, 0x00383C repeat count */
                d5 = swap_w(d5);                                         /* 0x003840 */
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x003842 */
            }
        }
have_003812:
        if (LO(d0) != 0u) {                                              /* 0x003844, 0x003846 */
            d0 &= 0xFFFFu;                                               /* 0x003848 */
            a3 = a2 + d0;                                                /* 0x00384E, 0x003850 */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x003852, 0x003854 exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x003856, 0x003858, 0x00385C */
            /* 0x003860 move.l a3,d0: the tile offset is back in d0; 0x003862 bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x003864 empty cell */
        }
        d3 = set_word(d3, (uint16_t)(d3 - 1u));                          /* 0x003866, 0x003868 */
        while (a0 -= 0x10u, dbra(&d3)) {                                 /* 0x0038C6, 0x0038CA */
            if (LO(d5) != 0u) {                                          /* 0x00386A, 0x00386C run active? */
                if (LO(d5) & 0x8000u)                                    /* 0x00386E bpl */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x003870 next tile */
                d5 = swap_w(d5);                                         /* 0x003872 */
                d5 = set_word(d5, (uint16_t)(d5 - 1u));                  /* 0x003874 */
                if (LO(d5) == 0u)                                        /* 0x003876 */
                    d5 = 0u;                                             /* 0x003878 run finished */
                d5 = swap_w(d5);                                         /* 0x00387A, 0x00387C */
            } else {
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x00387E move.w (a1)+,d0 */
                if (LO(d0) & 0x8000u) {                                  /* 0x003880 bpl */
                    uint32_t run = 0u;
                    if (LO(d0) >= 0xF000u)                               /* 0x003882, 0x003886 0xFnnn: ascending tiles */
                        run = 0xFFFFFFFFu;                               /* 0x003892 moveq #-1,d5 */
                    else if (LO(d0) >= 0xE000u)                          /* 0x003888, 0x00388C 0xEnnn: the same tile */
                        run = 1u;                                        /* 0x00388E, 0x003890 moveq #1,d5 */
                    if (run != 0u) {
                        d5 = swap_w(run);                                /* 0x003894 */
                        d5 = set_word(d5, LO(d0) & 0x0FFFu);             /* 0x003896, 0x003898 repeat count */
                        d5 = swap_w(d5);                                 /* 0x00389C */
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x00389E */
                    }
                }
            }
            if (LO(d0) != 0u) {                                          /* 0x0038A0, 0x0038A2 */
                d0 &= 0xFFFFu;                                           /* 0x0038A4 */
                a3 = a2 + d0;                                            /* 0x0038AA, 0x0038AC */
                wr16(m, a0, (uint16_t)a3);                               /* 0x0038AE, 0x0038B0 exg d0,a3 */
                wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));         /* 0x0038B2, 0x0038B4, 0x0038B8 */
                /* 0x0038BC move.l a3,d0: the tile offset is back in d0; 0x0038BE bra */
            } else {
                wr16(m, a0, 0u);                                         /* 0x0038C0 empty cell */
            }
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x0038C2 */
        }
        if (LO(d5) != 0u) {                                              /* 0x0038CE, 0x0038D0 run active? */
            if (LO(d5) & 0x8000u)                                        /* 0x0038D2 bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                  /* 0x0038D4 next tile */
            d5 = swap_w(d5);                                             /* 0x0038D6 */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                      /* 0x0038D8 */
            if (LO(d5) == 0u)                                            /* 0x0038DA */
                d5 = 0u;                                                 /* 0x0038DC run finished */
            d5 = swap_w(d5);                                             /* 0x0038DE, 0x0038E0 */
        } else {
            d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                    /* 0x0038E2 move.w (a1)+,d0 */
            if (LO(d0) & 0x8000u) {                                      /* 0x0038E4 bpl */
                uint32_t run = 0u;
                if (LO(d0) >= 0xF000u)                                   /* 0x0038E6, 0x0038EA 0xFnnn: ascending tiles */
                    run = 0xFFFFFFFFu;                                   /* 0x0038F6 moveq #-1,d5 */
                else if (LO(d0) >= 0xE000u)                              /* 0x0038EC, 0x0038F0 0xEnnn: the same tile */
                    run = 1u;                                            /* 0x0038F2, 0x0038F4 moveq #1,d5 */
                if (run != 0u) {
                    d5 = swap_w(run);                                    /* 0x0038F8 */
                    d5 = set_word(d5, LO(d0) & 0x0FFFu);                 /* 0x0038FA, 0x0038FC repeat count */
                    d5 = swap_w(d5);                                     /* 0x003900 */
                    d0 = set_word(d0, rd16(m, a1)); a1 += 2u;            /* 0x003902 */
                }
            }
        }
        if (LO(d0) != 0u) {                                              /* 0x003904, 0x003906 */
            d0 &= 0xFFFFu;                                               /* 0x003908 */
            a3 = a2 + d0;                                                /* 0x00390E, 0x003910 */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x003912, 0x003914 exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x003916, 0x003918, 0x00391C */
            /* 0x003920 move.l a3,d0: the tile offset is back in d0; 0x003922 bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x003924 empty cell */
        }
        d6 = set_word(d6, (uint16_t)(d6 + 0x10u));                       /* 0x003926 */
        a0 = adda_w(a0, d6);                                             /* 0x00392A */
        goto out;                                                        /* 0x00392C, 0x003930 */
    }
    /* one cell */
    a2 = rd32(m, a1); a1 += 4u;                                          /* 0x0037A6 */
    wr16(m, a0 + 2u, LO(d5));                                            /* 0x0037A8 */
    d7 = swap_w(d7);                                                     /* 0x0037AC */
    wr32(m, a0 + 4u, d7);                                                /* 0x0037AE */
    d0 = set_word(d0, rd16(m, a1));                                      /* 0x0037B2 */
    if (LO(d0) != 0u) {                                                  /* 0x0037B4, 0x0037B6 */
        d0 &= 0xFFFFu;                                                   /* 0x0037B8 */
        a3 = a2 + d0;                                                    /* 0x0037BE, 0x0037C0 */
        wr16(m, a0, (uint16_t)a3);                                       /* 0x0037C2, 0x0037C4 exg d0,a3 */
        wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));                 /* 0x0037C6, 0x0037C8, 0x0037CC */
        /* 0x0037D0 move.l a3,d0: the tile offset is back in d0; 0x0037D2 bra */
    } else {
        wr16(m, a0, 0u);                                                 /* 0x0037D4 empty cell */
    }
    wr16(m, a0 + 8u, LO(d4));                                            /* 0x0037D6 */
    a0 += 0x10u;                                                         /* 0x0037DA */
    goto out;                                                            /* 0x0037DE, 0x0037E2 */

flip_xy:
    d7 = (d3 << 16) | LO(d2);                                            /* 0x003A16, 0x003A18, 0x003A1A */
    d3 = 0u;                                                             /* 0x003A1C, 0x003A1E */
    d2 = rd8(m, a1); a1 += 1u;                                           /* 0x003A20 */
    if (d2 != 0u) {                                                      /* 0x003A22 */
        d3 = rd8(m, a1); a1 += 1u;                                       /* 0x003A26 */
        if (d3 != 0u) {                                                  /* 0x003A28 */
            a2 = rd32(m, a1); a1 += 4u;                                  /* 0x003A2C */
            d4 = set_word(d4, d4 | 0x0B00u);                             /* 0x003A2E */
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x003A32 */
            d4 = set_word(d4, 0x7F00u);                                  /* 0x003A36 */
            wr16(m, a0 + 2u, LO(d5));                                    /* 0x003A3A */
            d5 = 0u;                                                     /* 0x003A3E */
            d7 = swap_w(d7);                                             /* 0x003A40 */
            wr32(m, a0 + 4u, d7);                                        /* 0x003A42 */
            d6 = set_word(d6, (uint16_t)(d3 + 1u));                      /* 0x003A46, 0x003A48 */
            d0 = set_word(d0, (uint16_t)(d2 + 1u));                      /* 0x003A4A, 0x003A4C */
            d6 = (uint32_t)LO(d6) * LO(d0);                              /* 0x003A4E */
            d6 = set_word(d6, (uint16_t)(d6 << 4));                      /* 0x003A50 */
            d0 = set_word(d0, (uint16_t)(d6 - 0x10u));                   /* 0x003A52, 0x003A54 */
            a0 = adda_w(a0, d0);                                         /* 0x003A58: last entry first */
            d3 = set_word(d3, (uint16_t)(d3 - 1u));                      /* 0x003A5A */
            d1 = set_word(d1, LO(d3));                                   /* 0x003A5C */
            d3 = (d3 << 16) | LO(d1);                                    /* 0x003A5E, 0x003A60 */
            do {
                d1 = swap_w(d3);                                         /* 0x003A62, 0x003A64 */
                d3 = set_word(d3, LO(d1));                               /* 0x003A66 */
                do {
                    if (LO(d5) != 0u) {                                  /* 0x003A68, 0x003A6A run active? */
                        if (LO(d5) & 0x8000u)                            /* 0x003A6C bpl */
                            d0 = set_word(d0, (uint16_t)(d0 + 1u));      /* 0x003A6E next tile */
                        d5 = swap_w(d5);                                 /* 0x003A70 */
                        d5 = set_word(d5, (uint16_t)(d5 - 1u));          /* 0x003A72 */
                        if (LO(d5) == 0u)                                /* 0x003A74 */
                            d5 = 0u;                                     /* 0x003A76 run finished */
                        d5 = swap_w(d5);                                 /* 0x003A78, 0x003A7A */
                    } else {
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x003A7C move.w (a1)+,d0 */
                        if (LO(d0) & 0x8000u) {                          /* 0x003A7E bpl */
                            uint32_t run = 0u;
                            if (LO(d0) >= 0xF000u)                       /* 0x003A80, 0x003A84 0xFnnn: ascending tiles */
                                run = 0xFFFFFFFFu;                       /* 0x003A90 moveq #-1,d5 */
                            else if (LO(d0) >= 0xE000u)                  /* 0x003A86, 0x003A8A 0xEnnn: the same tile */
                                run = 1u;                                /* 0x003A8C, 0x003A8E moveq #1,d5 */
                            if (run != 0u) {
                                d5 = swap_w(run);                        /* 0x003A92 */
                                d5 = set_word(d5, LO(d0) & 0x0FFFu);     /* 0x003A94, 0x003A96 repeat count */
                                d5 = swap_w(d5);                         /* 0x003A9A */
                                d0 = set_word(d0, rd16(m, a1)); a1 += 2u; /* 0x003A9C */
                            }
                        }
                    }
                    if (LO(d0) != 0u) {                                  /* 0x003A9E, 0x003AA0 */
                        d0 &= 0xFFFFu;                                   /* 0x003AA2 */
                        a3 = a2 + d0;                                    /* 0x003AA8, 0x003AAA */
                        wr16(m, a0, (uint16_t)a3);                       /* 0x003AAC, 0x003AAE exg d0,a3 */
                        wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u)); /* 0x003AB0, 0x003AB2, 0x003AB6 */
                        /* 0x003ABA move.l a3,d0: the tile offset is back in d0; 0x003ABC bra */
                    } else {
                        wr16(m, a0, 0u);                                 /* 0x003ABE empty cell */
                    }
                    wr16(m, a0 + 8u, LO(d4));                            /* 0x003AC0 */
                    a0 -= 0x10u;                                         /* 0x003AC4 */
                } while (dbra(&d3));                                     /* 0x003AC8 */
                if (LO(d5) != 0u) {                                      /* 0x003ACC, 0x003ACE run active? */
                    if (LO(d5) & 0x8000u)                                /* 0x003AD0 bpl */
                        d0 = set_word(d0, (uint16_t)(d0 + 1u));          /* 0x003AD2 next tile */
                    d5 = swap_w(d5);                                     /* 0x003AD4 */
                    d5 = set_word(d5, (uint16_t)(d5 - 1u));              /* 0x003AD6 */
                    if (LO(d5) == 0u)                                    /* 0x003AD8 */
                        d5 = 0u;                                         /* 0x003ADA run finished */
                    d5 = swap_w(d5);                                     /* 0x003ADC, 0x003ADE */
                } else {
                    d0 = set_word(d0, rd16(m, a1)); a1 += 2u;            /* 0x003AE0 move.w (a1)+,d0 */
                    if (LO(d0) & 0x8000u) {                              /* 0x003AE2 bpl */
                        uint32_t run = 0u;
                        if (LO(d0) >= 0xF000u)                           /* 0x003AE4, 0x003AE8 0xFnnn: ascending tiles */
                            run = 0xFFFFFFFFu;                           /* 0x003AF4 moveq #-1,d5 */
                        else if (LO(d0) >= 0xE000u)                      /* 0x003AEA, 0x003AEE 0xEnnn: the same tile */
                            run = 1u;                                    /* 0x003AF0, 0x003AF2 moveq #1,d5 */
                        if (run != 0u) {
                            d5 = swap_w(run);                            /* 0x003AF6 */
                            d5 = set_word(d5, LO(d0) & 0x0FFFu);         /* 0x003AF8, 0x003AFA repeat count */
                            d5 = swap_w(d5);                             /* 0x003AFE */
                            d0 = set_word(d0, rd16(m, a1)); a1 += 2u;    /* 0x003B00 */
                        }
                    }
                }
                if (LO(d0) != 0u) {                                      /* 0x003B02, 0x003B04 */
                    d0 &= 0xFFFFu;                                       /* 0x003B06 */
                    a3 = a2 + d0;                                        /* 0x003B0C, 0x003B0E */
                    wr16(m, a0, (uint16_t)a3);                           /* 0x003B10, 0x003B12 exg d0,a3 */
                    wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));     /* 0x003B14, 0x003B16, 0x003B1A */
                    /* 0x003B1E move.l a3,d0: the tile offset is back in d0; 0x003B20 bra */
                } else {
                    wr16(m, a0, 0u);                                     /* 0x003B22 empty cell */
                }
                if (LO(d2) != 0u)                                        /* 0x003B24, 0x003B26 */
                    wr16(m, a0 + 8u, 0xCF00u);                           /* 0x003B28 */
                a0 -= 0x10u;                                             /* 0x003B2E */
            } while (dbra(&d2));                                         /* 0x003B32 */
            d6 = set_word(d6, (uint16_t)(d6 + 0x10u));                   /* 0x003B36 */
            a0 = adda_w(a0, d6);                                         /* 0x003B3A */
            wr16(m, a0 - 8u, 0x7700u);                                   /* 0x003B3C */
            goto out;                                                    /* 0x003B42, 0x003B46 */
        }
        /* one column, written from the last entry back */
        a2 = rd32(m, a1); a1 += 4u;                                      /* 0x003CD4 */
        wr16(m, a0 + 2u, LO(d5));                                        /* 0x003CD6 */
        d7 = swap_w(d7);                                                 /* 0x003CDA */
        wr32(m, a0 + 4u, d7);                                            /* 0x003CDC */
        d5 = 0u;                                                         /* 0x003CE0 */
        d4 = set_word(d4, d4 | 0x0B00u);                                 /* 0x003CE2 */
        wr16(m, a0 + 8u, LO(d4));                                        /* 0x003CE6 */
        d6 = set_word(d6, (uint16_t)(d2 << 4));                          /* 0x003CEA, 0x003CEC */
        a0 = adda_w(a0, d6);                                             /* 0x003CEE */
        wr16(m, a0 + 8u, 0xC700u);                                       /* 0x003CF0 */
        d4 = set_word(d4, 0xCF00u);                                      /* 0x003CF6 */
        /* 0x003CFA, 0x003CFC: tst.w d5 / beq always taken, d5 was cleared just above: */
        if (0) {                                                             /* dead in the game: D5 is always 0 here (captured by entering at 0x003CFA with D5 != 0) */
dead_003CFE:
            if (LO(d5) & 0x8000u)                                            /* 0x003CFE bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                      /* 0x003D00 next tile */
            d5 = swap_w(d5);                                                 /* 0x003D02 */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                          /* 0x003D04 */
            if (LO(d5) == 0u)                                                /* 0x003D06 */
                d5 = 0u;                                                     /* 0x003D08 run finished */
            d5 = swap_w(d5);                                                 /* 0x003D0A */
            goto have_003CFE;                                                /* 0x003D0C bra */
        }
        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                        /* 0x003D0E move.w (a1)+,d0 */
        if (LO(d0) & 0x8000u) {                                          /* 0x003D10 bpl */
            uint32_t run = 0u;
            if (LO(d0) >= 0xF000u)                                       /* 0x003D12, 0x003D16 0xFnnn: ascending tiles */
                run = 0xFFFFFFFFu;                                       /* 0x003D22 moveq #-1,d5 */
            else if (LO(d0) >= 0xE000u)                                  /* 0x003D18, 0x003D1C 0xEnnn: the same tile */
                run = 1u;                                                /* 0x003D1E, 0x003D20 moveq #1,d5 */
            if (run != 0u) {
                d5 = swap_w(run);                                        /* 0x003D24 */
                d5 = set_word(d5, LO(d0) & 0x0FFFu);                     /* 0x003D26, 0x003D28 repeat count */
                d5 = swap_w(d5);                                         /* 0x003D2C */
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x003D2E */
            }
        }
have_003CFE:
        if (LO(d0) != 0u) {                                              /* 0x003D30, 0x003D32 */
            d0 &= 0xFFFFu;                                               /* 0x003D34 */
            a3 = a2 + d0;                                                /* 0x003D3A, 0x003D3C */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x003D3E, 0x003D40 exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x003D42, 0x003D44, 0x003D48 */
            /* 0x003D4C move.l a3,d0: the tile offset is back in d0; 0x003D4E bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x003D50 empty cell */
        }
        d2 = set_word(d2, (uint16_t)(d2 - 1u));                          /* 0x003D52, 0x003D54 */
        while (a0 -= 0x10u, dbra(&d2)) {                                 /* 0x003DB2, 0x003DB6 */
            if (LO(d5) != 0u) {                                          /* 0x003D56, 0x003D58 run active? */
                if (LO(d5) & 0x8000u)                                    /* 0x003D5A bpl */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x003D5C next tile */
                d5 = swap_w(d5);                                         /* 0x003D5E */
                d5 = set_word(d5, (uint16_t)(d5 - 1u));                  /* 0x003D60 */
                if (LO(d5) == 0u)                                        /* 0x003D62 */
                    d5 = 0u;                                             /* 0x003D64 run finished */
                d5 = swap_w(d5);                                         /* 0x003D66, 0x003D68 */
            } else {
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x003D6A move.w (a1)+,d0 */
                if (LO(d0) & 0x8000u) {                                  /* 0x003D6C bpl */
                    uint32_t run = 0u;
                    if (LO(d0) >= 0xF000u)                               /* 0x003D6E, 0x003D72 0xFnnn: ascending tiles */
                        run = 0xFFFFFFFFu;                               /* 0x003D7E moveq #-1,d5 */
                    else if (LO(d0) >= 0xE000u)                          /* 0x003D74, 0x003D78 0xEnnn: the same tile */
                        run = 1u;                                        /* 0x003D7A, 0x003D7C moveq #1,d5 */
                    if (run != 0u) {
                        d5 = swap_w(run);                                /* 0x003D80 */
                        d5 = set_word(d5, LO(d0) & 0x0FFFu);             /* 0x003D82, 0x003D84 repeat count */
                        d5 = swap_w(d5);                                 /* 0x003D88 */
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x003D8A */
                    }
                }
            }
            if (LO(d0) != 0u) {                                          /* 0x003D8C, 0x003D8E */
                d0 &= 0xFFFFu;                                           /* 0x003D90 */
                a3 = a2 + d0;                                            /* 0x003D96, 0x003D98 */
                wr16(m, a0, (uint16_t)a3);                               /* 0x003D9A, 0x003D9C exg d0,a3 */
                wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));         /* 0x003D9E, 0x003DA0, 0x003DA4 */
                /* 0x003DA8 move.l a3,d0: the tile offset is back in d0; 0x003DAA bra */
            } else {
                wr16(m, a0, 0u);                                         /* 0x003DAC empty cell */
            }
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x003DAE */
        }
        if (LO(d5) != 0u) {                                              /* 0x003DBA, 0x003DBC run active? */
            if (LO(d5) & 0x8000u)                                        /* 0x003DBE bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                  /* 0x003DC0 next tile */
            d5 = swap_w(d5);                                             /* 0x003DC2 */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                      /* 0x003DC4 */
            if (LO(d5) == 0u)                                            /* 0x003DC6 */
                d5 = 0u;                                                 /* 0x003DC8 run finished */
            d5 = swap_w(d5);                                             /* 0x003DCA, 0x003DCC */
        } else {
            d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                    /* 0x003DCE move.w (a1)+,d0 */
            if (LO(d0) & 0x8000u) {                                      /* 0x003DD0 bpl */
                uint32_t run = 0u;
                if (LO(d0) >= 0xF000u)                                   /* 0x003DD2, 0x003DD6 0xFnnn: ascending tiles */
                    run = 0xFFFFFFFFu;                                   /* 0x003DE2 moveq #-1,d5 */
                else if (LO(d0) >= 0xE000u)                              /* 0x003DD8, 0x003DDC 0xEnnn: the same tile */
                    run = 1u;                                            /* 0x003DDE, 0x003DE0 moveq #1,d5 */
                if (run != 0u) {
                    d5 = swap_w(run);                                    /* 0x003DE4 */
                    d5 = set_word(d5, LO(d0) & 0x0FFFu);                 /* 0x003DE6, 0x003DE8 repeat count */
                    d5 = swap_w(d5);                                     /* 0x003DEC */
                    d0 = set_word(d0, rd16(m, a1)); a1 += 2u;            /* 0x003DEE */
                }
            }
        }
        if (LO(d0) != 0u) {                                              /* 0x003DF0, 0x003DF2 */
            d0 &= 0xFFFFu;                                               /* 0x003DF4 */
            a3 = a2 + d0;                                                /* 0x003DFA, 0x003DFC */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x003DFE, 0x003E00 exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x003E02, 0x003E04, 0x003E08 */
            /* 0x003E0C move.l a3,d0: the tile offset is back in d0; 0x003E0E bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x003E10 empty cell */
        }
        d6 = set_word(d6, (uint16_t)(d6 + 0x10u));                       /* 0x003E12 */
        a0 = adda_w(a0, d6);                                             /* 0x003E16 */
        goto out;                                                        /* 0x003E18, 0x003E1C */
    }
    d3 = rd8(m, a1); a1 += 1u;                                           /* 0x003B86 */
    if (d3 != 0u) {                                                      /* 0x003B88 */
        /* one row, written from the last entry back */
        a2 = rd32(m, a1); a1 += 4u;                                      /* 0x003B8A */
        wr16(m, a0 + 2u, LO(d5));                                        /* 0x003B8C */
        d7 = swap_w(d7);                                                 /* 0x003B90 */
        wr32(m, a0 + 4u, d7);                                            /* 0x003B92 */
        d5 = 0u;                                                         /* 0x003B96 */
        d4 = set_word(d4, d4 | 0x0B00u);                                 /* 0x003B98 */
        wr16(m, a0 + 8u, LO(d4));                                        /* 0x003B9C */
        d6 = set_word(d6, (uint16_t)(d3 << 4));                          /* 0x003BA0, 0x003BA2 */
        a0 = adda_w(a0, d6);                                             /* 0x003BA4 */
        wr16(m, a0 + 8u, 0x7700u);                                       /* 0x003BA6 */
        d4 = set_word(d4, 0x7F00u);                                      /* 0x003BAC */
        /* 0x003BB0, 0x003BB2: tst.w d5 / beq always taken, d5 was cleared just above: */
        if (0) {                                                             /* dead in the game: D5 is always 0 here (captured by entering at 0x003BB0 with D5 != 0) */
dead_003BB4:
            if (LO(d5) & 0x8000u)                                            /* 0x003BB4 bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                      /* 0x003BB6 next tile */
            d5 = swap_w(d5);                                                 /* 0x003BB8 */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                          /* 0x003BBA */
            if (LO(d5) == 0u)                                                /* 0x003BBC */
                d5 = 0u;                                                     /* 0x003BBE run finished */
            d5 = swap_w(d5);                                                 /* 0x003BC0 */
            goto have_003BB4;                                                /* 0x003BC2 bra */
        }
        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                        /* 0x003BC4 move.w (a1)+,d0 */
        if (LO(d0) & 0x8000u) {                                          /* 0x003BC6 bpl */
            uint32_t run = 0u;
            if (LO(d0) >= 0xF000u)                                       /* 0x003BC8, 0x003BCC 0xFnnn: ascending tiles */
                run = 0xFFFFFFFFu;                                       /* 0x003BD8 moveq #-1,d5 */
            else if (LO(d0) >= 0xE000u)                                  /* 0x003BCE, 0x003BD2 0xEnnn: the same tile */
                run = 1u;                                                /* 0x003BD4, 0x003BD6 moveq #1,d5 */
            if (run != 0u) {
                d5 = swap_w(run);                                        /* 0x003BDA */
                d5 = set_word(d5, LO(d0) & 0x0FFFu);                     /* 0x003BDC, 0x003BDE repeat count */
                d5 = swap_w(d5);                                         /* 0x003BE2 */
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x003BE4 */
            }
        }
have_003BB4:
        if (LO(d0) != 0u) {                                              /* 0x003BE6, 0x003BE8 */
            d0 &= 0xFFFFu;                                               /* 0x003BEA */
            a3 = a2 + d0;                                                /* 0x003BF0, 0x003BF2 */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x003BF4, 0x003BF6 exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x003BF8, 0x003BFA, 0x003BFE */
            /* 0x003C02 move.l a3,d0: the tile offset is back in d0; 0x003C04 bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x003C06 empty cell */
        }
        d3 = set_word(d3, (uint16_t)(d3 - 1u));                          /* 0x003C08, 0x003C0A */
        while (a0 -= 0x10u, dbra(&d3)) {                                 /* 0x003C68, 0x003C6C */
            if (LO(d5) != 0u) {                                          /* 0x003C0C, 0x003C0E run active? */
                if (LO(d5) & 0x8000u)                                    /* 0x003C10 bpl */
                    d0 = set_word(d0, (uint16_t)(d0 + 1u));              /* 0x003C12 next tile */
                d5 = swap_w(d5);                                         /* 0x003C14 */
                d5 = set_word(d5, (uint16_t)(d5 - 1u));                  /* 0x003C16 */
                if (LO(d5) == 0u)                                        /* 0x003C18 */
                    d5 = 0u;                                             /* 0x003C1A run finished */
                d5 = swap_w(d5);                                         /* 0x003C1C, 0x003C1E */
            } else {
                d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                /* 0x003C20 move.w (a1)+,d0 */
                if (LO(d0) & 0x8000u) {                                  /* 0x003C22 bpl */
                    uint32_t run = 0u;
                    if (LO(d0) >= 0xF000u)                               /* 0x003C24, 0x003C28 0xFnnn: ascending tiles */
                        run = 0xFFFFFFFFu;                               /* 0x003C34 moveq #-1,d5 */
                    else if (LO(d0) >= 0xE000u)                          /* 0x003C2A, 0x003C2E 0xEnnn: the same tile */
                        run = 1u;                                        /* 0x003C30, 0x003C32 moveq #1,d5 */
                    if (run != 0u) {
                        d5 = swap_w(run);                                /* 0x003C36 */
                        d5 = set_word(d5, LO(d0) & 0x0FFFu);             /* 0x003C38, 0x003C3A repeat count */
                        d5 = swap_w(d5);                                 /* 0x003C3E */
                        d0 = set_word(d0, rd16(m, a1)); a1 += 2u;        /* 0x003C40 */
                    }
                }
            }
            if (LO(d0) != 0u) {                                          /* 0x003C42, 0x003C44 */
                d0 &= 0xFFFFu;                                           /* 0x003C46 */
                a3 = a2 + d0;                                            /* 0x003C4C, 0x003C4E */
                wr16(m, a0, (uint16_t)a3);                               /* 0x003C50, 0x003C52 exg d0,a3 */
                wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));         /* 0x003C54, 0x003C56, 0x003C5A */
                /* 0x003C5E move.l a3,d0: the tile offset is back in d0; 0x003C60 bra */
            } else {
                wr16(m, a0, 0u);                                         /* 0x003C62 empty cell */
            }
            wr16(m, a0 + 8u, LO(d4));                                    /* 0x003C64 */
        }
        if (LO(d5) != 0u) {                                              /* 0x003C70, 0x003C72 run active? */
            if (LO(d5) & 0x8000u)                                        /* 0x003C74 bpl */
                d0 = set_word(d0, (uint16_t)(d0 + 1u));                  /* 0x003C76 next tile */
            d5 = swap_w(d5);                                             /* 0x003C78 */
            d5 = set_word(d5, (uint16_t)(d5 - 1u));                      /* 0x003C7A */
            if (LO(d5) == 0u)                                            /* 0x003C7C */
                d5 = 0u;                                                 /* 0x003C7E run finished */
            d5 = swap_w(d5);                                             /* 0x003C80, 0x003C82 */
        } else {
            d0 = set_word(d0, rd16(m, a1)); a1 += 2u;                    /* 0x003C84 move.w (a1)+,d0 */
            if (LO(d0) & 0x8000u) {                                      /* 0x003C86 bpl */
                uint32_t run = 0u;
                if (LO(d0) >= 0xF000u)                                   /* 0x003C88, 0x003C8C 0xFnnn: ascending tiles */
                    run = 0xFFFFFFFFu;                                   /* 0x003C98 moveq #-1,d5 */
                else if (LO(d0) >= 0xE000u)                              /* 0x003C8E, 0x003C92 0xEnnn: the same tile */
                    run = 1u;                                            /* 0x003C94, 0x003C96 moveq #1,d5 */
                if (run != 0u) {
                    d5 = swap_w(run);                                    /* 0x003C9A */
                    d5 = set_word(d5, LO(d0) & 0x0FFFu);                 /* 0x003C9C, 0x003C9E repeat count */
                    d5 = swap_w(d5);                                     /* 0x003CA2 */
                    d0 = set_word(d0, rd16(m, a1)); a1 += 2u;            /* 0x003CA4 */
                }
            }
        }
        if (LO(d0) != 0u) {                                              /* 0x003CA6, 0x003CA8 */
            d0 &= 0xFFFFu;                                               /* 0x003CAA */
            a3 = a2 + d0;                                                /* 0x003CB0, 0x003CB2 */
            wr16(m, a0, (uint16_t)a3);                                   /* 0x003CB4, 0x003CB6 exg d0,a3 */
            wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));             /* 0x003CB8, 0x003CBA, 0x003CBE */
            /* 0x003CC2 move.l a3,d0: the tile offset is back in d0; 0x003CC4 bra */
        } else {
            wr16(m, a0, 0u);                                             /* 0x003CC6 empty cell */
        }
        d6 = set_word(d6, (uint16_t)(d6 + 0x10u));                       /* 0x003CC8 */
        a0 = adda_w(a0, d6);                                             /* 0x003CCC */
        goto out;                                                        /* 0x003CCE, 0x003CD2 */
    }
    /* one cell */
    a2 = rd32(m, a1); a1 += 4u;                                          /* 0x003B48 */
    wr16(m, a0 + 2u, LO(d5));                                            /* 0x003B4A */
    d7 = swap_w(d7);                                                     /* 0x003B4E */
    wr32(m, a0 + 4u, d7);                                                /* 0x003B50 */
    d0 = set_word(d0, rd16(m, a1));                                      /* 0x003B54 */
    if (LO(d0) != 0u) {                                                  /* 0x003B56, 0x003B58 */
        d0 &= 0xFFFFu;                                                   /* 0x003B5A */
        a3 = a2 + d0;                                                    /* 0x003B60, 0x003B62 */
        wr16(m, a0, (uint16_t)a3);                                       /* 0x003B64, 0x003B66 exg d0,a3 */
        wr16(m, a0 + 0xAu, (uint16_t)((a3 >> 16) & 3u));                 /* 0x003B68, 0x003B6A, 0x003B6E */
        /* 0x003B72 move.l a3,d0: the tile offset is back in d0; 0x003B74 bra */
    } else {
        wr16(m, a0, 0u);                                                 /* 0x003B76 empty cell */
    }
    wr16(m, a0 + 8u, LO(d4));                                            /* 0x003B78 */
    a0 += 0x10u;                                                         /* 0x003B7C */

out:                                                                     /* 0x003B80, 0x003B84 */
    r->a[2] = rd32(m, r->a[7]);                                          /* movem.l (a7)+,a2-a3 */
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;                                                      /* rts */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0; r->a[1] = a1;
    if (resumed) r->pc = rd32(m, r->a[7] - 4u);
    return 0;
}
