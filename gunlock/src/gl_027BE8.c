/* ROM 0x027BE8: tick up to 16 particle/impact slots at A4 (stride 0x10) and draw sprites via 0x032542 */
#include "gl_auto.h"

/* ROM 0x032542: decode sprite frame at A1 + table[D6] and append F3 sprites at -(A0) */
static int sub_032542(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a4;
    int16_t d6w = (int16_t)(uint16_t)r->d[6];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d5w = (uint16_t)r->d[5];
    uint16_t d0w, d1_hi, d1_lo;
    uint32_t d1, d6, d0;
    int8_t pat_h;

    a1 += (uint32_t)(int32_t)(int16_t)rd16(m, 0x00034F50u + (int32_t)d6w * 2); /* 0x032542 */
    r->a[1] = a1;

    d1_hi = (uint16_t)(((int16_t)(int8_t)rd8(m, a1++) << 3) + (int16_t)d3w); /* 0x03254A..0x032550 */
    d1_lo = (uint16_t)(((int16_t)(int8_t)rd8(m, a1++) << 3) + (int16_t)d2w); /* 0x032554..0x03255A */
    r->a[1] = a1;
    d1 = (((uint32_t)d1_hi << 16) | d1_lo) & 0x0FFF0FFFu; /* 0x032552, 0x03255C */
    r->d[1] = d1;

    d6 = rd32(m, a1);                              /* 0x032562 move.l (a1),d6 */
    d0 = d6;                                       /* 0x032564 move.l d6,d0 */
    d6 &= 0x00FFFFFFu;                             /* 0x032566 andi.l #$ffffff,d6 */
    r->d[6] = d6;
    a4 = d6;                                       /* 0x03256C movea.l d6,a4 */
    r->a[4] = a4;
    d0 = ((d0 << 4) | (d0 >> 28)) & 0x000Cu;       /* 0x03256E..0x032570 rol.l #$4,d0 ; andi.w #$c,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)d0;
    r->d[4] = 0u;                                  /* 0x032574 moveq #$0,d4 */

    if (d0 != 0u) {                                /* 0x032576 (other flip modes: no capture reaches it yet, not counted) */
        return -1;
    }

    pat_h = (int8_t)rd8(m, a4++);                  /* 0x032758 move.b (a4)+,d6 */
    r->a[4] = a4;
    d6w = (int16_t)pat_h;
    r->d[6] = set_word(r->d[6], (uint16_t)d6w);
    if (pat_h < 0) {                               /* 0x03275A bmi.w $32854 */
        uint16_t cnt = (uint16_t)rd8(m, a4);       /* 0x032854..0x032856 moveq #0,d0 ; move.b (a4),d0 */
        int16_t chk = (int16_t)(-(int16_t)(cnt << 3) + (int16_t)a0 - (int16_t)rd16(m, a5 + 0x6206u));
        r->d[0] = (uint32_t)(uint16_t)chk;
        if (chk < 0) {                             /* 0x032862 (no capture reaches it yet, not counted) */
            r->a[7] += 4u;
            return 0;
        }
        d5w &= 0x00FFu;                            /* 0x032866 andi.w #$ff,d5 */
        r->d[5] = set_word(r->d[5], d5w);
        d6w &= 0x007Fu;                            /* 0x03286A andi.w #$7f,d6 */
        r->d[6] = set_word(r->d[6], (uint16_t)d6w);
        if (d6w == 0) {                            /* 0x03286E beq.b $328e2 */
            a0 -= 8u;                              /* 0x0328E2 subq.l #$8,a0 */
            wr16(m, a0, d5w);                      /* 0x0328E4 move.w d5,(a0) */
            a0 -= 4u;                              /* 0x0328E6 move.l d1,-(a0) */
            wr32(m, a0, d1);
            a0 -= 2u;                              /* 0x0328E8 move.w d4,-(a0) */
            wr16(m, a0, (uint16_t)r->d[4]);
            a0 -= 2u;                              /* 0x0328EA move.w $1(a4),-(a0) */
            wr16(m, a0, rd16(m, a4 + 1u));
            r->a[0] = a0;
            r->a[7] += 4u;                         /* 0x0328EE rts */
            return 0;
        }
        r->d[7] = (uint32_t)rd8(m, a4++);          /* 0x032870..0x032872 */
        a4 += r->d[7];                             /* 0x032874 adda.w d7,a4 */
        r->a[4] = a4;
        if (d6w == 6) {                            /* 0x032876 -> 0x0330CA */
            a0 -= 8u;
            wr16(m, a0, 0x7400u);
            a0 -= 8u;
            a4 -= 2u;
            wr16(m, a0, rd16(m, a4));
            a0 -= 8u;
            wr16(m, a0, 0xCC00u);
            a0 -= 8u;
            a4 -= 2u;
            wr16(m, a0, rd16(m, a4));
            a0 -= 8u;
            wr16(m, a0, 0x7C00u);
            a0 -= 8u;
            a4 -= 2u;
            wr16(m, a0, rd16(m, a4));
            a0 -= 8u;
            d5w |= 0x0800u;
            r->d[5] = set_word(r->d[5], d5w);
            wr16(m, a0, d5w);
            a0 -= 4u;
            wr32(m, a0, d1);
            a0 -= 2u;
            wr16(m, a0, (uint16_t)r->d[4]);
            a4 -= 2u;
            a0 -= 2u;
            wr16(m, a0, rd16(m, a4));
            r->a[0] = a0;
            r->a[4] = a4;
            r->a[7] += 4u;
            return 0;
        }
        return -1;                                 /* (no capture reaches other 03287E cases yet, not counted) */
    }
    if (pat_h == 0) {                              /* 0x03275E (no capture reaches it yet, not counted) */
        return -1;
    }

    /* pat_h > 0: 0x032762 */
    {
        uint8_t pat_w = rd8(m, a4++);
        int16_t chk;
        uint16_t d7w = (uint16_t)pat_w;

        r->d[7] = set_word(r->d[7], d7w);
        if (pat_w == 0u) {                         /* 0x032764 (no capture reaches it yet, not counted) */
            return -1;
        }
        d0w = rd16(m, a4);                         /* 0x032766 move.w (a4),d0 */
        chk = (int16_t)(-(int16_t)(d0w << 3) + (int16_t)a0 - (int16_t)rd16(m, a5 + 0x6206u));
        r->d[0] = set_word(r->d[0], (uint16_t)chk);
        if (chk < 0) {                             /* 0x032772 (no capture reaches it yet, not counted) */
            r->a[4] = a4;
            r->a[7] += 4u;
            return 0;
        }
        a4 += (uint32_t)(int32_t)(int16_t)rd16(m, a4) + 2u; /* 0x032776 adda.w (a4)+,a4 */
        d5w &= 0x00FFu;                            /* 0x032778 andi.w #$ff,d5 */
        a0 -= 8u;
        wr16(m, a0, 0x7400u);                      /* 0x03277E */
        a0 -= 8u;
        a4 -= 2u;
        wr16(m, a0, rd16(m, a4));                  /* 0x032784 */

        d6w &= 0x00FFu;
        d7w = (uint16_t)(d7w - 1u);                /* 0x03278E subq.w #$1,d7 */
        d0w = (uint16_t)(d7w - 1u);                /* 0x032790..0x032792 */
        if ((int16_t)d0w < 0) {
            goto outer_next;
        }
        goto inner_loop;

    outer_loop:
        d0w = d7w;                                 /* 0x032798 */
        a0 -= 8u;
        wr16(m, a0, 0xCC00u);
        a0 -= 8u;
        a4 -= 2u;
        wr16(m, a0, rd16(m, a4));

    inner_loop:
        a0 -= 8u;                                  /* 0x0327A4 */
        wr16(m, a0, 0x7C00u);
        a0 -= 8u;
        a4 -= 2u;
        wr16(m, a0, rd16(m, a4));
        d0w--;                                     /* 0x0327AE dbra d0,$327a4 */
        if (d0w != 0xFFFFu) {
            goto inner_loop;
        }

    outer_next:
        d6w--;                                     /* 0x032796/0x0327B2 dbra d6,$32798 */
        if (d6w != -1) {
            goto outer_loop;
        }

        a0 -= 8u;                                  /* 0x0327B6 */
        d5w |= 0x0800u;                            /* 0x0327B8 */
        wr16(m, a0, d5w);
        a0 -= 4u;
        wr32(m, a0, d1);
        a0 -= 2u;
        wr16(m, a0, (uint16_t)r->d[4]);
        a4 -= 2u;
        a0 -= 2u;
        wr16(m, a0, rd16(m, a4));
        r->a[0] = a0;
        r->a[4] = a4;
        r->d[0] = set_word(r->d[0], d0w);
        r->d[5] = set_word(r->d[5], d5w);
        r->d[6] = set_word(r->d[6], (uint16_t)d6w);
        r->d[7] = set_word(r->d[7], d7w);
        r->a[7] += 4u;
        return 0;
    }
}

