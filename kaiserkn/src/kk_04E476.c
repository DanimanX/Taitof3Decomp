/* ROM 0x04E476: initialize 16-slot stage particle task at A2, spawn a particle when A5+0x5EA2 != 0, and update/draw active slots. */
#include "kk_auto.h"

static uint32_t s_divs_w(uint32_t dividend, int16_t divisor)
{
    if (divisor == 0) { /* never: a particle slot in use always holds $100 or more here; the CPU would trap */
        return dividend;
    }
    int32_t num = (int32_t)dividend;
    int32_t q = num / (int32_t)divisor;
    if (q < -32768 || q > 32767) {
        return dividend;
    }
    int32_t rem = num % (int32_t)divisor;
    return (((uint32_t)(uint16_t)(int16_t)rem) << 16) | (uint16_t)(int16_t)q;
}

/* ROM 0x04E4E0: find a free particle slot in A2+4.. (16 x 0x18) and initialize it. */
static int helper_04E4E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a2 + 4u;                                         /* 0x04E4E2 lea.l $4(a2),a0 */
    uint16_t d0w = 0x000Fu;                                        /* 0x04E4E0 moveq #$f,d0 */
    uint32_t d0 = 0x0000000Fu;
    uint32_t d1;
    uint8_t found = 0u;

    for (;;) {
        if ((int16_t)rd16(m, a0) < 0) {                            /* 0x04E4E6..0x04E4E8 tst.w (a0) ; bmi.b $4e4f4 */
            found = 1u;
            break;
        }
        a0 += 0x18u;                                               /* 0x04E4EA lea.l $18(a0),a0 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x04E4EE dbra d0,$4e4e6 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }
    r->a[0] = a0;
    r->d[0] = set_word(d0, d0w);
    if (found == 0u) {                                             /* 0x04E4F2 */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a0, 0u);                                               /* 0x04E4F4 clr.w (a0) */
    wr16(m, a0 + 0x0Eu, 0x0F42u);                                  /* 0x04E4F6 move.w #$f42,$e(a0) */
    if ((rd8(m, a2 + 3u) & 0x02u) == 0u) {                         /* 0x04E4FC..0x04E502 btst.b #$1,$3(a2) ; bne.b $4e51e */
        /* 0x04E504..0x04E51C (not run in this copy, not counted here: validated in another file) */
        wr8(m, a0 + 0x16u, 0u);
        d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x5E9Au);
        d0w = (uint16_t)(d0 & 0x001Fu);
        if ((rd8(m, a2 + 3u) & 0x01u) != 0u) {
            d0w = (uint16_t)(d0w + 0x0060u);
        }
    } else {
        wr8(m, a0 + 0x16u, 0xFFu);                                 /* 0x04E51E st.b $16(a0) */
        d0w = (uint16_t)((uint16_t)rd8(m, a5 + 0x5E9Au) + 0x0100u);/* 0x04E522..0x04E528 */
        d0 = (uint32_t)d0w;
    }
    d0w = (uint16_t)(d0w + 0x0100u);                               /* 0x04E52C addi.w #$100,d0 */
    r->d[0] = set_word(d0, d0w);
    wr16(m, a0 + 2u, d0w);                                         /* 0x04E530 move.w d0,$2(a0) */

    d1 = s_divs_w(0x00010000u, (int16_t)d0w);                      /* 0x04E534..0x04E53A move.l #$10000,d1 ; divs.w d0,d1 */
    d1 = set_word(d1, (uint16_t)((-(int16_t)(uint16_t)d1) + 0x0100)); /* 0x04E53C..0x04E53E neg.w d1 ; addi.w #$100,d1 */
    wr8(m, a0 + 0x0Cu, (uint8_t)d1);                               /* 0x04E542 move.b d1,$c(a0) */
    wr8(m, a0 + 0x0Du, (uint8_t)d1);                               /* 0x04E546 move.b d1,$d(a0) */
    wr32(m, a0 + 8u, 0xFFFFC000u);                                 /* 0x04E54A move.l #$ffffc000,$8(a0) */
    wr32(m, a0 + 0x10u, 0u);                                       /* 0x04E552 clr.l $10(a0) */

    d0w = 0xF600u;                                                 /* 0x04E556 move.w #$f600,d0 */
    d1 = set_word(d1, rd16(m, a5 + 0x5E9Cu));                      /* 0x04E55A move.w $5e9c(a5),d1 */
    d1 = set_word(d1, (uint16_t)((d1 & 0x01FFu) - 0x0080u));       /* 0x04E55E..0x04E562 andi.w #$1ff,d1 ; subi.w #$80,d1 */
    if (rd8(m, a2 + 2u) == 0u) {                                   /* 0x04E566..0x04E56A tst.b $2(a2) ; bne.b $4e570 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04E56C neg.w d0 */
        d1 = set_word(d1, (uint16_t)(-(int16_t)(uint16_t)d1));     /* 0x04E56E neg.w d1 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a0 + 0x14u, d0w);                                      /* 0x04E570 move.w d0,$14(a0) */
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;                 /* 0x04E574 ext.l d1 */
    d1 <<= 8;                                                      /* 0x04E576 asl.l #$8,d1 */
    r->d[1] = d1;
    wr32(m, a0 + 4u, d1);                                          /* 0x04E578 move.l d1,$4(a0) */
    r->a[7] += 4u;                                                 /* 0x04E57C rts */
    return 0;
}

