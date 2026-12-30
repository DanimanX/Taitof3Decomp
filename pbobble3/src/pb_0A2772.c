/* ROM 0x0A2772: handle 1P/2P continue selection and countdown tick, then run playfield/HUD frame update at 0x0A2B0C. */
#include "pb_auto.h"

/* ROM 0x0AE0E8: advance animation timer/frame on object A0 for table entry D2.w -> A1/D2.w. */
static int sub_0AE0E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t d2w;
    uint8_t d0b, d1b;

    r->a[7] -= 8u;                                  /* 0x0AE0E8 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x04u));     /* 0x0AE0EC bclr.b #$2, (a0) */
    a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4)); /* 0x0AE0F0..0x0AE0F6 */
    d2w = rd16(m, a1);                              /* 0x0AE0FA move.w (a1)+, d2 */
    a1 += 2u;
    if (d2w == 0xFFFFu) {                           /* 0x0AE0FC..0x0AE100 (no capture reaches it yet, not counted) */
        r->d[2] = (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u);
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    d0b = rd8(m, a1++);                             /* 0x0AE110 move.b (a1)+, d0 */
    if (d0b == 0u) {                                /* 0x0AE112 beq.b $ae152 (no capture reaches it yet, not counted) */
        r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x0AE152 */
    } else {
        d1b = rd8(m, a1++);                         /* 0x0AE114 move.b (a1)+, d1 */
        if (d1b == 0u || d1b <= rd8(m, a0 + 7u)) {  /* 0x0AE116..0x0AE11E */
            wr8(m, a0 + 7u, 0u);                    /* 0x0AE128 clr.b $7(a0) */
            wr8(m, a0 + 6u, (uint8_t)(rd8(m, a0 + 6u) + 1u)); /* 0x0AE12C addi.b #$1, $6(a0) */
        } else {                                    /* 0x0AE120 (no capture reaches it yet, not counted) */
            wr8(m, a0 + 7u, (uint8_t)(rd8(m, a0 + 7u) + 1u));
        }
        if (d0b <= rd8(m, a0 + 6u)) {               /* 0x0AE132..0x0AE138 (no capture reaches it yet, not counted) */
            wr8(m, a0 + 7u, 0u);
            wr8(m, a0 + 6u, 0u);
            wr8(m, a0, (uint8_t)(rd8(m, a0) | 0x04u));
        }
        a1 = rd32(m, a1 + (uint32_t)rd8(m, a0 + 6u) * 4u); /* 0x0AE146..0x0AE14C */
    }

    r->a[1] = a1;
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0AE156 movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x0AE15A rts */
    return 0;
}

/* ROM 0x0A905C: animate and draw the mode-2 continue-screen center mascot sprite via sub_0AE0E8 and Pb_002A70. */
static int sub_0A905C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x0041F560u;
    uint32_t a2 = 0x000A912Au;
    uint16_t d0w, d1w, d2w, d3w, d4w;
    int rc;

    if (rd16(m, 0x0041F76Cu) != 2u) {               /* 0x0A905C..0x0A9064 */
        r->a[7] = sp + 4u;                          /* 0x0A9128 rts */
        return 0;
    }

    r->a[7] = sp - 12u;                             /* 0x0A9068 movem.l a0-a2, -(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    r->a[0] = a0;
    r->a[2] = a2;

    for (;;) {
        if (rd16(m, 0x0041F772u) >= 8u) {           /* 0x0A9078..0x0A9080 (no capture reaches it yet, not counted) */
            wr8(m, a0 + 8u, 0u);
            d2w = 0x0134u;
            r->d[2] = set_word(r->d[2], d2w);
            push_long(m, r, 0x000A9090u);
            if ((rc = sub_0AE0E8(m, r)) < 0) return rc;
            d0w = 0x0090u;
            d1w = 0x00B8u;
            d3w = ((rd8(m, 0x0041F83Cu) & 0x10u) != 0u) ? 0u : 1u;
            d2w = (uint16_t)r->d[2];
            break;
        }

        r->d[3] = (uint32_t)rd8(m, a0 + 8u);
        d3w = (uint16_t)r->d[3];
        d2w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d3w * 4));
        r->d[2] = set_word(r->d[2], d2w);
        if (d2w == 0x00FFu) {
            wr8(m, a0 + 8u, 0u);
            wr8(m, a0 + 6u, 0u);
            wr8(m, a0 + 7u, 0u);
            continue;
        }

        d2w = (uint16_t)(d2w + 0x012Eu);
        r->d[2] = set_word(r->d[2], d2w);
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[3]);
        wr32(m, r->a[7] + 4u, r->a[2]);
        push_long(m, r, 0x000A90DCu);
        if ((rc = sub_0AE0E8(m, r)) < 0) return rc;
        r->d[3] = rd32(m, r->a[7] + 0u);
        r->a[2] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d3w = (uint16_t)r->d[3];
        d2w = (uint16_t)r->d[2];

        if ((rd8(m, a0) & 0x04u) != 0u) {
            wr8(m, a0 + 8u, (uint8_t)(rd8(m, a0 + 8u) + 1u));
            wr8(m, a0 + 6u, 0u);
            wr8(m, a0 + 7u, 0u);
        }

        d4w = rd16(m, a2 + (uint32_t)((int32_t)(int16_t)d3w * 4));
        r->d[4] = set_word(r->d[4], d4w);
        d0w = 0x0090u;
        d1w = 0x00B8u;
        if (d4w == 7u) {
            d1w = (uint16_t)(d1w - 8u);
        }
        d3w = rd16(m, a2 + 2u + (uint32_t)((int32_t)(int16_t)d3w * 4));
        break;
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);

    push_word(m, r, d3w);
    push_word(m, r, d2w);
    push_word(m, r, d1w);
    push_word(m, r, d0w);
    push_word(m, r, 0x0000u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000A9120u);
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;

    r->a[0] = rd32(m, sp - 12u);
    r->a[1] = rd32(m, sp - 8u);
    r->a[2] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
    return 0;
}

