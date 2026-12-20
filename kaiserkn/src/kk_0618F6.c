/* ROM 0x0618F6: initialize ending cutscene task 2 (palette, text, sprite, child task) and yield one frame. */
#include "kk_auto.h"

static int yield_0618F6(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x000A86u;
    return 0;
}

/* ROM 0x048196: update low nibble of 4x0xE0 words in GFX RAM 0x62B000 + (int16_t)(A5-0x7EF8) from each nibble of D0.w. */
static int sKk_048196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 12u;                                   /* 0x048196 movem.l d2-d4,-(a7) */
    uint32_t a0 = 0x0062B000u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x04819C..0x0481A2 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d4w = 3u;                                             /* 0x04819A moveq #$3,d4 */

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[2]);
    wr32(m, sp + 4u, r->d[3]);
    wr32(m, sp + 8u, r->d[4]);

    for (;;) {
        d0w = (uint16_t)((d0w << 4) | (d0w >> 12));                /* 0x0481A6 rol.w #$4,d0 */
        d1w = d0w & 0x000Fu;                                       /* 0x0481A8..0x0481AA move.w d0,d1 ; andi.w #$f,d1 */
        if (d1w != 0u) {                                           /* 0x0481AE beq.b $481d0 */
            uint16_t d3w = 0x00DFu;                                /* 0x0481B8 move.w #$df,d3 */
            d1w |= (uint16_t)(rd16(m, a0) & 0xFFF0u);              /* 0x0481B0..0x0481B6 */
            for (;;) {
                wr16(m, a0, d1w);                                  /* 0x0481BC move.w d1,(a0)+ */
                a0 += 2u;
                d3w = (uint16_t)(d3w - 1u);                        /* 0x0481BE dbra d3,$481bc */
                if (d3w == 0xFFFFu) {
                    break;
                }
            }
            a0 += 0x40u;                                           /* 0x0481C2 lea.l $40(a0),a0 */
        } else {
            a0 += 0x0200u;                                         /* 0x0481D0 lea.l $200(a0),a0 */
        }
        d4w = (uint16_t)(d4w - 1u);                                /* 0x0481C6/0x0481D4 dbra d4,$481a6 */
        if (d4w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->d[2] = rd32(m, sp + 0u);                                    /* 0x0481CA/0x0481D8 movem.l (a7)+,d2-d4 */
    r->d[3] = rd32(m, sp + 4u);
    r->d[4] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    r->a[7] += 4u;                                                 /* 0x0481CE/0x0481DC rts */
    return 0;
}

/* ROM 0x05C6D8: dispatch cutscene text helper (delegates to 0x056CE4 when ROM flag 0x1FFFFE != 1). */
static int sKk_05C6D8(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, 0x001FFFFEu) != 1u) {                              /* 0x05C6D8..0x05C6E0 */
        return Kk_056CE4(m, r);
    }
    /* 0x05C6E4 (no capture reaches it yet, not counted) */
    return -1;
}

int Kk_0618F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0618F6u: goto L_0618F6;
    case 0x061968u:
    case 0x0619A0u:
    case 0x0619DCu:
    case 0x0619FCu:
    case 0x061A2Au:
    case 0x061A70u:
    case 0x061AAEu:
    case 0x061ACCu:
    case 0x061AF6u:
    case 0x061B96u:
    case 0x061BBCu:
    case 0x061BDCu:
    case 0x061BFEu:
    case 0x061C88u:
    case 0x061CBAu:
    case 0x061CCAu:
    case 0x061CF2u:
    case 0x061D14u:
    case 0x061D50u:
    case 0x061D62u:
    case 0x061D8Eu:
    case 0x061DBAu:
        /* 0x061968..0x061DBA (no capture reaches it yet, not counted) */
        return -1;
    default:
        return -1;
    }

L_0618F6:
    r->d[0] = set_word(r->d[0], 0x1245u);                          /* 0x0618F6 move.w #$1245,d0 */
    push_long(m, r, 0x00061900u);                                  /* 0x0618FA jsr $48196.l */
    if (sKk_048196(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x061900 move.w #$3,d0 */
    push_long(m, r, 0x0006190Au);                                  /* 0x061904 jsr $5fd28.l */
    if (Kk_05FD28(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x30E0u);                          /* 0x06190A move.w #$30e0,d0 */
    push_long(m, r, 0x00061914u);                                  /* 0x06190E jsr $4817c.l */
    if (Kk_04817C(m, r) != 0)
        return -1;

    r->a[0] = 0x000652D0u;                                         /* 0x061914 lea.l $652d0.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x06191A move.w #$0,d0 */
    push_long(m, r, 0x00061924u);                                  /* 0x06191E jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    r->d[0] = 3u;                                                  /* 0x061924 moveq #$3,d0 */
    push_long(m, r, 0x0006192Cu);                                  /* 0x061926 jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0xFF0Cu);                          /* 0x06192C move.w #$ff0c,d0 */
    r->d[1] = set_word(r->d[1], 0x0003u);                          /* 0x061930 move.w #$3,d1 */
    push_long(m, r, 0x0006193Au);                                  /* 0x061934 jsr $5c6d8.l */
    if (sKk_05C6D8(m, r) != 0)
        return -1;

    r->d[0] = 7u;                                                  /* 0x06193A moveq #$7,d0 */
    r->d[4] = 0u;                                                  /* 0x06193C moveq #$0,d4 */
    wr16(m, a5 + 0x677Eu, 0x0000u);                                /* 0x06193E move.w #$0,$677e(a5) */
    wr16(m, a5 + 0x6782u, 0x0000u);                                /* 0x061944 move.w #$0,$6782(a5) */
    push_long(m, r, 0x00061950u);                                  /* 0x06194A jsr $5fb48.l */
    if (Kk_05FB48(m, r) != 0)
        return -1;

    push_long(m, r, 0x00061E52u);                                  /* 0x061950 move.l #$61e52,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x061956 move.w #$2b,-(a7) */
    push_long(m, r, 0x0006195Eu);                                  /* 0x06195A jsr $c56.w */
    if (Kk_000C56(m, r) != 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x06195E addq.l #$6,a7 */

    return yield_0618F6(m, r, 0x0001u, 0x00061968u);               /* 0x061960..0x061964 */
}
