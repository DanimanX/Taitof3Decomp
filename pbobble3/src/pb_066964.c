/* ROM 0x066964: UNVERIFIED (unreferenced in unver_ok.tsv; loads pointer table from 0x006A00 which holds code instead of 0x066A00): copy/XOR tilemap rect from (A0) to VRAM (A1) with orientation dispatch. */
#include "pb_auto.h"

int Pb_066964(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint32_t a0, a1, a2;
    uint32_t d0, d1, d2, d3, d4, d5, d6;
    uint16_t d0w, d1w, d4w;

    if (r->pc == 0x00066992u) {
        goto L_066992; /* mid-routine segment entry: game never reaches past 0x066990 jsr (a2) */
    }

    push_long(m, r, r->a[6]);                       /* 0x066964 link.w a6, #$0 */
    r->a[6] = r->a[7];

    save_sp = r->a[7] - 40u;                        /* 0x066968 movem.l d0-d6/a0-a2, -(a7) */
    r->a[7] = save_sp;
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

    a0 = rd32(m, r->a[6] + 8u);                     /* 0x06696C movea.l $8(a6), a0 */
    a1 = rd32(m, r->a[6] + 12u);                    /* 0x066970 movea.l $c(a6), a1 */
    d6 = set_word(r->d[6], rd16(m, r->a[6] + 16u)); /* 0x066974 move.w $10(a6), d6 */
    d0 = set_word(r->d[0], rd16(m, a0));            /* 0x066978 move.w (a0)+, d0 */
    a0 += 2u;
    d1 = set_word(r->d[1], rd16(m, a0));            /* 0x06697A move.w (a0)+, d1 */
    a0 += 2u;
    d5 = rd32(m, r->a[6] + 18u);                    /* 0x06697C move.l $12(a6), d5 */
    d5 &= 0xFFFF0000u;                              /* 0x066980 clr.w d5 */
    d4 = (d5 >> 30) & 3u;                           /* 0x066982 bfextu d5{0:2}, d4 */
    a2 = 0x00006A00u;                               /* 0x066986 lea.l $6a00.l, a2 */
    a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d4 * 4u); /* 0x06698C movea.l (a2, d4.w * 4), a2 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    push_long(m, r, 0x00066992u);                   /* 0x066990 jsr (a2) */
    r->pc = a2 & 0x00FFFFFFu;                       /* 0x006A00 holds code (e64b 8043...), not pointer table (which is at 0x066A00) */
    return 0;

L_066992:
    d0 = r->d[0];
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    d5 = r->d[5];
    d6 = r->d[6];
    a0 = r->a[0];
    a1 = r->a[1];

    d5 = (d5 & ~0x01FF0000u) | (((uint32_t)(uint16_t)d6 & 0x01FFu) << 16); /* 0x066992 bfins d6, d5{7:9} */
    d0w = (uint16_t)d0;
    d1w = (uint16_t)d1;

    do {
        a2 = a1;                                    /* 0x066996 movea.l a1, a2 */
        d4w = d1w;                                  /* 0x066998 move.w d1, d4 */
        do {
            d6 = rd32(m, a0);                       /* 0x06699A move.l (a0)+, d6 */
            a0 += 4u;
            d6 ^= d5;                               /* 0x06699C eor.l d5, d6 */
            wr32(m, a1, d6);                        /* 0x06699E move.l d6, (a1) */
            a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x0669A0 adda.w d2, a1 */
            d4w = (uint16_t)(d4w - 1u);             /* 0x0669A2 subq.w #$1, d4 */
        } while ((int16_t)d4w > 0);                 /* 0x0669A4 bgt.b $6699a */

        a1 = a2 + (uint32_t)(int32_t)(int16_t)(uint16_t)d3; /* 0x0669A6 lea.l (a2, d3.w), a1 */
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0669AA subq.w #$1, d0 */
    } while ((int16_t)d0w > 0);                     /* 0x0669AC bgt.b $66996 */

    save_sp = r->a[7];
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0669AE movem.l (a7)+, d0-d6/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->a[0] = rd32(m, save_sp + 28u);
    r->a[1] = rd32(m, save_sp + 32u);
    r->a[2] = rd32(m, save_sp + 36u);
    r->a[7] = r->a[6];                              /* 0x0669B2 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                       /* 0x0669B4 rts */
    r->a[7] += 4u;
    return 0;
}