/* ROM 0x04E9A4/0x04E9AA: project particle slot A4 to screen coords and queue sprite via Kk_003E3C. */
static int helper_04E9A4(const f3mem_t *m, f3regs_t *r, uint16_t d4init)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d2, d3, d4;
    uint16_t d0w, d2w, d3w;

    r->d[4] = set_word(r->d[4], d4init);                           /* 0x04E9A4 / 0x04E9AA */

    d2 = rd32(m, a5 - 0x7EC4u) - 0x01700000u;                      /* 0x04E9AE..0x04E9B2 */
    d2 = (uint32_t)(-((int32_t)d2 >> 8));                          /* 0x04E9B8..0x04E9BA asr.l #$8,d2 ; neg.l d2 */
    d2 -= rd32(m, a4 + 4u);                                        /* 0x04E9BC sub.l $4(a4),d2 */
    d2 = s_divs_w(d2, (int16_t)rd16(m, a4 + 2u));                  /* 0x04E9C0 divs.w $2(a4),d2 */
    d2w = (uint16_t)((uint16_t)d2 + 0x00A0u);                      /* 0x04E9C4 addi.w #$a0,d2 */
    r->d[2] = set_word(d2, d2w);
    d0w = (uint16_t)(d2w + rd16(m, a5 - 0x7EC4u) + 0x0080u);       /* 0x04E9C8..0x04E9CE */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0520u) {                                           /* 0x04E9D2..0x04E9D6 cmpi.w #$520,d0 ; bhi.b $4ea30 */
        /* 0x04EA30..0x04EA34 (not run in this copy, not counted here: validated in another file) */
        wr16(m, a4, 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d3 = rd32(m, a5 - 0x7ECCu) - 0x00080000u;                      /* 0x04E9D8..0x04E9DC */
    d3 = (uint32_t)(-((int32_t)d3 >> 8));                          /* 0x04E9E2..0x04E9E4 asr.l #$8,d3 ; neg.l d3 */
    d3 += rd32(m, a4 + 8u);                                        /* 0x04E9E6 add.l $8(a4),d3 */
    d3 = s_divs_w(d3, (int16_t)rd16(m, a4 + 2u));                  /* 0x04E9EA divs.w $2(a4),d3 */
    d3w = (uint16_t)((uint16_t)d3 + 0x0080u);                      /* 0x04E9EE addi.w #$80,d3 */
    r->d[3] = set_word(d3, d3w);
    d0w = (uint16_t)(d3w + rd16(m, a5 - 0x7ECCu) + 0x0040u);       /* 0x04E9F2..0x04E9F8 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0190u) {                                           /* 0x04E9FC..0x04EA00 cmpi.w #$190,d0 ; bhi.b $4ea30 */
        /* 0x04EA30..0x04EA34 (not run in this copy, not counted here: validated in another file) */
        wr16(m, a4, 0xFFFFu);
        r->a[7] += 4u;
        return 0;
    }

    d0w = (uint16_t)(d2w + 0x0020u);                               /* 0x04EA02..0x04EA04 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0180u) {                                           /* 0x04EA08..0x04EA0C cmpi.w #$180,d0 ; bhi.b $4ea34 */
        /* 0x04EA34 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }
    d0w = (uint16_t)(d3w + 0x0030u);                               /* 0x04EA0E..0x04EA10 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x0160u) {                                           /* 0x04EA14..0x04EA18 cmpi.w #$160,d0 ; bhi.b $4ea34 */
        /* 0x04EA34 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
        return 0;
    }

    d4 = (r->d[4] >> 16) | (r->d[4] << 16);                        /* 0x04EA1A swap d4 */
    d4 = set_word(d4, rd16(m, a4 + 0x0Cu));                        /* 0x04EA1C move.w $c(a4),d4 */
    d4 = (d4 >> 16) | (d4 << 16);                                  /* 0x04EA20 swap d4 */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 - rd16(m, a4 + 2u)));/* 0x04EA22 sub.w $2(a4),d4 */
    r->d[4] = d4;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Eu));              /* 0x04EA26 move.w $e(a4),d0 */
    return Kk_003E3C(m, r);                                        /* 0x04EA2A jmp $3e3c.l */
}

