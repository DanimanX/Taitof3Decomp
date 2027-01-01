/* ROM 0x0669B6: EOR-mask and blit longword tile block from (SP+4) to (SP+8) with key (SP+12). */
#include "pb_auto.h"

int Pb_0669B6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame;
    uint32_t save_sp;
    uint32_t a0, a1, a2, d4, d5, d6;
    uint16_t d0w, d1w, d2w, d3w, d4w;

    /* Mid-routine entry for captures: 0x0669DE jumps into 0x006A00 (code opcodes, not function pointers), so the game never reaches 0x0669E0..0x0669FE. */
    switch (r->pc) {
    case 0x0669E0u:
        goto L_0669E0;
    default:
        break;
    }

    a6_frame = sp - 4u;
    save_sp = a6_frame - 40u;

    wr32(m, a6_frame, r->a[6]);                     /* 0x0669B6 link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x0669BA movem.l d0-d6/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->a[0]);
    wr32(m, save_sp + 32u, r->a[1]);
    wr32(m, save_sp + 36u, r->a[2]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x0669BE movea.l $8(a6), a0 */
    a1 = rd32(m, a6_frame + 12u);                   /* 0x0669C2 movea.l $c(a6), a1 */
    d0w = rd16(m, a0);                              /* 0x0669C6 move.w (a0)+, d0 */
    a0 += 2u;
    d1w = rd16(m, a0);                              /* 0x0669C8 move.w (a0)+, d1 */
    a0 += 2u;
    d5 = rd32(m, a6_frame + 16u) & 0xFFFF0000u;     /* 0x0669CA..0x0669CE move.l $10(a6), d5 ; clr.w d5 */
    d4 = (d5 >> 30) & 3u;                           /* 0x0669D0 bfextu d5{0:2}, d4 */
    a2 = 0x00006A00u;                               /* 0x0669D4 lea.l $6a00.l, a2 */
    a2 = rd32(m, a2 + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 4)); /* 0x0669DA movea.l (a2, d4.w * 4), a2 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    push_long(m, r, 0x000669E0u);                   /* 0x0669DE jsr (a2) (0x006A00 holds code opcodes, not function pointers) */
    r->pc = a2 & 0x00FFFFFFu;
    return 0;

L_0669E0:
    d2w = (uint16_t)r->d[2];
    d3w = (uint16_t)r->d[3];
    a0 = r->a[0];
    a1 = r->a[1];
    d0w = (uint16_t)r->d[0];
    d1w = (uint16_t)r->d[1];
    d5 = r->d[5];
    do {
        a2 = a1;                                    /* 0x0669E0 movea.l a1, a2 */
        d4w = d1w;                                  /* 0x0669E2 move.w d1, d4 */
        do {
            d6 = rd32(m, a0) ^ d5;                  /* 0x0669E4..0x0669E6 move.l (a0)+, d6 ; eor.l d5, d6 */
            a0 += 4u;
            wr32(m, a1, d6);                        /* 0x0669E8 move.l d6, (a1) */
            a1 = (uint32_t)(a1 + (int32_t)(int16_t)d2w); /* 0x0669EA adda.w d2, a1 */
            d4w = (uint16_t)(d4w - 1u);             /* 0x0669EC subq.w #$1, d4 */
        } while ((int16_t)d4w > 0);                 /* 0x0669EE bgt.b $669e4 */
        a1 = (uint32_t)(a2 + (int32_t)(int16_t)d3w); /* 0x0669F0 lea.l (a2, d3.w), a1 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0669F4 subq.w #$1, d0 */
    } while ((int16_t)d0w > 0);                     /* 0x0669F6 bgt.b $669e0 */

    save_sp = r->a[7];                              /* 0x0669F8 movem.l (a7)+, d0-d6/a0-a2 */
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[1] = rd32(m, save_sp + 32u);
    r->a[2] = rd32(m, save_sp + 36u);
    a6_frame = r->a[6];
    r->a[6] = rd32(m, a6_frame);                    /* 0x0669FC unlk a6 */
    r->a[7] = a6_frame + 4u;
    r->pc = rd32(m, r->a[7]);                       /* 0x0669FE rts */
    r->a[7] += 4u;
    return 0;
}
