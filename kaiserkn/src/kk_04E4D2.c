/* ROM 0x04E4D2: countdown timer that spawns particles via 0x04E4E0 (and resets to 0x04E4A0 when burst ends), then updates and projects all 16 particles at A2+4 via 0x04E9A4/0x04E9AA -> 0x003E3C. */
#include "kk_auto.h"

static uint32_t do_divs_w(uint32_t d, int16_t s)
{
    int32_t n = (int32_t)d;
    int32_t div = (int32_t)s;
    if (div == 0) {
        return d;
    }
    int32_t q = n / div;
    if (q < -32768 || q > 32767) {
        return d;
    }
    int32_t rem = n % div;
    return (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
}

/* ROM 0x04E9AA / 0x04E9A4: project particle A4 to screen coords and tail-call 0x003E3C (d4_init = 0xFFF0 for 0x04E9AA, 0x00F0 for 0x04E9A4). */
static int sKk_04E9AA_common(const f3mem_t *m, f3regs_t *r, uint16_t d4_init)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d2;
    uint32_t d3;
    uint32_t d4 = (r->d[4] & 0xFFFF0000u) | d4_init;               /* 0x04E9AA / 0x04E9A4 */

    d2 = rd32(m, a5 - 0x7EC4u);                                    /* 0x04E9AE */
    d2 = d2 - 0x01700000u;                                         /* 0x04E9B2 */
    d2 = (uint32_t)((int32_t)d2 >> 8);                             /* 0x04E9B8 */
    d2 = 0u - d2;                                                  /* 0x04E9BA */
    d2 = d2 - rd32(m, a4 + 4u);                                    /* 0x04E9BC */
    d2 = do_divs_w(d2, (int16_t)rd16(m, a4 + 2u));                 /* 0x04E9C0 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(d2 + 0x00A0u);            /* 0x04E9C4 */

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d2;                        /* 0x04E9C8 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a5 - 0x7EC4u)); /* 0x04E9CA */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0080u);            /* 0x04E9CE */
    if ((uint16_t)d0 > 0x0520u) {                                  /* 0x04E9D2..0x04E9D6 */
        wr16(m, a4, 0xFFFFu);                                      /* 0x04EA30 */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[4] = d4;
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d3 = rd32(m, a5 - 0x7ECCu);                                    /* 0x04E9D8 */
    d3 = d3 - 0x00080000u;                                         /* 0x04E9DC */
    d3 = (uint32_t)((int32_t)d3 >> 8);                             /* 0x04E9E2 */
    d3 = 0u - d3;                                                  /* 0x04E9E4 */
    d3 = d3 + rd32(m, a4 + 8u);                                    /* 0x04E9E6 */
    d3 = do_divs_w(d3, (int16_t)rd16(m, a4 + 2u));                 /* 0x04E9EA */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(d3 + 0x0080u);            /* 0x04E9EE */

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d3;                        /* 0x04E9F2 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + rd16(m, a5 - 0x7ECCu)); /* 0x04E9F4 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0040u);            /* 0x04E9F8 */
    if ((uint16_t)d0 > 0x0190u) {                                  /* 0x04E9FC..0x04EA00 */
        wr16(m, a4, 0xFFFFu);                                      /* 0x04EA30 */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d2;                        /* 0x04EA02 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0020u);            /* 0x04EA04 */
    if ((uint16_t)d0 > 0x0180u) {                                  /* 0x04EA08..0x04EA0C */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d3;                        /* 0x04EA0E */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0030u);            /* 0x04EA10 */
    if ((uint16_t)d0 > 0x0160u) {                                  /* 0x04EA14..0x04EA18 */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[7] += 4u;                                             /* 0x04EA34 rts */
        return 0;
    }

    d4 = (d4 << 16) | (d4 >> 16);                                  /* 0x04EA1A */
    d4 = (d4 & 0xFFFF0000u) | rd16(m, a4 + 0x0Cu);                 /* 0x04EA1C */
    d4 = (d4 << 16) | (d4 >> 16);                                  /* 0x04EA20 */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(d4 - rd16(m, a4 + 2u));   /* 0x04EA22 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x0Eu);                 /* 0x04EA26 */

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    return Kk_003E3C(m, r);                                        /* 0x04EA2A jmp $3e3c.l */
}

/* ROM 0x04E4E0: find first negative-word particle slot in A2+4 (16 x 0x18) and initialize it (inlined here because kaiserkn/src/kk_04E4E0.c leaves D0.hi stale on the bit-1 path). */
static int sKk_04E4E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a2 + 4u;                                         /* 0x04E4E2 lea.l $4(a2),a0 */
    uint32_t d0 = 0x0000000Fu;                                     /* 0x04E4E0 moveq #$f,d0 */
    uint32_t d1 = r->d[1];
    int i;

    for (i = 15; ; i--) {                                          /* 0x04E4E0 moveq #$f,d0 */
        if ((int16_t)rd16(m, a0) < 0) {                            /* 0x04E4E6..0x04E4E8 tst.w (a0) ; bmi.b $4e4f4 */
            break;
        }
        a0 += 0x18u;                                               /* 0x04E4EA lea.l $18(a0),a0 */
        if (i == 0) {                                              /* 0x04E4EE dbra d0,$4e4e6 */
            r->a[7] += 4u;                                         /* 0x04E4F2 rts */
            return 0;
        }
    }

    wr16(m, a0, 0u);                                               /* 0x04E4F4 clr.w (a0) */
    wr16(m, a0 + 0x0Eu, 0x0F42u);                                  /* 0x04E4F6 move.w #$f42,$e(a0) */
    if ((rd8(m, a2 + 3u) & 0x02u) != 0u) {                         /* 0x04E4FC..0x04E502 btst.b #$1,$3(a2) ; bne.b $4e51e */
        wr8(m, a0 + 0x16u, 0xFFu);                                 /* 0x04E51E st.b $16(a0) */
        d0 = (uint32_t)rd8(m, a5 + 0x5E9Au);                       /* 0x04E522..0x04E524 moveq #0,d0 ; move.b $5e9a(a5),d0 */
        d0 = (uint16_t)(d0 + 0x0100u);                             /* 0x04E528 addi.w #$100,d0 */
    } else {
        wr8(m, a0 + 0x16u, 0u);                                    /* 0x04E504 sf.b $16(a0) */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rd8(m, a5 + 0x5E9Au) & 0x1Fu); /* 0x04E508..0x04E50C */
        if ((rd8(m, a2 + 3u) & 0x01u) != 0u) {                     /* 0x04E510..0x04E516 btst.b #$0,$3(a2) ; beq.b $4e52c */
            d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0060u);    /* 0x04E518 addi.w #$60,d0 */
        }
    }
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0100u);            /* 0x04E52C addi.w #$100,d0 */
    wr16(m, a0 + 0x02u, (uint16_t)d0);                             /* 0x04E530 move.w d0,$2(a0) */

    d1 = do_divs_w(0x00010000u, (int16_t)d0);                      /* 0x04E534..0x04E53A move.l #$10000,d1 ; divs.w d0,d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d1);       /* 0x04E53C neg.w d1 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 + 0x0100u);            /* 0x04E53E addi.w #$100,d1 */
    wr8(m, a0 + 0x0Cu, (uint8_t)d1);                               /* 0x04E542 move.b d1,$c(a0) */
    wr8(m, a0 + 0x0Du, (uint8_t)d1);                               /* 0x04E546 move.b d1,$d(a0) */
    wr32(m, a0 + 0x08u, 0xFFFFC000u);                              /* 0x04E54A move.l #$ffffc000,$8(a0) */
    wr32(m, a0 + 0x10u, 0u);                                       /* 0x04E552 clr.l $10(a0) */

    d0 = (d0 & 0xFFFF0000u) | 0xF600u;                             /* 0x04E556 move.w #$f600,d0 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((rd16(m, a5 + 0x5E9Cu) & 0x01FFu) - 0x0080u); /* 0x04E55A..0x04E562 */
    if (rd8(m, a2 + 2u) == 0u) {                                   /* 0x04E566..0x04E56A tst.b $2(a2) ; bne.b $4e570 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d0);   /* 0x04E56C neg.w d0 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)d1);   /* 0x04E56E neg.w d1 */
    }
    wr16(m, a0 + 0x14u, (uint16_t)d0);                             /* 0x04E570 move.w d0,$14(a0) */
    d1 = ((uint32_t)(int32_t)(int16_t)d1) << 8;                    /* 0x04E574..0x04E576 ext.l d1 ; asl.l #$8,d1 */
    wr32(m, a0 + 0x04u, d1);                                       /* 0x04E578 move.l d1,$4(a0) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x04E57C rts */
    return 0;
}