int Kk_04E476(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a4;
    uint16_t d7w;

    wr16(m, a2 - 4u, 0x0184u);                                     /* 0x04E476 move.w #$184,-$4(a2) */
    wr16(m, a2, 0u);                                               /* 0x04E47C clr.w (a2) */
    wr8(m, a2 + 2u, 0u);                                           /* 0x04E47E sf.b $2(a2) */
    wr8(m, a2 + 3u, 0u);                                           /* 0x04E482 sf.b $3(a2) */

    d7w = 0x000Fu;                                                 /* 0x04E486 moveq #$f,d7 */
    r->d[0] = 0xFFFFFFFFu;                                         /* 0x04E488 moveq #$ff,d0 */
    a4 = a2 + 4u;                                                  /* 0x04E48A lea.l $4(a2),a4 */
    do {
        wr16(m, a4, 0xFFFFu);                                      /* 0x04E48E move.w d0,(a4) */
        a4 += 0x18u;                                               /* 0x04E490 lea.l $18(a4),a4 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x04E494 dbra d7,$4e48e */
    } while (d7w != 0xFFFFu);
    r->d[7] = 0x0000FFFFu;
    r->a[4] = a4;

    wr32(m, a2 - 0x0Cu, 0x0004E4A0u);                              /* 0x04E498 move.l #$4e4a0,-$c(a2) */

    /* 0x04E4A0 fallthrough */
    if (rd8(m, a5 + 0x5EA2u) != 0u) {                              /* 0x04E4A0..0x04E4A4 tst.b $5ea2(a5) ; bne.b $4e4aa */
        for (;;) {
            uint16_t d0w, timer;
            int8_t cnt;

            wr8(m, a2 + 3u, 0x0Fu);                                /* 0x04E4AA move.b #$f,$3(a2) */
            wr8(m, a2 + 2u, (rd16(m, a5 - 0x7EC4u) >= 0x0170u) ? 0xFFu : 0x00u); /* 0x04E4B0..0x04E4B6 cmpi.w #$170,-$7ec4(a5) ; scc.b $2(a2) */
            push_long(m, r, 0x0004E4BEu);                          /* 0x04E4BA jsr $4e4e0(pc) */
            helper_04E4E0(m, r);

            d0w = (uint16_t)((rd16(m, a5 + 0x5E9Bu) & 0x0007u) + 3u); /* 0x04E4BE..0x04E4C6 */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2, d0w);                                      /* 0x04E4C8 move.w d0,(a2) */
            wr32(m, a2 - 0x0Cu, 0x0004E4D2u);                      /* 0x04E4CA move.l #$4e4d2,-$c(a2) */

            timer = (uint16_t)(rd16(m, a2) - 1u);                  /* 0x04E4D2 subq.w #$1,(a2) */
            wr16(m, a2, timer);
            if ((int16_t)timer >= 0) {                             /* 0x04E4D4 bpl.w $4e57e */
                break;
            }
            /* 0x04E4D8..0x04E4DC (not run in this copy, not counted here: validated in another file) */
            cnt = (int8_t)(rd8(m, a2 + 3u) - 1u);
            wr8(m, a2 + 3u, (uint8_t)cnt);
            if (cnt < 0) {
                break;
            }
        }
    }

    /* 0x04E57E */
    d7w = 0x000Fu;                                                 /* 0x04E57E moveq #$f,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    a4 = a2 + 4u;                                                  /* 0x04E580 lea.l $4(a2),a4 */
    r->a[4] = a4;

    do {
        if ((int16_t)rd16(m, a4) >= 0) {                           /* 0x04E584..0x04E586 tst.w (a4) ; bmi.w $4e600 */
            uint16_t d5w;

            if ((rd8(m, a5 + 0x13A9u) & 0x01u) == 0u) {            /* 0x04E58A..0x04E590 btst.b #$0,$13a9(a5) ; bne.b $4e5da */
                int16_t target_vx = (int16_t)rd16(m, a4 + 0x14u);  /* 0x04E592 move.w $14(a4),d0 */
                int16_t vx = (int16_t)rd16(m, a4 + 0x10u);         /* 0x04E596 move.w $10(a4),d1 */
                int16_t target_vy;
                int16_t vy;
                uint16_t d0w;

                d0w = (uint16_t)(target_vx - vx);                  /* 0x04E59A sub.w d1,d0 */
                d0w = (uint16_t)((int16_t)d0w >> 7);               /* 0x04E59C asr.w #$7,d0 */
                vx = (int16_t)(vx + (int16_t)d0w);                 /* 0x04E59E add.w d0,d1 */
                wr16(m, a4 + 0x10u, (uint16_t)vx);                 /* 0x04E5A0 move.w d1,$10(a4) */
                wr32(m, a4 + 4u, rd32(m, a4 + 4u) + (uint32_t)(int32_t)vx); /* 0x04E5A4..0x04E5A6 ext.l d1 ; add.l d1,$4(a4) */

                target_vy = 0x0500;                                /* 0x04E5AA move.w #$500,d0 */
                vy = (int16_t)rd16(m, a4 + 0x12u);                 /* 0x04E5AE move.w $12(a4),d1 */
                d0w = (uint16_t)(target_vy - vy);                  /* 0x04E5B2 sub.w d1,d0 */
                d0w = (uint16_t)((int16_t)d0w >> 8);               /* 0x04E5B4 asr.w #$8,d0 */
                vy = (int16_t)(vy + (int16_t)d0w);                 /* 0x04E5B6 add.w d0,d1 */
                r->d[1] = (uint32_t)(int32_t)vy;
                wr16(m, a4 + 0x12u, (uint16_t)vy);                 /* 0x04E5B8 move.w d1,$12(a4) */
                wr32(m, a4 + 8u, rd32(m, a4 + 8u) + (uint32_t)(int32_t)vy); /* 0x04E5BC..0x04E5BE ext.l d1 ; add.l d1,$8(a4) */

                d0w = (uint16_t)((rd16(m, a4) + 0x0033u) & 0x03FFu); /* 0x04E5C2..0x04E5C8 */
                wr16(m, a4, d0w);                                  /* 0x04E5CC move.w d0,(a4) */
                d0w >>= 8;                                         /* 0x04E5CE lsr.w #$8,d0 */
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a4 + 0x0Eu, rd16(m, 0x0004E60Au + (uint32_t)d0w * 2u)); /* 0x04E5D0 move.w $4e60a(pc,d0.w*2),$e(a4) */
            }

            d5w = ((int16_t)rd16(m, a4 + 0x14u) >= 0) ? 0x03B2u : 0x02B2u; /* 0x04E5DA..0x04E5E4 */
            if (rd8(m, a4 + 0x16u) != 0u) {                       /* 0x04E5E8..0x04E5EC tst.b $16(a4) ; beq.b $4e5fc */
                d5w = (d5w & 0xFF00u) | 0x00F0u;                   /* 0x04E5EE move.b #$f0,d5 */
                r->d[5] = set_word(r->d[5], d5w);
                push_long(m, r, 0x0004E600u);                      /* 0x04E5F2 pea.l $4e600.l */
                if (helper_04E9A4(m, r, 0xFFF0u) < 0) {            /* 0x04E5F8 bra.w $4e9aa */
                    return -1;
                }
            } else {
                /* 0x04E5FC (not run in this copy, not counted here: validated in another file) */
                r->d[5] = set_word(r->d[5], d5w);
                push_long(m, r, 0x0004E600u);
                if (helper_04E9A4(m, r, 0x00F0u) < 0) {
                    return -1;
                }
            }
        }
        a4 += 0x18u;                                               /* 0x04E600 lea.l $18(a4),a4 */
        r->a[4] = a4;
        d7w = (uint16_t)(d7w - 1u);                                /* 0x04E604 dbra d7,$4e584 */
        r->d[7] = set_word(r->d[7], d7w);
    } while (d7w != 0xFFFFu);

    r->a[7] += 4u;                                                 /* 0x04E608 rts */
    return 0;
}
