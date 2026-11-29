/* ROM 0x003200: flush the two pending-command tables to the sound queue at
 * A5-0x7E2C, then re-arm the DPRAM word at 0xC00480 with twice its value:
 *
 *   0x003200  movem.l d0-d4/a0-a3,-(sp)
 *   0x003204  a1 = 0xC00000 (sound DPRAM) ; d1 = w[0xC00480] >> 1
 *   0x003226  for d3 = 0..0x7F: if byte[A5-0x7EAC+d3] != 0, clear it and queue
 *             the 0x486 (id) and 0x382 (id) records through 0x2E8C
 *   0x003254  for d2 = 1..5, d3 = 1..8: idx = (d2-1)*8+d3; if w[X+2*idx] != 0
 *             and byte[X+1+2*idx] != 0 (X = A5-0x6172) clear both and queue the
 *             0x58F (d2,d3,value) record
 *   0x003298  w[0xC00480] = d1 * 2 ; movem.l (sp)+ ; rts
 *
 * The two indexed EAs at 0x3260/0x326A are A5-0x6152+D0.w*2 (word) and
 * A5-0x6171+D0.w (byte): the raw extension displacements 0x9EAE / 0x9E8F are
 * SIGNED. The capture agrees (the 0x58F records carry the byte at
 * 0x401E8F+idx as their last field, and the word table is 0x401EB0+2*idx). */
#include "ea_auto.h"

int Ea_003200(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a1 = 0xC00000u;
    uint32_t a0 = r->a[0], a2, a3, q;
    uint16_t d0, d1, d2, d3, d4, idx;

    /* 0x003200 movem.l d0-d4/a0-a3,-(a7) */
    r->a[7] = sp - 36u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[3]);

    /* 0x003204 lea.l $c00000,a1 ; 0x00320a d1 = w[$480(a1)] >> 1 */
    d1 = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);
    d3 = 0u;                                             /* 0x003210 */
    d0 = 0u;                                             /* 0x003212 */
    d2 = 0x7Fu;                                          /* 0x003214 */
    a2 = a5 - 0x7EACu;                                   /* 0x003216 */
    do {
        d4 = rd8(m, a2 + d3);                            /* 0x00321A */
        if (d4 != 0u) {                                  /* 0x00321E */
            wr8(m, a2 + d3, 0u);                         /* 0x003220 */
            q = a5 - 0x7E2Cu;                            /* 0x003224 */
            wr16(m, q, 0x0486u);                         /* 0x003228 */
            wr8(m, q + 2u, (uint8_t)d4);                 /* 0x00322C */
            wr8(m, q + 3u, 0u);                         /* 0x00322E */
            r->a[1] = a1;                               /* 0x003232 bsr 0x2E8C */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            push_long(m, r, 0x003236u);
            Ea_002E8C(m, r);
            d1 = (uint16_t)r->d[1];
            q = a5 - 0x7E2Cu;                            /* 0x003236 */
            wr16(m, q, 0x0382u);                         /* 0x00323A */
            wr8(m, q + 2u, (uint8_t)d4);                 /* 0x00323E */
            r->a[1] = a1;                               /* 0x003240 bsr 0x2E8C */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
            push_long(m, r, 0x003244u);
            Ea_002E8C(m, r);
            d1 = (uint16_t)r->d[1];
        }
        d3 = (uint16_t)(d3 + 1u);                        /* 0x003244 */
    } while (--d2 != 0xFFFFu);                           /* 0x003246 dbra d2 */

    d2 = 1u;                                             /* 0x00324A */
    d4 = 4u;                                             /* 0x00324E */
    do {
        d3 = 1u;                                         /* 0x003254 */
        do {
            d0 = (uint16_t)((uint16_t)(d2 - 1u) << 3);   /* 0x003256..0x00325C */
            d0 = (uint16_t)((uint8_t)d0 + (uint8_t)d3);  /* 0x00325E add.b d3,d0 */
            idx = d0;
            a3 = a5 - 0x6152u
               + (uint32_t)((int32_t)(int16_t)idx * 2);  /* 0x003260 */
            if (rd16(m, a3) != 0u) {                     /* 0x003266 */
                a2 = a5 - 0x6171u
                   + (uint32_t)(int32_t)(int16_t)idx;    /* 0x00326A */
                d0 = rd8(m, a2);                         /* 0x003270 */
                if (d0 != 0u) {                          /* 0x003272 */
                    wr16(m, a3, 0u);                     /* 0x003274 */
                    wr8(m, a2, 0u);                      /* 0x003276 */
                    q = a5 - 0x7E2Cu;                    /* 0x003278 */
                    wr16(m, q, 0x058Fu);                 /* 0x00327C */
                    wr8(m, q + 2u, (uint8_t)d2);         /* 0x003280 */
                    wr8(m, q + 3u, (uint8_t)d3);         /* 0x003282 */
                    wr8(m, q + 4u, (uint8_t)d0);         /* 0x003284 */
                    r->a[1] = a1;                        /* 0x003286 bsr 0x2E8C */
                    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
                    push_long(m, r, 0x00328Au);
                    Ea_002E8C(m, r);
                    d1 = (uint16_t)r->d[1];
                }
            }
            d3 = (uint16_t)(d3 + 1u);                    /* 0x00328A */
        } while (d3 <= 8u);                              /* 0x00328C bls */
        d2 = (uint16_t)(d2 + 1u);                        /* 0x003292 */
    } while (--d4 != 0xFFFFu);                           /* 0x003294 dbra d4 */

    d1 = (uint16_t)(d1 + d1);                            /* 0x003298 */
    wr16(m, a1 + 0x0480u, d1);                           /* 0x00329A */

    /* 0x00329E movem.l (a7)+,d0-d4/a0-a3 ; 0x0032A2 rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[7] = sp + 4u;
    (void)a0;
    return 0;
}
