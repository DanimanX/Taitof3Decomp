/* ROM 0x044468: allocate and initialize a bubble-group object at A5-0x66B8 and record A5-0xBE4. */ /* Fixed (stack pass 2): writes its movem.l d0-d1/a0/a6 frame; d0 kept live into 0x044D7C/0x0431AE. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records with bit 7 of byte 0 clear. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);                                   /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au);            /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                                                    /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                                          /* 0x0174B2 */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {                                     /* 0x0174C4 */
            wr8(m, a0, 0u);                                              /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);                                        /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);                              /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;                            /* 0x0174F0 */
        d2 += 1u;                                                        /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);                                        /* 0x0174F4 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                                       /* 0x0174F8 */
}

int Bb_044468(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp_entry = r->a[7], a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t a6;

    r->a[7] = sp_entry - 16u;                                            /* 0x044468 movem.l d0-d1/a0/a6,-(a7) */
    /* Whalefix: write that movem frame (d0,d1,a0,a6 ascending). */
    wr32(m, sp_entry - 16u, sv_d0);
    wr32(m, sp_entry - 12u, sv_d1);
    wr32(m, sp_entry - 8u, sv_a0);
    wr32(m, sp_entry - 4u, sv_a6);
    push_long(m, r, a5 - 0x66B8u);                                       /* 0x04446C */
    push_word(m, r, 0x40u);                                              /* 0x044470 */
    push_word(m, r, 0x17u);                                              /* 0x044474 */
    push_long(m, r, 0u);                                                 /* 0x044478 */
    push_long(m, r, 0x044484u);                                          /* 0x04447E */
    h_0174B2(m, r);
    a6 = rd32(m, r->a[7]);                                               /* 0x044484 */
    r->a[6] = a6;
    r->a[7] += 12u;                                                      /* 0x044486 */
    if (a6 != 0u) {                                                      /* 0x04448A-0x044490 */
        uint16_t d0w;
        wr16(m, a5 + 0x35Au, (uint16_t)(rd16(m, a5 + 0x35Au) + 1u));    /* 0x044494 */
        wr32(m, a6, 0u);                                                 /* 0x044498 */
        wr8(m, a6, 0x8Cu);                                               /* 0x04449E */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 0x40u);                        /* 0x0444A2 */
        wr8(m, a6 + 1u, rd8(m, a6 + 1u) | 0x20u);                        /* 0x0444A8 */
        wr8(m, a6 + 0x2Bu, 1u);                                          /* 0x0444AE */
        wr8(m, a6 + 0x0Eu, 0u);                                          /* 0x0444B4 */
        wr32(m, a6 + 0x38u, 0x04507Eu);                                  /* 0x0444BA */
        d0w = rd16(m, r->a[7] + 0x28u);                                  /* 0x0444C2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;  /* Whalefix: d0 stays live into callees */
        wr8(m, a6 + 0x29u, (uint8_t)d0w);                                /* 0x0444C6 */
        wr16(m, a6 + 4u, 0u);                                            /* 0x0444CA */
        wr16(m, a6 + 0x10u, 0x8080u);                                    /* 0x0444D0 */
        push_long(m, r, 0x0444DAu);                                      /* 0x0444D6 */
        if (Bb_044D7C(m, r) < 0)
            return -1;
        wr16(m, a6 + 0x18u, 0x1212u);                                    /* 0x0444DA */
        wr16(m, a6 + 0x16u, 0u);                                         /* 0x0444E0 */
        wr16(m, a6 + 0x3Eu, 0xFFFFu);                                    /* 0x0444E6 */
        wr16(m, a6 + 0x3Cu, 0u);                                         /* 0x0444EC */
        wr32(m, a6 + 0x34u, rd32(m, r->a[7] + 0x1Eu));                   /* 0x0444F2 */
        wr8(m, a6 + 0x14u, rd8(m, r->a[7] + 0x15u));                     /* 0x0444F8 */
        push_long(m, r, a6);                                             /* 0x0444FE */
        push_long(m, r, 0x044504u);                                      /* 0x044500 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u;                                                   /* 0x044504 */
        wr32(m, a6 + 6u, rd32(m, r->a[7] + 0x1Au));                      /* 0x044508 */
        wr32(m, a6 + 0x0Au, rd32(m, r->a[7] + 0x16u));                   /* 0x04450E */
        d0w = rd16(m, r->a[7] + 0x2Au);                                  /* 0x044514 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
        wr32(m, a5 - 0x0BE4u, rd32(m, 0x044526u + (int32_t)(int16_t)d0w * 4)); /* 0x044518 */
        wr16(m, a6 + 0x30u, d0w);                                        /* 0x044520 */
    }
    r->d[0] = sv_d0; r->d[1] = sv_d1; r->a[0] = sv_a0; r->a[6] = sv_a6;  /* 0x044524 */
    r->a[7] = sp_entry + 4u;                                             /* 0x044528 rts */
    return 0;
}