int Kk_04E4D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    for (;;) {
        uint16_t timer = (uint16_t)(rd16(m, a2) - 1u);             /* 0x04E4D2 subq.w #$1,(a2) */
        wr16(m, a2, timer);
        if ((int16_t)timer >= 0) {                                 /* 0x04E4D4 bpl.w $4e57e */
            break;
        }
        int do_spawn = 1;
        uint8_t count = (uint8_t)(rd8(m, a2 + 3u) - 1u);           /* 0x04E4D8 subq.b #$1,$3(a2) */
        wr8(m, a2 + 3u, count);
        if ((int8_t)count < 0) {                                   /* 0x04E4DC bpl.b $4e4ba */
            wr32(m, a2 - 0x0Cu, 0x0004E4A0u);                      /* 0x04E498 (no capture reaches it yet, not counted) */
            if (rd8(m, a5 + 0x5EA2u) == 0u) {                      /* 0x04E4A0..0x04E4A6 */
                do_spawn = 0;
            } else {
                wr8(m, a2 + 3u, 0x0Fu);                            /* 0x04E4AA move.b #$f,$3(a2) */
                wr8(m, a2 + 2u, (rd16(m, a5 - 0x7EC4u) >= 0x0170u) ? 0xFFu : 0x00u); /* 0x04E4B0..0x04E4B6 */
            }
        }
        if (do_spawn) {
            uint16_t d0w;
            push_long(m, r, 0x0004E4BEu);                          /* 0x04E4BA jsr $4e4e0(pc) */
            if (sKk_04E4E0(m, r) < 0) {
                return -1;
            }
            d0w = (uint16_t)((rd16(m, a5 + 0x5E9Bu) & 7u) + 3u);   /* 0x04E4BE..0x04E4C6 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            wr16(m, a2, d0w);                                      /* 0x04E4C8 move.w d0,(a2) */
            wr32(m, a2 - 0x0Cu, 0x0004E4D2u);                      /* 0x04E4CA move.l #$4e4d2,-$c(a2) */
            continue;                                              /* falls through to 0x04E4D2 */
        }
        break;
    }

    /* 0x04E57E */
    r->d[7] = 0x0000000Fu;                                         /* 0x04E57E moveq #$f,d7 */
    r->a[4] = a2 + 4u;                                             /* 0x04E580 lea.l $4(a2),a4 */
    for (;;) {
        uint32_t a4 = r->a[4];
        if ((int16_t)rd16(m, a4) >= 0) {                           /* 0x04E584..0x04E586 tst.w (a4) ; bmi.w $4e600 */
            uint32_t d5;
            if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {               /* 0x04E58A..0x04E590 btst.b #0,$13a9(a5) ; bne.b $4e5da */
                int16_t d0s = (int16_t)rd16(m, a4 + 0x14u);        /* 0x04E592 move.w $14(a4),d0 */
                int16_t d1s = (int16_t)rd16(m, a4 + 0x10u);        /* 0x04E596 move.w $10(a4),d1 */
                d0s = (int16_t)(d0s - d1s);                        /* 0x04E59A sub.w d1,d0 */
                d0s = (int16_t)(d0s >> 7);                         /* 0x04E59C asr.w #$7,d0 */
                d1s = (int16_t)(d1s + d0s);                        /* 0x04E59E add.w d0,d1 */
                wr16(m, a4 + 0x10u, (uint16_t)d1s);                /* 0x04E5A0 move.w d1,$10(a4) */
                wr32(m, a4 + 4u, rd32(m, a4 + 4u) + (uint32_t)(int32_t)d1s); /* 0x04E5A4..0x04E5A6 */

                d0s = 0x0500;                                      /* 0x04E5AA move.w #$500,d0 */
                d1s = (int16_t)rd16(m, a4 + 0x12u);                /* 0x04E5AE move.w $12(a4),d1 */
                d0s = (int16_t)(d0s - d1s);                        /* 0x04E5B2 sub.w d1,d0 */
                d0s = (int16_t)(d0s >> 8);                         /* 0x04E5B4 asr.w #$8,d0 */
                d1s = (int16_t)(d1s + d0s);                        /* 0x04E5B6 add.w d0,d1 */
                wr16(m, a4 + 0x12u, (uint16_t)d1s);                /* 0x04E5B8 move.w d1,$12(a4) */
                wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)(int32_t)d1s); /* 0x04E5BC..0x04E5BE */

                uint16_t d0w = (uint16_t)((rd16(m, a4) + 0x0033u) & 0x03FFu); /* 0x04E5C2..0x04E5C8 */
                wr16(m, a4, d0w);                                  /* 0x04E5CC move.w d0,(a4) */
                d0w >>= 8;                                         /* 0x04E5CE lsr.w #$8,d0 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
                r->d[1] = (uint32_t)(int32_t)d1s;
                wr16(m, a4 + 0x0Eu, rd16(m, 0x0004E60Au + (uint32_t)d0w * 2u)); /* 0x04E5D0 */
            }

            d5 = (r->d[5] & 0xFFFF0000u) | 0x03B2u;                /* 0x04E5DA move.w #$3b2,d5 */
            if ((int16_t)rd16(m, a4 + 0x14u) < 0) {                /* 0x04E5DE..0x04E5E2 tst.w $14(a4) ; bpl.b $4e5e8 */
                d5 = (d5 & 0xFFFF0000u) | 0x02B2u;                 /* 0x04E5E4 move.w #$2b2,d5 */
            }
            if (rd8(m, a4 + 0x16u) != 0u) {                        /* 0x04E5E8..0x04E5EC tst.b $16(a4) ; beq.b $4e5fc */
                d5 = (d5 & 0xFFFFFF00u) | 0x00F0u;                 /* 0x04E5EE move.b #$f0,d5 */
                r->d[5] = d5;
                push_long(m, r, 0x0004E600u);                      /* 0x04E5F2 pea.l $4e600.l */
                if (sKk_04E9AA_common(m, r, 0xFFF0u) < 0) {        /* 0x04E5F8 bra.w $4e9aa */
                    return -1;
                }
            } else {
                r->d[5] = d5;
                push_long(m, r, 0x0004E600u);                      /* 0x04E5FC jsr $4e9a4(pc) */
                if (sKk_04E9AA_common(m, r, 0x00F0u) < 0) {
                    return -1;
                }
            }
        }

        /* 0x04E600 */
        r->a[4] += 0x18u;                                          /* 0x04E600 lea.l $18(a4),a4 */
        uint16_t d7w = (uint16_t)((r->d[7] & 0xFFFFu) - 1u);       /* 0x04E604 dbra d7,$4e584 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                                 /* 0x04E608 rts */
    return 0;
}