int Gl_027BE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[4];                         /* 0x027BE8 lea.l (a4),a3 */

    r->a[3] = a3;
    r->d[5] = set_word(r->d[5], 0x0010u);          /* 0x027BEA move.w #$10,d5 */
    push_word(m, r, 0x000Fu);                      /* 0x027BEE move.w #$f,-(a7) */

    for (;;) {
        int16_t d6w = (int16_t)rd16(m, a3);        /* 0x027BF2 move.w (a3),d6 */
        r->d[6] = set_word(r->d[6], (uint16_t)d6w);
        if (d6w >= 0) {                            /* 0x027BF4 bpl.b $27c02 */
            d6w--;                                 /* 0x027C02 subq.w #$1,d6 */
            r->d[6] = set_word(r->d[6], (uint16_t)d6w);
            wr16(m, a3, (uint16_t)d6w);            /* 0x027C04 move.w d6,(a3) */
            if (d6w >= 0) {                        /* 0x027C06 bpl.b $27c14 */
                int32_t d3, d2;
                if (rd32(m, a3 + 0x0Cu) >= 0x000C0440u) { /* 0x027C14..0x027C1C */
                    d3 = (int32_t)(rd32(m, a3 + 8u) + 0x00000200u); /* 0x027C1E..0x027C22 */
                } else {
                    d3 = (int32_t)(rd32(m, a3 + 8u) + rd32(m, a5 - 0x30C0u)); /* 0x027C30..0x027C34 */
                }
                wr32(m, a3 + 8u, (uint32_t)d3);    /* 0x027C28 / 0x027C38 */
                d3 >>= 8;                          /* 0x027C2C / 0x027C3C */
                r->d[3] = (uint32_t)d3;

                d2 = (int32_t)(rd32(m, a3 + 4u) - rd32(m, a5 - 0x2968u)) >> 8; /* 0x027C3E..0x027C46 */
                r->d[2] = (uint32_t)d2;
                r->a[1] = rd32(m, a3 + 0x0Cu);     /* 0x027C48 movea.l $c(a3),a1 */

                d6w = (int16_t)rd16(m, 0x00027C68u + (int32_t)d6w * 2); /* 0x027C4C */
                d6w = (int16_t)(d6w + (int16_t)rd16(m, a3 + 2u)); /* 0x027C52 add.w $2(a3),d6 */
                r->d[6] = set_word(r->d[6], (uint16_t)d6w);

                push_long(m, r, 0x00027C5Cu);      /* 0x027C56 jsr $32542.l */
                if (sub_032542(m, r) < 0) {
                    return -1;
                }
            }
        }
        a3 += 0x10u;                               /* 0x027BF6/0x027C08/0x027C5C lea.l $10(a3),a3 */
        r->a[3] = a3;
        {
            int16_t cnt = (int16_t)(rd16(m, r->a[7]) - 1u); /* 0x027BFA/0x027C0C/0x027C60 subq.w #$1,(a7) */
            wr16(m, r->a[7], (uint16_t)cnt);
            if (cnt < 0) {                         /* bpl.b $27bf2 */
                break;
            }
        }
    }

    r->a[7] += 2u;                                 /* 0x027BFE/0x027C10/0x027C64 addq.l #$2,a7 */
    r->a[7] += 4u;                                 /* 0x027C66 rts */
    return 0;
}