static int send_continue_id(const f3mem_t *m, f3regs_t *r,
                            uint32_t ret1, uint32_t ret2, uint32_t ret3)
{
    uint32_t save_sp;
    uint16_t d0w;
    int rc;

    r->a[7] -= 16u;                                 /* movem.l d0-d1/a0-a1, -(a7) */
    save_sp = r->a[7];
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    d0w = rd16(m, 0x0041F776u);                     /* move.w $41f776.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);                           /* move.w d0, -(a7) */
    r->a[7] -= 2u;                                  /* move.b #$0, -(a7) */
    wr8(m, r->a[7], 0u);
    push_long(m, r, ret1);                          /* jsr $2176.l */
    if ((rc = Pb_002176(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* addq.l #$4, a7 */

    push_long(m, r, ret2);                          /* bsr.w $a31d6 */
    if ((rc = Pb_0A31D6(m, r)) < 0) return rc;

    push_long(m, r, r->a[1]);                       /* move.l a1, -(a7) */
    r->a[7] -= 2u;                                  /* move.b #$0, -(a7) */
    wr8(m, r->a[7], 0u);
    push_long(m, r, ret3);                          /* jsr $22c4.l */
    if ((rc = Pb_0022C4(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* addq.l #$6, a7 */

    r->d[0] = rd32(m, save_sp + 0u);                /* movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[7] += 16u;
    return 0;
}

int Pb_0A2772(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b;
    uint8_t pflag;
    int rc;

    d0b = (uint8_t)(rd8(m, 0x00407951u) & 0xFEu);   /* 0x0A2772..0x0A2778 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                                /* 0x0A277C beq.b $a278e */
        wr8(m, 0x0041F85Bu, 9u);                    /* 0x0A277E */
        wr8(m, 0x0041F85Cu, 0x45u);                 /* 0x0A2786 */
    }

    pflag = rd8(m, 0x0041F861u);                    /* 0x0A278E */
    if (pflag == 1u) {                              /* 0x0A2796 bne.w $a28cc (no capture reaches it yet, not counted) */
        if (rd8(m, 0x0041F85Eu) == 2u) {            /* 0x0A279A..0x0A27A2 */
            wr8(m, 0x0041F858u, rd8(m, 0x0041F859u)); /* 0x0A27A4 */
        }
        if (rd8(m, 0x0041F85Eu) == 3u) {            /* 0x0A27AE..0x0A27B6 */
            r->a[0] = 0x00413410u;                  /* 0x0A284C */
            push_long(m, r, 0x000A2856u);           /* 0x0A2852 bsr.w $a2bc2 */
            if ((rc = Pb_0A2BC2(m, r)) < 0) return rc;
            wr8(m, 0x0041F875u, 1u);                /* 0x0A2828 */
            wr8(m, 0x00407B90u, 0u);                /* 0x0A2830 */
            wr16(m, 0x0041F7DAu, 0u);               /* 0x0A2836 */
            wr16(m, 0x0041F772u, 0x001Au);          /* 0x0A283C */
        } else {
            wr8(m, 0x0041F85Eu, 1u);                /* 0x0A27BA */
            wr8(m, 0x0041F875u, 1u);                /* 0x0A27C2 */
            r->a[0] = 0x00413410u;                  /* 0x0A27CA */
            push_long(m, r, 0x000A27D4u);           /* 0x0A27D0 bsr.w $a2bc2 */
            if ((rc = Pb_0A2BC2(m, r)) < 0) return rc;
            if ((rc = send_continue_id(m, r, 0x000A27EAu, 0x000A27F0u, 0x000A27FCu)) < 0) return rc;
            wr32(m, 0x0041F6B0u, 0u);               /* 0x0A2802 */
            wr8(m, 0x0041F863u, 1u);                /* 0x0A2808 */
            if (rd16(m, 0x0041F76Cu) == 3u) {       /* 0x0A2810..0x0A2818 */
                uint16_t w776 = rd16(m, 0x0041F776u); /* 0x0A281C */
                r->d[0] = set_word(r->d[0], w776);
                wr8(m, 0x0041F859u, (uint8_t)w776); /* 0x0A2822 */
            }
            wr8(m, 0x0041F875u, 1u);                /* 0x0A2828 */
            wr8(m, 0x00407B90u, 0u);                /* 0x0A2830 */
            wr16(m, 0x0041F7DAu, 0u);               /* 0x0A2836 */
            wr16(m, 0x0041F772u, 0x001Au);          /* 0x0A283C */
        }
    } else if (pflag == 2u) {                       /* 0x0A28CC (no capture reaches it yet, not counted) */
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A28D8..0x0A28E0 */
            wr8(m, 0x0041F859u, rd8(m, 0x0041F858u)); /* 0x0A28E2 */
        }
        if (rd8(m, 0x0041F85Eu) == 3u) {            /* 0x0A28EC..0x0A28F4 */
            r->a[0] = 0x00413510u;                  /* 0x0A298A */
            push_long(m, r, 0x000A2994u);           /* 0x0A2990 bsr.w $a2b78 */
            if ((rc = Pb_0A2B78(m, r)) < 0) return rc;
            wr8(m, 0x0041F875u, 1u);                /* 0x0A2966 */
            wr16(m, 0x0041F7DAu, 0u);               /* 0x0A296E */
            wr16(m, 0x0041F772u, 0x001Au);          /* 0x0A2974 */
            wr8(m, 0x00407B90u, 0u);                /* 0x0A297C */
        } else {
            wr8(m, 0x0041F85Eu, 2u);                /* 0x0A28F8 */
            wr8(m, 0x0041F875u, 1u);                /* 0x0A2900 */
            r->a[0] = 0x00413510u;                  /* 0x0A2908 */
            push_long(m, r, 0x000A2912u);           /* 0x0A290E bsr.w $a2b78 */
            if ((rc = Pb_0A2B78(m, r)) < 0) return rc;
            if ((rc = send_continue_id(m, r, 0x000A2928u, 0x000A292Eu, 0x000A293Au)) < 0) return rc;
            wr32(m, 0x0041F6B4u, 0u);               /* 0x0A2940 */
            wr8(m, 0x0041F863u, 1u);                /* 0x0A2946 */
            if (rd16(m, 0x0041F76Cu) == 3u) {       /* 0x0A294E..0x0A2956 */
                uint16_t w776 = rd16(m, 0x0041F776u); /* 0x0A295A */
                r->d[0] = set_word(r->d[0], w776);
                wr8(m, 0x0041F858u, (uint8_t)w776); /* 0x0A2960 */
            }
            wr8(m, 0x0041F875u, 1u);                /* 0x0A2966 */
            wr16(m, 0x0041F7DAu, 0u);               /* 0x0A296E */
            wr16(m, 0x0041F772u, 0x001Au);          /* 0x0A2974 */
            wr8(m, 0x00407B90u, 0u);                /* 0x0A297C */
        }
    } else {                                        /* 0x0A2996 */
        uint8_t st = rd8(m, 0x0041F85Eu);
        int fast = 0;

        if (st == 3u) {                             /* 0x0A2996..0x0A299E */
            if ((rd8(m, 0x00407955u) & 0x10u) != 0u || (rd8(m, 0x00407959u) & 0x10u) != 0u) {
                fast = 1;
            }
        } else if (st == 1u) {                      /* 0x0A29A0..0x0A29A8 */
            if ((rd8(m, 0x00407955u) & 0x10u) != 0u) {
                fast = 1;
            }
        } else if (st == 2u) {                      /* 0x0A29B6..0x0A29BE */
            if ((rd8(m, 0x00407959u) & 0x10u) != 0u) {
                fast = 1;
            }
        }

        if (!fast) {
            uint8_t c5c = rd8(m, 0x0041F85Cu);      /* 0x0A29E0 subi.b #$1, $41f85c.l */
            wr8(m, 0x0041F85Cu, (uint8_t)(c5c - 1u));
            if (c5c >= 1u) {                        /* 0x0A29E8 bcc.w $a2b0c */
                goto run_frame;
            }
        }

        push_word(m, r, 0x001Au);                   /* 0x0A29EC */
        push_long(m, r, 0x000A29F6u);               /* 0x0A29F0 jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0A29F6 */

        {
            uint8_t c5b = rd8(m, 0x0041F85Bu);      /* 0x0A29FA subi.b #$1, $41f85b.l */
            wr8(m, 0x0041F85Bu, (uint8_t)(c5b - 1u));
            if (c5b < 1u) {                         /* 0x0A2A02 bcc.w $a2b04 (no capture reaches it yet, not counted) */
                wr16(m, 0x0041F7DAu, 0u);           /* 0x0A2A06 */
                wr16(m, 0x0041F774u, 0u);           /* 0x0A2A0C */
                wr16(m, 0x0041F772u, 0x000Bu);      /* 0x0A2A12 */
                wr8(m, 0x00407B90u, 0u);            /* 0x0A2A1A */
                return -1;                          /* 0x0A2A20 bsr.w $a3122 */
            }
        }
        wr8(m, 0x0041F85Cu, 0x45u);                 /* 0x0A2B04 */
    }

run_frame:
    push_long(m, r, 0x000A2B12u); if ((rc = sub_0A905C(m, r)) < 0) return rc; /* 0x0A2B0C */
    push_long(m, r, 0x000A2B18u); if ((rc = Pb_0A81E8(m, r)) < 0) return rc;  /* 0x0A2B12 */
    push_long(m, r, 0x000A2B1Eu); if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;  /* 0x0A2B18 */
    push_long(m, r, 0x000A2B24u); if ((rc = Pb_0B5072(m, r)) < 0) return rc;  /* 0x0A2B1E */
    push_long(m, r, 0x000A2B2Au); if ((rc = Pb_0B2362(m, r)) < 0) return rc;  /* 0x0A2B24 */
    push_long(m, r, 0x000A2B30u); if ((rc = Pb_0A8F18(m, r)) < 0) return rc;  /* 0x0A2B2A */
    push_long(m, r, 0x000A2B36u); if ((rc = Pb_0B462E(m, r)) < 0) return rc;  /* 0x0A2B30 */
    push_long(m, r, 0x000A2B3Cu); if ((rc = Pb_0A8436(m, r)) < 0) return rc;  /* 0x0A2B36 */
    push_long(m, r, 0x000A2B42u); if ((rc = Pb_0A829E(m, r)) < 0) return rc;  /* 0x0A2B3C */
    push_long(m, r, 0x000A2B48u); if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;  /* 0x0A2B42 */
    push_long(m, r, 0x000A2B4Eu); if ((rc = Pb_0B5096(m, r)) < 0) return rc;  /* 0x0A2B48 */
    push_long(m, r, 0x000A2B54u); if ((rc = Pb_0B2362(m, r)) < 0) return rc;  /* 0x0A2B4E */
    push_long(m, r, 0x000A2B5Au); if ((rc = Pb_0A8F18(m, r)) < 0) return rc;  /* 0x0A2B54 */
    push_long(m, r, 0x000A2B60u); if ((rc = Pb_0B462E(m, r)) < 0) return rc;  /* 0x0A2B5A */
    push_long(m, r, 0x000A2B66u); if ((rc = Pb_0A8474(m, r)) < 0) return rc;  /* 0x0A2B60 */
    push_long(m, r, 0x000A2B6Cu); if ((rc = Pb_0AA012(m, r)) < 0) return rc;  /* 0x0A2B66 */
    push_long(m, r, 0x000A2B72u); if ((rc = Pb_0AADEC(m, r)) < 0) return rc;  /* 0x0A2B6C */
    push_long(m, r, 0x000A2B76u); if ((rc = Pb_0A2D66(m, r)) < 0) return rc;  /* 0x0A2B72 */

    r->a[7] += 4u;                                  /* 0x0A2B76 rts */
    return 0;
}
