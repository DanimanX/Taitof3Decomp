/* ROM 0x02579E: update P1/P2/high-score HUD icons via Kk_003E3C and redraw changed 8-digit decimal scores via 0x025906. */
#include "kk_auto.h"

/* ROM 0x025906: draw 8-digit decimal score in D0 at tilemap A0 (right-to-left) with palette word D6.w via Kk_02594C. */
static int sKk_025906(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t divs[7] = {
        10000000u, 1000000u, 100000u, 10000u, 1000u, 100u, 10u
    };
    static const uint32_t ret_pcs[7] = {
        0x00025912u, 0x0002591Cu, 0x00025926u, 0x00025930u,
        0x0002593Au, 0x00025940u, 0x00025946u
    };
    int i;
    uint16_t d1w, w;

    r->d[3] = 0u;                                                  /* 0x025906 moveq #$0,d3 */
    for (i = 0; i < 7; i++) {
        r->d[2] = divs[i];                                         /* 0x025908..0x025940 */
        push_long(m, r, ret_pcs[i]);                               /* 0x02590E..0x025942 jsr $2594c(pc) */
        if (Kk_02594C(m, r) < 0) {
            return -1;
        }
    }

    d1w = (uint16_t)r->d[0];                                       /* 0x025946 move.w d0,d1 */
    w = (uint16_t)(d1w + 0x00C0u) | (uint16_t)r->d[6];             /* 0x025948->0x025968..0x02596C jmp $25968 ; addi.w #$c0,d1 ; or.w d6,d1 */
    wr16(m, r->a[0], w);                                           /* 0x02596E move.w d1,(a0) */
    w = (uint16_t)(w + 0x0010u);                                   /* 0x025970 addi.w #$10,d1 */
    r->d[1] = set_word(r->d[1], w);
    wr16(m, r->a[0] - 0x80u, w);                                   /* 0x025974 move.w d1,-$80(a0) */
    r->a[0] -= 2u;                                                 /* 0x025978 subq.w #$2,a0 */
    r->d[3] = 0xFFFFFFFFu;                                         /* 0x02597A moveq #$ff,d3 */
    r->a[7] += 4u;                                                 /* 0x02597C rts */
    return 0;
}

