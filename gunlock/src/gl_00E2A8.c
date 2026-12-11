/* ROM 0x00E2A8: compute perspective horizon/road scanline table (0xE0 lines at A5-0x5C8C) from segment list at A4 */
#include "gl_auto.h"

static void render_horizon(const f3mem_t *m, f3regs_t *r, int16_t step6, int16_t dir)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = rd32(m, r->a[5] - 0x2948u);      /* 0x00E2CC movea.l -$2948(a5),a1 */
    uint32_t a2 = r->a[5] - 0x5C8Cu;               /* 0x00E2D0 lea.l -$5c8c(a5),a2 */
    uint32_t a3 = 0x0000FB6Cu;                     /* 0x00E2D4 lea.l $fb6c(pc),a3 */
    uint16_t d6 = rd16(m, a4 + 2u);                /* 0x00E2BA move.w $2(a4),d6 */
    uint16_t d7 = rd16(m, a4 + 4u);                /* 0x00E2BE move.w $4(a4),d7 */
    uint16_t d4 = 0x0070u;                         /* 0x00E2C4 move.w #$70,d4 */
    uint16_t d5 = 0x00E0u;                         /* 0x00E2C8 move.w #$e0,d5 */
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t d1 = r->d[1];
    uint32_t d0 = r->d[0];
    uint32_t d2 = r->d[2];
    uint32_t a0 = r->a[0];
    int clamped = 0;

    a4 += 8u;                                      /* 0x00E2C2 addq.l #$8,a4 */
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    r->d[4] = set_word(r->d[4], d4);
    r->d[5] = set_word(r->d[5], d5);

    /* Phase 1: find first visible/clamped starting scanline d3 */
    for (;;) {
        int32_t num = (int32_t)rd32(m, a4);        /* 0x00E2D8 / 0x00E2F2 move.l (a4)+,d1 */
        int16_t div;
        a4 += 4u;
        d1 = (uint32_t)(num - (int32_t)a1);        /* 0x00E2DA sub.l a1,d1 */
        div = (int16_t)rd16(m, a4);                /* 0x00E2DC divs.w (a4)+,d1 */
        a4 += 2u;
        {
            int32_t snum = (int32_t)d1;
            int32_t q = snum / (int32_t)div;
            int32_t rem = snum % (int32_t)div;
            if (q < -32768 || q > 32767) {         /* 0x00E2DE bvs */
                clamped = 0;
                d6 = (uint16_t)(d6 + (uint16_t)step6); /* 0x00E304 addq/subq.w #1,d6 */
                a4 += 2u;                          /* 0x00E306 addq.l #$2,a4 */
                d7 = (uint16_t)(d7 - 1u);          /* 0x00E308 dbra d7 */
                if (d7 == 0xFFFFu) {
                    goto done;
                }
                continue;
            }
            d1 = (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
        }
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + d4)); /* 0x00E2E0 add.w d4,d1 */
        if ((uint16_t)d1 >= d5) {                  /* 0x00E2E2 cmp.w d5,d1 ; bcc */
            int16_t tmp;
            d6 = (uint16_t)(d6 + (uint16_t)step6); /* 0x00E310 addq/subq.w #1,d6 */
            tmp = (int16_t)((uint16_t)d1 - d4);    /* 0x00E312 sub.w d4,d1 */
            d1 = set_word(d1, (uint16_t)tmp);
            if (tmp < 0) {                         /* 0x00E314 bmi */
                r->d[3] = 0u;                      /* 0x00E324 moveq #$0,d3 */
                d3 = 0u;
            } else {
                d3 = 0x00DFu;                      /* 0x00E316 move.w #$df,d3 */
                r->d[3] = set_word(r->d[3], d3);
            }
            a4 += 2u;                              /* 0x00E31A / 0x00E326 addq.l #$2,a4 */
            d7 = (uint16_t)(d7 - 1u);              /* 0x00E31C / 0x00E328 dbra d7 */
            if (d7 == 0xFFFFu) {
                goto done;
            }
            clamped = 1;
            continue;
        }

        if (!clamped) {
            d3 = (uint16_t)d1;                     /* 0x00E2E6 move.w d1,d3 */
            r->d[3] = set_word(r->d[3], d3);
            a4 += 2u;                              /* 0x00E2E8 addq.l #$2,a4 */
            d7 = (uint16_t)(d7 - 1u);              /* 0x00E2EA dbra d7 */
            if (d7 == 0xFFFFu) {
                goto done;
            }
            break;
        } else {
            d6 = (uint16_t)(d6 - (uint16_t)step6); /* 0x00E300 subq/addq.w #1,d6 */
            goto phase2_have_d1;
        }
    }

    /* Phase 2: step through remaining segments */
    for (;;) {
        int32_t num = (int32_t)rd32(m, a4);        /* 0x00E34A move.l (a4)+,d1 */
        int16_t div;
        a4 += 4u;
        d1 = (uint32_t)(num - (int32_t)a1);        /* 0x00E34C sub.l a1,d1 */
        div = (int16_t)rd16(m, a4);                /* 0x00E34E divs.w (a4)+,d1 */
        a4 += 2u;
        {
            int32_t snum = (int32_t)d1;
            int32_t q = snum / (int32_t)div;
            int32_t rem = snum % (int32_t)div;
            if (q < -32768 || q > 32767) {         /* 0x00E350 bvs -> bra done */
                goto done;
            }
            d1 = (((uint32_t)(uint16_t)rem) << 16) | (uint16_t)q;
        }
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + d4)); /* 0x00E352 add.w d4,d1 */
        if ((uint16_t)d1 >= d5) {                  /* 0x00E354 cmp.w d5,d1 ; bcc */
            if ((int16_t)(uint16_t)d1 <= (int16_t)d4) { /* 0x00E330 cmp.w d4,d1 ; ble */
                d1 = 0xFFFFFFFFu;                  /* 0x00E340 moveq #$ff,d1 */
            } else {
                d1 = set_word(d1, 0x00E0u);        /* 0x00E334 move.w #$e0,d1 */
            }
            if ((uint16_t)d1 == d3) {              /* 0x00E338 / 0x00E342 cmp.w d3,d1 ; bne */
                goto done;
            }
        }

