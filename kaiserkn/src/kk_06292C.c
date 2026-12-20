/* ROM 0x06292C: initialize ending cutscene task 3 (tilemap and palettes) and yield one frame. */
#include "kk_auto.h"

static int yield_06292C(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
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

int Kk_06292C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x06292Cu: goto L_06292C;
    case 0x062962u:
    case 0x0629ACu:
    case 0x0629BEu:
    case 0x062A38u:
    case 0x062A5Cu:
    case 0x062A6Au:
    case 0x062A84u:
    case 0x062A98u:
    case 0x062AD8u:
    case 0x062AE6u:
    case 0x062B00u:
    case 0x062B22u:
    case 0x062BC8u:
    case 0x062BF6u:
    case 0x062C20u:
    case 0x062C4Au:
    case 0x062C68u:
    case 0x062CE4u:
    case 0x062D06u:
    case 0x062D26u:
    case 0x062D60u:
    case 0x062D90u:
        /* 0x062962..0x062D90 (no capture reaches it yet, not counted) */
        return -1;
    default:
        return -1;
    }

L_06292C:
    r->d[0] = set_word(r->d[0], 0x1234u);                          /* 0x06292C move.w #$1234,d0 */
    push_long(m, r, 0x00062936u);                                  /* 0x062930 jsr $48196.l */
    if (sKk_048196(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x062936 move.w #$3,d0 */
    push_long(m, r, 0x00062940u);                                  /* 0x06293A jsr $5fd28.l */
    if (Kk_05FD28(m, r) != 0)
        return -1;

    r->a[0] = 0x00065334u;                                         /* 0x062940 lea.l $65334.l,a0 */
    r->d[0] = set_word(r->d[0], 0x0000u);                          /* 0x062946 move.w #$0,d0 */
    push_long(m, r, 0x00062950u);                                  /* 0x06294A jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0003u);                          /* 0x062950 move.w #$3,d0 */
    push_long(m, r, 0x0006295Au);                                  /* 0x062954 jsr $65640.l */
    if (Kk_065640(m, r) != 0)
        return -1;

    return yield_06292C(m, r, 0x0001u, 0x00062962u);               /* 0x06295A..0x06295E */
}