int Kk_02579E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    push_long(m, r, r->d[6]);                                      /* 0x02579E movem.l d3-d6,-(a7) */
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);

    if (rd8(m, a5 + 0x139Bu) != 0u) {                              /* 0x0257A2..0x0257A6 tst.b $139b(a5) ; beq.b $257f0 */
        r->d[0] = set_word(r->d[0], 0x1376u);                      /* 0x0257A8 move.w #$1376,d0 */
        r->d[2] = set_word(r->d[2], 0x0150u);                      /* 0x0257AC move.w #$150,d2 */
        r->d[3] = set_word(r->d[3], 0x00E0u);                      /* 0x0257B0 move.w #$e0,d3 */
        r->d[4] = set_word(r->d[4], 0x00FFu);                      /* 0x0257B4 move.w #$ff,d4 */
        r->d[5] = set_word(r->d[5], 0x0340u);                      /* 0x0257B8 move.w #$340,d5 */
        push_long(m, r, 0x000257C0u);                              /* 0x0257BC jsr $3e3c.w */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        d0 = rd32(m, a3 + 0xE0u);                                  /* 0x0257C0 move.l $e0(a3),d0 */
        r->d[0] = d0;
        if (d0 != rd32(m, a5 + 0x40B6u)) {                         /* 0x0257C4..0x0257C8 cmp.l $40b6(a5),d0 ; beq.b $257f0 */
            /* 0x0257CA (no capture reaches it yet, not counted) */
            if ((int32_t)d0 > 0x05F5E0FF) {                        /* 0x0257CA..0x0257D0 cmpi.l #$5f5e0ff,d0 ; ble.b $257dc */
                d0 = 0x05F5E0FFu;                                  /* 0x0257D2 move.l #$5f5e0ff,d0 */
                r->d[0] = d0;
                wr32(m, a3 + 0xE0u, d0);                           /* 0x0257D8 move.l d0,$e0(a3) */
            }
            r->a[0] = 0x0061CEC6u;                                 /* 0x0257DC lea.l $61cec6.l,a0 */
            r->d[6] = set_word(r->d[6], 0x8900u);                  /* 0x0257E2 move.w #$8900,d6 */
            push_long(m, r, 0x000257EAu);                          /* 0x0257E6 jsr $25906(pc) */
            if (sKk_025906(m, r) < 0) {
                return -1;
            }
            wr32(m, a5 + 0x40B6u, rd32(m, a3 + 0xE0u));            /* 0x0257EA move.l $e0(a3),$40b6(a5) */
        }
    }

    if (rd8(m, a5 + 0x139Cu) != 0u) {                              /* 0x0257F0..0x0257F4 tst.b $139c(a5) ; beq.b $2583e */
        r->d[0] = set_word(r->d[0], 0x1377u);                      /* 0x0257F6 move.w #$1377,d0 */
        r->d[2] = set_word(r->d[2], 0x0070u);                      /* 0x0257FA move.w #$70,d2 */
        r->d[3] = set_word(r->d[3], 0x00E0u);                      /* 0x0257FE move.w #$e0,d3 */
        r->d[4] = set_word(r->d[4], 0x00FFu);                      /* 0x025802 move.w #$ff,d4 */
        r->d[5] = set_word(r->d[5], 0x0340u);                      /* 0x025806 move.w #$340,d5 */
        push_long(m, r, 0x0002580Eu);                              /* 0x02580A jsr $3e3c.w */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        d0 = rd32(m, a4 + 0xE0u);                                  /* 0x02580E move.l $e0(a4),d0 */
        r->d[0] = d0;
        if (d0 != rd32(m, a5 + 0x40BAu)) {                         /* 0x025812..0x025816 cmp.l $40ba(a5),d0 ; beq.b $2583e */
            /* 0x025818 (no capture reaches it yet, not counted) */
            if ((int32_t)d0 > 0x05F5E0FF) {                        /* 0x025818..0x02581E cmpi.l #$5f5e0ff,d0 ; ble.b $2582a */
                d0 = 0x05F5E0FFu;                                  /* 0x025820 move.l #$5f5e0ff,d0 */
                r->d[0] = d0;
                wr32(m, a4 + 0xE0u, d0);                           /* 0x025826 move.l d0,$e0(a4) */
            }
            r->a[0] = 0x0061CE8Eu;                                 /* 0x02582A lea.l $61ce8e.l,a0 */
            r->d[6] = set_word(r->d[6], 0x8900u);                  /* 0x025830 move.w #$8900,d6 */
            push_long(m, r, 0x00025838u);                          /* 0x025834 jsr $25906(pc) */
            if (sKk_025906(m, r) < 0) {
                return -1;
            }
            wr32(m, a5 + 0x40BAu, rd32(m, a4 + 0xE0u));            /* 0x025838 move.l $e0(a4),$40ba(a5) */
        }
    }

    d0 = rd32(m, a3 + 0xE0u);                                      /* 0x02583E move.l $e0(a3),d0 */
    r->d[0] = d0;
    if ((int32_t)d0 <= (int32_t)rd32(m, a5 + 0x13B0u)) {           /* 0x025842..0x025846 cmp.l $13b0(a5),d0 ; bgt.b $25852 */
        d0 = rd32(m, a4 + 0xE0u);                                  /* 0x025848 move.l $e0(a4),d0 */
        r->d[0] = d0;
        if ((int32_t)d0 <= (int32_t)rd32(m, a5 + 0x13B0u)) {       /* 0x02584C..0x025850 cmp.l $13b0(a5),d0 ; ble.b $25864 */
            goto skip_hi;
        }
    }
    if ((int32_t)d0 >= 0x05F5E0FF) {                               /* 0x025852..0x025858 cmpi.l #$5f5e0ff,d0 ; blt.b $25860 */
        d0 = 0x05F5E0FFu;                                          /* 0x02585A move.l #$5f5e0ff,d0 */
        r->d[0] = d0;
    }
    wr32(m, a5 + 0x13B0u, d0);                                     /* 0x025860 move.l d0,$13b0(a5) */

skip_hi:
    r->d[0] = set_word(r->d[0], 0x1378u);                          /* 0x025864 move.w #$1378,d0 */
    r->d[2] = set_word(r->d[2], 0x00E0u);                          /* 0x025868 move.w #$e0,d2 */
    r->d[3] = set_word(r->d[3], 0x00E0u);                          /* 0x02586C move.w #$e0,d3 */
    r->d[4] = set_word(r->d[4], 0x00FFu);                          /* 0x025870 move.w #$ff,d4 */
    r->d[5] = set_word(r->d[5], 0x0340u);                          /* 0x025874 move.w #$340,d5 */
    push_long(m, r, 0x0002587Cu);                                  /* 0x025878 jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }
    d0 = rd32(m, a5 + 0x13B0u);                                    /* 0x02587C move.l $13b0(a5),d0 */
    r->d[0] = d0;
    if (d0 != rd32(m, a5 + 0x40BEu)) {                             /* 0x025880..0x025884 cmp.l $40be(a5),d0 ; beq.b $2589a */
        r->a[0] = 0x0061CEAAu;                                     /* 0x025886 lea.l $61ceaa.l,a0 */
        r->d[6] = set_word(r->d[6], 0x8900u);                      /* 0x02588C move.w #$8900,d6 */
        push_long(m, r, 0x00025894u);                              /* 0x025890 jsr $25906(pc) */
        if (sKk_025906(m, r) < 0) {
            return -1;
        }
        wr32(m, a5 + 0x40BEu, rd32(m, a5 + 0x13B0u));              /* 0x025894 move.l $13b0(a5),$40be(a5) */
    }

    r->d[3] = rd32(m, r->a[7]);                                    /* 0x02589A movem.l (a7)+,d3-d6 */
    r->d[4] = rd32(m, r->a[7] + 4u);
    r->d[5] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                                                 /* 0x02589E rts */
    return 0;
}
