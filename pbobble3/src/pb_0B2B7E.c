/* ROM 0x0B2B7E: choose next bubble color for shooter A0 (scripted demo sequence, versus/pattern table, or random color on board). */
#include "pb_auto.h"

int Pb_0B2B7E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d0b;

    /* Dead code behind 0x0B2C20 bra.w $b2c66 (the game never jumps to 0x0B2C24); reachable only via MODE=seg injection. */
    switch (r->pc) {
    case 0x000B2C24u: {
        uint8_t d0b_dead = rd8(m, a0 + 0x1Du);          /* 0x0B2C24 move.b $1d(a0), d0 */
        while (d0b_dead >= 0x0Au) {                     /* 0x0B2C28..0x0B2C2C cmpi.b #$a, d0 ; bcs.b $b2c34 */
            d0b_dead = (uint8_t)(d0b_dead - 0x0Au);     /* 0x0B2C2E..0x0B2C32 subi.b #$a, d0 ; bra.b $b2c28 */
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b_dead;
        if (d0b_dead != 0u) {                           /* 0x0B2C34..0x0B2C36 tst.b d0 ; bne.b $b2c66 */
            r->pc = 0x000B2C66u;
            return 0;
        }
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x22u;      /* 0x0B2C38 move.b #$22, d0 */
        r->pc = 0x000B2C80u;                            /* 0x0B2C3C bra.w $b2c80 */
        return 0;
    }
    default:
        break;
    }

    if (rd8(m, 0x0040AFE4u) != 0u) {                    /* 0x0B2B7E..0x0B2B84 tst.b $40afe4.l ; beq.b $b2bde */
        uint16_t idx;
        uint32_t a1;
        uint8_t seq_i;

        r->a[7] -= 8u;                                  /* 0x0B2B86 movem.l d0/a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[1]);

        idx = rd16(m, 0x0041F776u);                     /* 0x0B2B8A move.w $41f776.l, d0 */
        /* DATA 0x0B2BB6-0x0B2BDD: 2-entry pointer table and two 16-byte scripted color sequences read at 0x0B2B90 and 0x0B2BA8. */
        a1 = rd32(m, 0x000B2BB6u + (uint32_t)(int32_t)(int16_t)idx * 4u); /* 0x0B2B90 movea.l $b2bb6(pc, d0.w*4), a1 */
        (void)0;                                        /* 0x0B2B94 nop */
        (void)0;                                        /* 0x0B2B96 nop */
        seq_i = 0u;                                     /* 0x0B2B98 moveq #$0, d0 */
        seq_i = rd8(m, 0x0041F862u);                    /* 0x0B2B9A move.b $41f862.l, d0 */
        wr8(m, 0x0041F862u, (uint8_t)(seq_i + 1u));     /* 0x0B2BA0 addi.b #$1, $41f862.l */
        wr8(m, a0 + 0x11u, rd8(m, a1 + (uint32_t)seq_i)); /* 0x0B2BA8..0x0B2BAC move.b (a1, d0.w), d0 ; move.b d0, $11(a0) */

        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B2BB0 movem.l (a7)+, d0/a1 */
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[7] += 4u;                                  /* 0x0B2BB4 rts */
        return 0;
    }

    r->a[7] -= 40u;                                     /* 0x0B2BDE movem.l d0-d4/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[3]);
    wr32(m, r->a[7] + 36u, r->a[4]);

    push_long(m, r, 0x000B2BE6u);                       /* 0x0B2BE2 bsr.w $b4d9c */
    if (Pb_0B4D9C(m, r) < 0) {
        return -1;
    }
    wr8(m, a0 + 0x1Cu, (uint8_t)r->d[0]);               /* 0x0B2BE6 */

    if (rd16(m, 0x0041F76Cu) == 3u) {                   /* 0x0B2BEA..0x0B2BF2 */
        goto check_shared;
    }

    if (rd16(m, 0x0041F76Cu) == 2u) {                   /* 0x0B2BF4..0x0B2BFC */
        if (rd16(m, 0x0040B05Cu) == 2u) {               /* 0x0B2C00..0x0B2C08 */
            uint16_t d0w = rd16(m, 0x0041F810u) & 0x0Fu;
            if (rd8(m, 0x0040AFD0u) != 0u) {            /* 0x0B2C0C..0x0B2C12 */
                r->d[0] = set_word(r->d[0], d0w);       /* 0x0B2C14..0x0B2C1A */
                if (d0w == 0u) {                        /* 0x0B2C1E beq.b $b2c56 */
                    goto check_star_1d;
                }
                goto check_shared;                      /* 0x0B2C20 bra.w $b2c66 */
            } else {
                r->d[0] = set_word(r->d[0], d0w);       /* 0x0B2C40..0x0B2C46 */
                if (d0w != 0u && d0w != 0x0Du) {        /* 0x0B2C4A..0x0B2C54 */
                    goto check_shared;
                }
            }
check_star_1d:
            if (rd8(m, a0 + 0x1Du) < 2u) {              /* 0x0B2C56..0x0B2C5C */
                d0b = 0x21u;                            /* 0x0B2C5E */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                goto inc_1d;                            /* 0x0B2C62 bra.w $b2c80 */
            }
        }

check_shared:
        if ((rd8(m, 0x0041F83Bu) & 0x02u) == 0u) {      /* 0x0B2C66..0x0B2C6E */
            uint8_t seq;
            r->a[1] = 0x0041CCB0u;                      /* 0x0B2C70 lea.l $41ccb0.l, a1 */
            r->d[0] = 0u;                               /* 0x0B2C76 moveq #$0, d0 */
            seq = rd8(m, a0 + 0x1Du);                   /* 0x0B2C78 move.b $1d(a0), d0 */
            d0b = rd8(m, r->a[1] + (uint32_t)seq);      /* 0x0B2C7C move.b (a1, d0.w), d0 */
            r->d[0] = (uint32_t)d0b;
inc_1d:
            wr8(m, a0 + 0x1Du, (uint8_t)(rd8(m, a0 + 0x1Du) + 1u)); /* 0x0B2C80 */
            goto finish_pick;                           /* 0x0B2C86 bra.w $b3550 */
        } else {
            push_long(m, r, 0x000B2C8Eu);               /* 0x0B2C8A bsr.w $b4d9c */
            if (Pb_0B4D9C(m, r) < 0) {
                return -1;
            }
            r->a[1] = 0x0041CDB0u;                      /* 0x0B2C8E lea.l $41cdb0.l, a1 */
            r->a[2] = 0x0041CDB8u;                      /* 0x0B2C94 lea.l $41cdb8.l, a2 */
            wr32(m, r->a[2], rd32(m, r->a[1]));         /* 0x0B2C9A move.l (a1), (a2) */
            wr32(m, r->a[2] + 4u, rd32(m, r->a[1] + 4u)); /* 0x0B2C9C move.l $4(a1), $4(a2) */
            goto pick_from_41cdb8;                      /* 0x0B2CA2 bra.w $b34f8 */
        }
    }

    /* 0x0B2CA6: mode != 2 && mode != 3 */
    if (rd8(m, 0x0041F864u) != 0u) {                    /* 0x0B2CA6..0x0B2CAC */
        if (rd16(m, a0 + 0xCEu) == 0x0Bu) {             /* 0x0B2CAE..0x0B2CB4 */
            if ((rd8(m, 0x0041F844u) & 0x10u) == 0u) {  /* 0x0B2CB6..0x0B2CBE */
                d0b = 0x21u;                            /* 0x0B2CC0 */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                goto finish_pick;                       /* 0x0B2CC4 bra.w $b3550 */
            }
        }
    }

    {
        uint16_t d0w;
        uint32_t a1;
        uint8_t d1b;

        if (rd16(m, a0 + 0xCEu) < 0x20u) {             /* 0x0B2CC8..0x0B2CCE */
            d0w = (uint16_t)(rd16(m, 0x0040B05Cu) << 3); /* 0x0B2CD0..0x0B2CDC */
            if (rd8(m, 0x0040AFD0u) != 0u) {            /* 0x0B2CDE..0x0B2CE4 */
                d0w = (uint16_t)(d0w + 4u);             /* 0x0B2CE6 */
            }
            a1 = rd32(m, 0x000B3090u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0B2CEA */
            r->a[1] = a1;
            r->d[0] = (uint32_t)rd16(m, 0x0041F77Eu) * 5u; /* 0x0B2CEE..0x0B2CF8 mulu.w #5, d0 */
            d0w = (uint16_t)(r->d[0] + rd16(m, 0x0041F780u)); /* 0x0B2CFA add.w $41f780.l, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            d1b = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0B2D00..0x0B2D02 */
            r->d[1] = (uint32_t)d1b;

            if (d1b == 0xFFu) {                         /* 0x0B2D06..0x0B2D0A */
                goto do_exposed;
            }
            if (d1b == 0xFEu) {                         /* 0x0B2D0C..0x0B2D10 */
                goto ret_0x21;
            }
            if (d1b == 0xFDu) {                         /* 0x0B2D12..0x0B2D16 */
                goto ret_0x22;
            }
            a1 = rd32(m, 0x000B2D9Cu + (uint32_t)d1b * 4u); /* 0x0B2D18..0x0B2D1E */
            r->a[1] = a1;
            d0w = rd16(m, a0 + 0xCEu);                  /* 0x0B2D22 */
            d0b = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0B2D26 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint32_t)d0w & 0xFF00u) | d0b;
            if (d0b != 0x10u) {                         /* 0x0B2D2A..0x0B2D2E */
                goto finish_pick;
            }
            goto do_exposed;                            /* 0x0B2D32 bra.b $b2d76 */
        } else {
            d0w = (uint16_t)(rd16(m, 0x0040B05Cu) << 3); /* 0x0B2D34..0x0B2D40 */
            if (rd8(m, 0x0040AFD0u) != 0u) {            /* 0x0B2D42..0x0B2D48 */
                d0w = (uint16_t)(d0w + 4u);             /* 0x0B2D4A */
            }
            a1 = rd32(m, 0x000B3090u + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0B2D4E */
            r->a[1] = a1;
            r->d[0] = (uint32_t)rd16(m, 0x0041F77Eu) * 5u; /* 0x0B2D52..0x0B2D5C mulu.w #5, d0 */
            d0w = (uint16_t)(r->d[0] + rd16(m, 0x0041F780u)); /* 0x0B2D5E add.w $41f780.l, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            d1b = rd8(m, a1 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0B2D64..0x0B2D66 */
            r->d[1] = (uint32_t)d1b;

            if (d1b == 0xFEu) {                         /* 0x0B2D6A..0x0B2D6E */
                goto ret_0x21;
            }
            if (d1b == 0xFDu) {                         /* 0x0B2D70..0x0B2D74 */
                goto ret_0x22;
            }
        }

do_exposed:                                             /* 0x0B2D76 */
        wr32(m, 0x0041CDB8u, 0u);                       /* 0x0B2D7C */
        wr32(m, 0x0041CDBCu, 0u);                       /* 0x0B2D7E */
        push_long(m, r, 0x000B2D86u);                   /* 0x0B2D82 bsr.w $b32d8 */
        if (Pb_0B32D8(m, r) < 0) {
            return -1;
        }
        goto pick_from_41cdb8;                          /* 0x0B2D86 bra.w $b34f8 */

ret_0x21:
        d0b = 0x21u;                                    /* 0x0B2D8A */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        goto finish_pick;                               /* 0x0B2D8E bra.w $b3550 */

ret_0x22:
        d0b = 0x22u;                                    /* 0x0B2D92 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        goto finish_pick;                               /* 0x0B2D96 bra.w $b3550 */
    }

pick_from_41cdb8:                                       /* 0x0B34F8 */
    if (rd32(m, 0x0041CDB8u) == 0u && rd32(m, 0x0041CDBCu) == 0u) {
        d0b = rd8(m, a0 + 0x18u);                       /* 0x0B3508 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    } else {
        uint8_t cnt = 0u;
        int i;

        for (i = 0; i < 8; i++) {                       /* 0x0B3510..0x0B3522 */
            if (rd8(m, 0x0041CDB8u + (uint32_t)i) != 0u) {
                cnt = (uint8_t)(cnt + 1u);
            }
        }
        wr8(m, a0 + 0x1Cu, cnt);                        /* 0x0B3526 */
        push_long(m, r, 0x000B3530u);                   /* 0x0B352A jsr $b4c5a.l */
        if (Pb_0B4C5A(m, r) < 0) {
            return -1;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u)); /* 0x0B3530 andi.w #7,d0 */
        while (rd8(m, 0x0041CDB8u + (r->d[0] & 7u)) == 0u) { /* 0x0B353A */
            push_long(m, r, 0x000B3546u);               /* 0x0B3540 jsr $b4c5a.l */
            if (Pb_0B4C5A(m, r) < 0) {
                return -1;
            }
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u)); /* 0x0B3546 andi.w #7,d0 */
        }
        d0b = (uint8_t)((r->d[0] & 7u) + 1u);           /* 0x0B354C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    }

finish_pick:                                            /* 0x0B3550 */
    wr8(m, a0 + 0x11u, d0b);                            /* 0x0B3550 */
    wr8(m, a0 + 0x18u, d0b);                            /* 0x0B3554 */
    wr16(m, a0 + 0xCEu, (uint16_t)(rd16(m, a0 + 0xCEu) + 1u)); /* 0x0B3558 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;

    r->a[7] -= 8u;                                      /* 0x0B355E movem.l d0/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    {
        int16_t idx = (int16_t)(int8_t)(uint8_t)(d0b - 1u); /* 0x0B3568..0x0B356C */
        uint32_t addr = 0x0041CDC8u + (uint32_t)(int32_t)idx;
        wr8(m, addr, (uint8_t)(rd8(m, addr) + 1u));     /* 0x0B356E */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B3574 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x0B3578 movem.l (a7)+,d0-d4/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 40u;
    r->a[7] += 4u;                                      /* 0x0B357C rts */
    return 0;
}
