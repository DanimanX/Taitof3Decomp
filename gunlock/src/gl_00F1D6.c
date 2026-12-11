/* ROM 0x00F1D6: inner loop of the tilemap line blitter: for each (A4)+
 * record (start long, divisor word, colour word) it divides the delta,
 * clamps it to 0x70..0xE0 and fills a vertical run of tilemap cells
 * (colour byte at A2+0x4000, line word at A2, tile word from the ROM table
 * at A3 into A2+0x6000), ending by clearing two sentinel words behind the
 * destination pointer at A5-0x5CA0. */
#include "gl_auto.h"

int Gl_00F1D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1], a2 = r->a[2], a3 = r->a[3], a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d0, d1, d2, d3, d4 = (uint16_t)r->d[4], d5 = (uint16_t)r->d[5];
    uint16_t d6 = (uint16_t)r->d[6], d7 = (uint16_t)r->d[7];
    uint32_t q;
    uint8_t col;
    uint32_t a0;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[1];
    d1 = (uint16_t)r->d[1];
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)r->d[2];
    d2 = (uint16_t)r->d[2];
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)r->d[3];
    d3 = (uint16_t)r->d[3];

l_f1d6:
    /* 0x00F1D6 cmp.w d4,d1 ; ble 0xF1E6 */
    if ((int16_t)(d1 - d4) > 0)
        goto l_f1da;
    goto l_f1e6;

l_f1da:
    d1 = 0x00E0u;                              /* 0x00F1DA move.w #$e0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d1 != d3) goto l_f202;                 /* 0x00F1DE bne */
    goto l_f27a;                               /* 0x00F1E2 */

l_f1e6:
    r->d[1] = 0xFFFFFFFFu;                     /* 0x00F1E6 moveq #-1,d1 */
    d1 = 0xFFFFu;
    if (d1 != d3) goto l_f202;                 /* 0x00F1E8 bne */
    goto l_f27a;                               /* 0x00F1EC */

l_f1ec:
    goto l_f27a;                               /* 0x00F1EC bra.w 0xF27A */

l_f1f0:
    q = rd32(m, a4);                           /* 0x00F1F0 move.l (a4)+,d1 */
    a4 += 4u;
    q -= a1;                                   /* 0x00F1F2 sub.l a1,d1 */
    r->d[1] = q;
    {
        uint16_t div = rd16(m, a4);            /* 0x00F1F4 divs.w (a4)+,d1 */
        int32_t sd = (int16_t)div;

        a4 += 2u;
        if (sd == 0) {
            goto l_f1ec;                       /* 0x00F1F6 bvs */
        } else {
            int32_t qq = (int32_t)q / sd;
            int32_t rem = (int32_t)q % sd;

            if (qq > 32767 || qq < -32768) {
                goto l_f1ec;                   /* 0x00F1F6 bvs: d1 unchanged */
            }
            r->d[1] = ((uint32_t)(uint16_t)rem << 16) | (uint16_t)qq;
        }
    }
    d1 = (uint16_t)r->d[1];                    /* 0x00F1F8 add.w d4,d1 */
    d1 = (uint16_t)(d1 + d4);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if ((uint16_t)d1 >= d5) goto l_f1d6;       /* 0x00F1FA bcc */
    if (d1 == d3) goto l_f26e;                 /* 0x00F1FE beq */

l_f202:
    if ((int16_t)(d1 - d3) < 0) goto l_f232;   /* 0x00F202 blt */
    /* 0x00F204 move.w (a4)+,d2 */
    d2 = rd16(m, a4);
    a4 += 2u;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    d0 = (uint16_t)(d3 - d6);                  /* 0x00F206..0x00F208 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    col = (uint8_t)(d2 & 0xFFu);
    wr8(m, a2 + 0x4000u + (uint32_t)(int32_t)(int16_t)d3 * 2u, col);  /* 0x00F20A */
    d0 &= 0x01FFu;                             /* 0x00F210 andi.w #$1ff,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a2 + (uint32_t)(int32_t)(int16_t)d3 * 2u, d0);            /* 0x00F214 */
    d0 = (uint16_t)(d0 + 1u);                  /* 0x00F218 addq.w #1,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a2 + 0x6000u + (uint32_t)(int32_t)(int16_t)d3 * 2u,
         rd16(m, a3 + (uint32_t)(uint32_t)(int32_t)(int16_t)d2 * 2u)); /* 0x00F21A */
    d3 = (uint16_t)(d3 + 1u);                  /* 0x00F222 addq.w #1,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    if (d3 != d1) goto l_f20a;                 /* 0x00F224 bne */
    d6 = (uint16_t)(d6 + 1u);                  /* 0x00F228 addq.w #1,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    d7 = (uint16_t)(d7 - 1u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    if (d7 != 0xFFFFu) goto l_f1f0;            /* 0x00F22A dbra d7 */
    goto l_f27a;                               /* 0x00F22E */

l_f232:
    d3 = d1;                                   /* 0x00F232 move.w d1,d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    d6 = (uint16_t)(d6 + 1u);                  /* 0x00F234 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    a4 += 2u;                                  /* 0x00F236 addq.l #2,a4 */
    d7 = (uint16_t)(d7 - 1u);                  /* 0x00F238 dbra d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    if (d7 != 0xFFFFu) goto l_f1f0;
    goto l_f27a;

l_f20a:
    /* 0x00F20A: second and later cells of the run */
    d0 &= 0x01FFu;                             /* 0x00F210 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a2 + 0x4000u + (uint32_t)(int32_t)(int16_t)d3 * 2u, col);  /* 0x00F20A */
    wr16(m, a2 + (uint32_t)(int32_t)(int16_t)d3 * 2u, d0);            /* 0x00F214 */
    d0 = (uint16_t)(d0 + 1u);                  /* 0x00F218 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr16(m, a2 + 0x6000u + (uint32_t)(int32_t)(int16_t)d3 * 2u,
         rd16(m, a3 + (uint32_t)(uint32_t)(int32_t)(int16_t)d2 * 2u)); /* 0x00F21A */
    d3 = (uint16_t)(d3 + 1u);                  /* 0x00F222 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    if (d3 != d1) goto l_f20a;                 /* 0x00F224 */
    d6 = (uint16_t)(d6 + 1u);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    d7 = (uint16_t)(d7 - 1u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    if (d7 != 0xFFFFu) goto l_f1f0;
    goto l_f27a;

l_f26e:
    d6 = (uint16_t)(d6 + 1u);                  /* 0x00F26E addq.w #1,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    a4 += 2u;                                  /* 0x00F270 addq.l #2,a4 */
    d7 = (uint16_t)(d7 - 1u);                  /* 0x00F272 dbra d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    if (d7 != 0xFFFFu) goto l_f1f0;
    goto l_f27a;

l_f27a:
    a0 = rd32(m, a5 - 0x5CA0u);                /* 0x00F27A movea.l -$5ca0(a5),a0 */
    r->a[0] = a0;
    wr16(m, a0 - 2u, 0u);                      /* 0x00F27E clr.w -2(a0) */
    wr16(m, a0 + 0x01C0u, 0u);                 /* 0x00F282 clr.w $1c0(a0) */
    r->a[4] = a4;
    r->a[7] += 4u;                             /* 0x00F286 rts */
    return 0;
}