phase2_have_d1:
        if ((uint16_t)d1 == d3) {                  /* 0x00E358 cmp.w d3,d1 ; beq */
            d6 = (uint16_t)(d6 + (uint16_t)step6); /* 0x00E3B6 */
            a4 += 2u;                              /* 0x00E3B8 */
        } else if ((int16_t)(uint16_t)d1 > (int16_t)d3) { /* 0x00E35C blt */
            uint16_t w2 = rd16(m, a4);             /* 0x00E35E move.w (a4)+,d2 */
            a4 += 2u;
            d2 = set_word(d2, w2);
            if (dir > 0) {
                d0 = set_word(d0, (uint16_t)(d6 - d3)); /* 0x00E360 */
            } else {
                d0 = set_word(d0, (uint16_t)(d3 - d6)); /* 0x00E46A */
            }
            a0 = a2 + (uint32_t)((int32_t)(int16_t)d3 * 2); /* 0x00E364 lea (a2,d3.w*2),a0 */
            do {
                wr8(m, a0 + 0x388u, (uint8_t)w2);  /* 0x00E368 move.b d2,$388(a0) */
                wr16(m, a0 + 0x1C4u, rd16(m, a3 + (uint32_t)((int32_t)(int16_t)w2 * 2))); /* 0x00E36C */
                d0 = set_word(d0, (uint16_t)(d0 & 0x01FFu)); /* 0x00E372 andi.w #$1ff,d0 */
                wr16(m, a0, (uint16_t)d0);         /* 0x00E376 move.w d0,(a0)+ */
                a0 += 2u;
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 - (uint16_t)dir)); /* 0x00E378 subq/addq.w #1,d0 */
                d3 = (uint16_t)(d3 + 1u);          /* 0x00E37A addq.w #$1,d3 */
            } while (d3 != (uint16_t)d1);          /* 0x00E37C cmp.w d1,d3 ; bne */
            r->d[3] = set_word(r->d[3], d3);
            d6 = (uint16_t)(d6 + (uint16_t)step6); /* 0x00E380 */
        } else {
            uint16_t w2 = rd16(m, a4);             /* 0x00E38A move.w (a4)+,d2 */
            a4 += 2u;
            d2 = set_word(d2, w2);
            if (dir > 0) {
                d0 = set_word(d0, (uint16_t)(d6 - d3)); /* 0x00E38C */
            } else {
                d0 = set_word(d0, (uint16_t)(d3 - d6)); /* 0x00E496 */
            }
            a0 = a2 + 2u + (uint32_t)((int32_t)(int16_t)d3 * 2); /* 0x00E390 lea $2(a2,d3.w*2),a0 */
            do {
                d0 = set_word(d0, (uint16_t)(d0 & 0x01FFu)); /* 0x00E394 andi.w #$1ff,d0 */
                a0 -= 2u;                          /* 0x00E398 move.w d0,-(a0) */
                wr16(m, a0, (uint16_t)d0);
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)dir)); /* 0x00E39A addq/subq.w #1,d0 */
                wr8(m, a0 + 0x388u, (uint8_t)w2);  /* 0x00E39C move.b d2,$388(a0) */
                wr16(m, a0 + 0x1C4u, rd16(m, a3 + (uint32_t)((int32_t)(int16_t)w2 * 2))); /* 0x00E3A0 */
                d3 = (uint16_t)(d3 - 1u);          /* 0x00E3A6 subq.w #$1,d3 */
            } while (d3 != (uint16_t)d1);          /* 0x00E3A8 cmp.w d1,d3 ; bne */
            r->d[3] = set_word(r->d[3], d3);
            d6 = (uint16_t)(d6 + (uint16_t)step6); /* 0x00E3AC */
        }

        d7 = (uint16_t)(d7 - 1u);                  /* dbra d7 */
        if (d7 == 0xFFFFu) {
            break;
        }
    }

done:
    r->a[0] = a0;
    r->a[4] = a4;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[6] = set_word(r->d[6], d6);
    r->d[7] = set_word(r->d[7], d7);
}

int Gl_00E2A8(const f3mem_t *m, f3regs_t *r)
{
    int16_t flag = (int16_t)rd16(m, r->a[4]);      /* 0x00E2A8 tst.w (a4) */
    int16_t step6;
    int16_t dir;

    if (flag < 0) {                                /* 0x00E2AA..0x00E2AC */
        r->a[7] += 4u;                             /* 0x00E2B0 rts */
        return 0;
    }
    step6 = (flag == 0) ? 1 : -1;                  /* 0x00E2AA beq $e2b2 ; 0x00E2AC bpl $e4ce */
    dir = (rd8(m, r->a[5] - 0x5D51u) == 0u) ? 1 : -1; /* 0x00E2B2 / 0x00E4CE tst.b -$5d51(a5) */
    render_horizon(m, r, step6, dir);

    r->a[7] += 4u;                                 /* 0x00E3C2 / 0x00E4CC / 0x00E5DE / 0x00E6E8 rts */
    return 0;
}
