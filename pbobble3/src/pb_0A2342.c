/* ROM 0x0A2342: record scores/names via serial packets, transition game/continue state, and run frame update 0x0A2B0C. */
#include "pb_auto.h"

/* ROM 0x0A13A8: update active player score mirrors at 0x41F6B0/0x41F6B4 (or clear when 0x41F863 != 0). */
static int sub_0A13A8(const f3mem_t *m, f3regs_t *r)
{
    uint8_t mode;

    if (rd8(m, 0x0041F863u) != 0u) {                /* 0x0A13A8..0x0A13AE */
        wr8(m, 0x0041F863u, 0u);                    /* 0x0A13B0 clr.b $41f863.l */
        wr32(m, 0x0041F6B0u, 0u);                   /* 0x0A13B6 clr.l $41f6b0.l */
        wr32(m, 0x0041F6B4u, 0u);                   /* 0x0A13BC clr.l $41f6b4.l */
        r->a[7] += 4u;                              /* 0x0A13C2 rts */
        return 0;
    }

    mode = rd8(m, 0x0041F85Eu);                     /* 0x0A13C4..0x0A13E0 */
    if (mode == 1u) {
        r->a[0] = 0x00413410u;                      /* 0x0A13E4 lea.l $413410.l, a0 */
        wr32(m, 0x0041F6B0u, rd32(m, r->a[0] + 0x78u)); /* 0x0A13EA move.l $78(a0), $41f6b0.l */
    } else if (mode == 2u) {
        r->a[0] = 0x00413510u;                      /* 0x0A1402 lea.l $413510.l, a0 */
        wr32(m, 0x0041F6B4u, rd32(m, r->a[0] + 0x78u)); /* 0x0A1408 move.l $78(a0), $41f6b4.l */
    } else if (mode == 3u) {
        r->a[0] = 0x00413410u;                      /* 0x0A13F4 lea.l $413410.l, a0 */
        wr32(m, 0x0041F6B0u, rd32(m, r->a[0] + 0x78u)); /* 0x0A13FA move.l $78(a0), $41f6b0.l */
        r->a[0] = 0x00413510u;                      /* 0x0A1402 lea.l $413510.l, a0 */
        wr32(m, 0x0041F6B4u, rd32(m, r->a[0] + 0x78u)); /* 0x0A1408 move.l $78(a0), $41f6b4.l */
    }
    r->a[7] += 4u;                                  /* 0x0A13E2 rts */
    return 0;
}

/* ROM 0x003EAC: stop all active sound channels in A5-0x1B54 by emitting 0x0486/0x0382 packets via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;                                   /* 0x003EB0 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6..0x003EBA move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;                                   /* 0x003EBC moveq #$0, d3 */
    r->d[0] = 0u;                                   /* 0x003EBE moveq #$0, d0 */
    d2w = 0x007Fu;                                  /* 0x003EC0 moveq #$7f, d2 */
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003EC2 lea.l -$1b54(a5), a2 */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);             /* 0x003EC6 move.b (a2, d3.w), d4 */

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {                            /* 0x003ECA beq.b $3ef0 */
            wr8(m, a2 + idx, 0u);                   /* 0x003ECC clr.b (a2, d3.w) */

            a2 = a5 - 0x1AD4u;                      /* 0x003ED0 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003ED4 move.w #$486, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003ED8 move.b d4, (a2)+ */
            a2 += 1u;
            wr8(m, a2, 0u);                         /* 0x003EDA move.b #$0, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003EE2 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003EE6 move.w #$382, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003EEA move.b d4, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 addq.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) break;                     /* 0x003EF2 dbra d2, $3ec2 */
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003EF6 add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003EF8 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003EFC movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003F00 rts */
    return 0;
}

/* 0x003E00 (no capture reaches it yet, not counted): stop/release sound entry arg0 via table A5-0x1B5C and C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a1 = 0x00C00000u;
    uint32_t a0;
    uint16_t d0w, d1w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 move.w $1c(a7), d0 */
    r->a[1] = a1;                                   /* 0x003E08 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 movea.l (a0, d0.w * 4), a0 */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E moveq #$0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 move.w $3e38(pc, d0.w*2), d0 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu);
        uint32_t a2 = a5 - 0x1B54u;
        uint8_t d2b = rd8(m, a2 + ch);

        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {
            wr8(m, a2 + ch, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            wr8(m, a2, 0u);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E6Au);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            a2 += 2u;
            wr8(m, a2, d2b);
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E78u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;
        break;
    }
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;                              /* 0x003EAA rts */
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003E2C add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* ROM 0x0A3122: stop sound RAM_41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);    /* 0x0A3122 tst.w $41f7f2.l */
    int rc;

    if (snd <= 0) {                                 /* 0x0A3128..0x0A312A bmi/beq $a311a */
        push_long(m, r, 0x000A3120u);               /* 0x0A311A jsr $3eac.l */
        if ((rc = sub_003EAC(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A3120 rts */
        return 0;
    }

    /* 0x0A312C (no capture reaches it yet, not counted) */
    push_word(m, r, (uint16_t)snd);                 /* 0x0A312C move.w $41f7f2.l, -(a7) */
    push_long(m, r, 0x000A3138u);                   /* 0x0A3132 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0A3138 lea.l $2(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0A3120 rts */
    return 0;
}

static int send_player_packets(const f3mem_t *m, f3regs_t *r, uint32_t player_base, uint8_t tag,
                               uint32_t ret1, uint32_t ret2, uint32_t ret3, uint32_t ret4, uint32_t ret5)
{
    int rc;
    uint16_t d0w = rd16(m, 0x0041F776u);            /* move.w $41f776.l, d0 */
    uint32_t d1 = rd32(m, player_base + 0x78u);     /* move.l $78(a0), d1 */

    r->a[0] = player_base;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = d1;

    push_word(m, r, d0w);
    push_long(m, r, d1);
    r->a[7] -= 2u;
    wr8(m, r->a[7], tag);
    push_long(m, r, ret1);
    if ((rc = Pb_0021DE(m, r)) < 0) return rc;
    r->a[7] += 8u;

    push_long(m, r, ret2);
    if ((rc = Pb_0A31D6(m, r)) < 0) return rc;
    push_long(m, r, r->a[1]);
    r->a[7] -= 2u;
    wr8(m, r->a[7], tag);
    push_long(m, r, ret3);
    if ((rc = Pb_0022C4(m, r)) < 0) return rc;
    r->a[7] += 6u;

    r->a[0] = player_base;
    r->d[0] = (uint32_t)rd8(m, player_base + 0x3Fu);
    push_long(m, r, ret4);
    if ((rc = Pb_0A313E(m, r)) < 0) return rc;
    push_long(m, r, r->a[1]);
    r->a[7] -= 2u;
    wr8(m, r->a[7], tag);
    push_long(m, r, ret5);
    if ((rc = Pb_0022C4(m, r)) < 0) return rc;
    r->a[7] += 6u;
    return 0;
}

/* partial 0x0B3CC6: look up aim-guide target cell and wall table for angle a0+0x10 */
static int sub_0B3CC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a2, a3, a4;
    uint16_t d0w, d1w, d2w;
    uint16_t m6e = rd16(m, 0x0041F76Eu);

    push_long(m, r, r->a[4]);                       /* 0x0B3CC6 movem.l d0-d2/a0-a4,-(a7) */
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    a0 = r->a[0];
    a4 = r->a[4];
    if (m6e == 0u) {                                /* 0x0B3CCA */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001170C0u : 0x001172BCu;
    } else if (m6e == 1u) {                         /* 0x0B3CD4 */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00180404u : 0x00180600u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001540E4u : 0x001542E0u;
    }

    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2); /* 0x0B3D2A..0x0B3D30 */
    a2 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x0B3D32 */
    a2 = rd32(m, a2);                               /* 0x0B3D34 */
    d1w = 0u;                                       /* 0x0B3D36 */

    for (;;) {
        d2w = rd16(m, a2);                          /* 0x0B3D38 */
        if ((int16_t)d2w < 0) {                     /* 0x0B3D3A bmi */
            if (m6e == 0u || m6e == 1u) {           /* 0x0B3D6A..0x0B3D7C */
                wr16(m, 0x0041F78Cu, 0x2000u);      /* 0x0B3D7E */
            } else {
                wr32(m, 0x0041F680u, 0xFFFFFFFFu);  /* 0x0B3D8A */
                wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));
            }
            goto done;
        }
        a3 = a4 + (uint32_t)(int32_t)(int16_t)d2w;  /* 0x0B3D3E..0x0B3D40 */
        if ((rd8(m, a3) & 0x80u) != 0u) {           /* 0x0B3D42 */
            wr32(m, 0x0041F680u, a4 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0B3D5A */
            wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); /* 0x0B3D60 */
            break;
        }
        d1w = (uint16_t)(d1w + 1u);                 /* 0x0B3D48 */
        a2 += 8u;                                   /* 0x0B3D4C */
    }

    if (m6e == 0u) {                                /* 0x0B3D9C */
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00132308u : 0x00132504u;
    } else if (m6e == 1u) {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001A4DDCu : 0x001A4FD8u;
    } else {
        a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00167B9Cu : 0x00167D98u;
    }
    d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2); /* 0x0B3DFC..0x0B3E02 */
    a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w); /* 0x0B3E04..0x0B3E06 */
    a2 += (uint32_t)(uint16_t)(d1w * 10u);          /* 0x0B3E08..0x0B3E0E */
    wr8(m, 0x0041F855u, rd8(m, a2 + 8u));           /* 0x0B3E10 */
    wr8(m, 0x0041F856u, rd8(m, a2 + 9u));           /* 0x0B3E18 */
    d2w = rd16(m, a2);                              /* 0x0B3E20 */
    wr32(m, 0x0041F694u, a4 + (uint32_t)(int32_t)(int16_t)d2w); /* 0x0B3E22..0x0B3E26 */

done:
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0B3E2C */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[2] = rd32(m, r->a[7] + 20u);
    r->a[3] = rd32(m, r->a[7] + 24u);
    r->a[4] = rd32(m, r->a[7] + 28u);
    r->a[7] += 32u;
    r->a[7] += 4u;                                  /* 0x0B3E30 rts */
    return 0;
}

/* partial 0x0B4EBE: advance fixed-point velocity of guide particle A0 */
static int sub_0B4EBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0, d1;

    d0 = rd32(m, a0 + 0x20u) & 0x7FFFFFFFu;         /* 0x0B4EC8 / 0x0B4EEC */
    d1 = rd32(m, a0 + 0x28u) + d0;
    wr32(m, a0 + 0x28u, d1 & 0xFFFFu);
    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {       /* 0x0B4EBE */
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) + (uint16_t)(d1 >> 16)));
    } else {
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, a0 + 0x0Cu) - (uint16_t)(d1 >> 16)));
    }

    d0 = rd32(m, a0 + 0x24u) & 0x7FFFFFFFu;         /* 0x0B4F0E */
    d1 = rd32(m, a0 + 0x2Cu) + d0;
    wr32(m, a0 + 0x2Cu, d1 & 0xFFFFu);
    if ((rd8(m, a0 + 0x24u) & 0x80u) == 0u) {
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) + (uint16_t)(d1 >> 16)));
    } else {
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, a0 + 0x0Eu) - (uint16_t)(d1 >> 16)));
    }

    r->d[0] = d0 & 0xFFFFu;
    r->d[1] = (d1 >> 16) | (d1 << 16);
    r->a[7] += 4u;                                  /* 0x0B4F5E rts */
    return 0;
}

/* partial 0x0B39F8: bounce guide particle A0 off playfield walls and ceiling */
static int sub_0B39F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w, d1w = 0u;
    int16_t x, y, lim;

    if ((rd8(m, a0 + 0x20u) & 0x80u) == 0u) {       /* 0x0B39FA */
        d0w = (uint16_t)((rd8(m, 0x0041F828u) << 4) - 0x0018u); /* 0x0B3A04..0x0B3A0E */
        x = (int16_t)rd16(m, a0 + 0x0Cu);
        if ((int16_t)d0w < x) {                     /* 0x0B3A12..0x0B3A16 */
            wr16(m, a0 + 0x0Cu, d0w);
            wr8(m, a0 + 0x20u, (uint8_t)(rd8(m, a0 + 0x20u) ^ 0x80u));
            d1w = 1u;
        }
    } else {
        d0w = 8u;                                   /* 0x0B3A1C */
        x = (int16_t)rd16(m, a0 + 0x0Cu);
        if ((int16_t)d0w > x) {                     /* 0x0B3A20..0x0B3A24 */
            wr16(m, a0 + 0x0Cu, d0w);
            wr8(m, a0 + 0x20u, (uint8_t)(rd8(m, a0 + 0x20u) ^ 0x80u));
            d1w = 1u;
        }
    }

    d0w = 0x000Eu;                                  /* 0x0B3A34 */
    if (rd16(m, 0x0041F76Eu) != 0u && rd16(m, 0x0041F76Eu) != 1u) {
        d0w = (uint16_t)(d0w - 8u);
    }
    if ((rd8(m, a0 + 0x24u) & 0x80u) != 0u) {       /* 0x0B3A50 */
        y = (int16_t)rd16(m, a0 + 0x0Eu);
        if ((int16_t)d0w > y) {                     /* 0x0B3A5A..0x0B3A5E */
            wr16(m, a0 + 0x0Eu, d0w);
            wr8(m, a0 + 0x24u, (uint8_t)(rd8(m, a0 + 0x24u) ^ 0x80u));
            d1w = 2u;
        }
    } else {
        d0w = (uint16_t)(d0w + 0x00E0u);            /* 0x0B3A70 */
        lim = (int16_t)d0w;
        y = (int16_t)rd16(m, a0 + 0x0Eu);
        if ((uint16_t)lim < (uint16_t)y) {          /* 0x0B3A74..0x0B3A78 bcc */
            wr8(m, a0, (uint8_t)(rd8(m, a0) & ~0x80u));
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                  /* 0x0B3A7E rts */
    return 0;
}

/* partial 0x0B4CBE: compute cell pointer A1 = A4 + (col + row * width) * 16 */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    int16_t col = (int16_t)(int8_t)r->d[1];         /* 0x0B4CC2 */
    int16_t row = (int16_t)(int8_t)r->d[2];         /* 0x0B4CC4 */
    uint16_t w = rd8(m, 0x0041F828u);               /* 0x0B4CC6..0x0B4CC8 */
    uint16_t idx;

    push_long(m, r, r->d[5]);                       /* 0x0B4CBE */
    idx = (uint16_t)((uint16_t)((uint16_t)row * w) + (uint16_t)col); /* 0x0B4CCE..0x0B4CD0 */
    idx = (uint16_t)(idx << 4);                     /* 0x0B4CD2 */
    r->d[1] = set_word(r->d[1], (uint16_t)col);
    r->d[2] = set_word(r->d[2], idx);
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)idx; /* 0x0B4CD4..0x0B4CD6 */
    r->d[5] = rd32(m, r->a[7]);                     /* 0x0B4CD8 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B4CDC rts */
    return 0;
}

/* partial 0x0B1494: look up neighbor cell color D1.b in direction D0.b around A1 */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint32_t tbl;
    int16_t dir;
    int8_t c, row;

    push_long(m, r, r->a[1]);                       /* 0x0B1494 movem.l d0/d2/a1,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[0]);

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {      /* 0x0B1498 */
        tbl = ((rd8(m, a1 + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
    } else {
        tbl = ((rd8(m, a1 + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
    }
    r->a[2] = tbl;

    dir = (int16_t)(int8_t)r->d[0];                 /* 0x0B14C2 */
    r->d[0] = set_word(r->d[0], (uint16_t)dir);
    c = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1 + 4u));
    row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1 + 5u));
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)c;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)row;

    if ((uint8_t)row < 0x0Fu && row >= 0 && c >= 0 && (uint8_t)c < rd8(m, 0x0041F828u)) {
        push_long(m, r, 0x000B14EEu);
        sub_0B4CBE(m, r);
        r->a[2] = r->a[1];
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, r->a[2] + 2u);
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0B497A: draw aim guide dots when guide power-up active */
static int sub_0B497A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2;
    uint16_t m72 = rd16(m, 0x0041F772u);
    uint32_t d0, d1;
    uint16_t cnt1, cnt0, d3w, x, y;
    uint8_t ang, b2;

    if ((rd8(m, 0x0041F838u) & 0x80u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, 0x0040AFE4u) == 0u && m72 != 1u && m72 != 2u) {
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a0) & 0x80u) == 0u || (rd8(m, a0) & 0x08u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    b2 = rd8(m, a0 + 0x10u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b2;
    if (b2 != rd8(m, a0 + 0x15u)) {
        uint16_t d0w;
        uint32_t d0l;
        wr8(m, a0 + 0x15u, b2);
        push_long(m, r, 0x000B49C8u);
        sub_0B3CC6(m, r);
        d0w = rd16(m, 0x0041F78Cu);
        wr16(m, a0 + 0xB8u, d0w);
        d0l = rd32(m, 0x0041F694u);
        r->d[0] = d0l;
        wr32(m, a0 + 0xBCu, d0l);
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xB8u));
    wr16(m, a0 + 0xBAu, (uint16_t)r->d[0]);

    push_long(m, r, r->a[4]);
    push_long(m, r, r->a[3]);
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);

    ang = rd8(m, a0 + 0x10u);
    if ((int8_t)ang >= 0) {
        int16_t off0 = (int16_t)(int8_t)(0x40u - ang) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0);
    } else {
        int16_t off0 = (int16_t)(int8_t)(ang + 0x40u) * 4;
        int16_t off1 = (int16_t)(off0 - 0x100);
        d1 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off1) | 0x80000000u;
        d0 = rd32(m, 0x0000A65Cu + (uint32_t)(int32_t)off0) | 0x80000000u;
    }

    a2 = 0x0041CC10u;
    wr32(m, a2 + 0x20u, d0);
    wr32(m, a2 + 0x28u, 0u);
    wr32(m, a2 + 0x24u, d1);
    wr32(m, a2 + 0x2Cu, 0u);
    wr8(m, a2, 0x80u);
    wr8(m, a2 + 1u, 0u);
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x0Cu));
    wr16(m, a2 + 0x0Eu, rd16(m, a0 + 0x0Eu));
    wr8(m, a0 + 0x88u, 0u);
    wr8(m, a0 + 0x89u, 0u);

    r->d[0] = d0;
    r->d[1] = 0x0000000Fu;
    r->a[1] = 0x0000A65Cu;
    r->a[2] = a2;

    for (cnt1 = 15u; ; cnt1--) {
        push_long(m, r, r->d[1]);
        if (rd8(m, a0 + 0x89u) == 0u) {
            wr8(m, a0 + 0x89u, 1u);
            cnt0 = (uint16_t)((rd16(m, 0x0041F84Cu) >> 2) & 0x0Eu);
        } else {
            cnt0 = 15u;
        }
        r->d[0] = set_word(r->d[0], cnt0);

        for (;;) {
            push_long(m, r, r->a[2]);
            push_long(m, r, r->a[0]);
            push_long(m, r, r->d[0]);
            r->a[0] = a2;
            push_long(m, r, 0x000B4A9Eu);
            sub_0B4EBE(m, r);
            push_long(m, r, 0x000B4AA2u);
            sub_0B39F8(m, r);
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->a[0] = rd32(m, r->a[7] + 4u);
            r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;

            wr16(m, a0 + 0xBAu, (uint16_t)(rd16(m, a0 + 0xBAu) - 1u));
            if (rd16(m, a0 + 0xBAu) == 0u) {
                r->d[1] = rd32(m, r->a[7]);
                r->a[7] += 4u;
                goto pop_all;
            }
            cnt0 = (uint16_t)(cnt0 - 1u);
            if (cnt0 == 0xFFFFu) {
                r->d[0] = set_word(r->d[0], 0xFFFFu);
                break;
            }
            r->d[0] = set_word(r->d[0], cnt0);
        }

        if (rd8(m, a0 + 0x88u) < 2u) {
            wr8(m, a0 + 0x88u, (uint8_t)(rd8(m, a0 + 0x88u) + 1u));
        } else {
            uint8_t c2 = rd8(m, a0 + 2u);
            push_long(m, r, r->a[2]);
            push_long(m, r, r->d[1]);
            if (rd16(m, 0x0041F78Cu) != 0x2000u) {
                if (c2 == 0x21u || c2 == 0x22u) {
                    r->a[1] = rd32(m, 0x0041F694u);
                    r->d[0] &= 0xFFFFFF00u;
                    for (;;) {
                        push_long(m, r, 0x000B4AF2u);
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] < 9u) {
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) {
                            break;
                        }
                    }
                    if (c2 == 0x21u || c2 == 0x22u) {
                        d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                        goto got_col;
                    }
                } else {
                    r->a[1] = rd32(m, 0x0041F694u);
                    r->d[0] &= 0xFFFFFF00u;
                    for (;;) {
                        push_long(m, r, 0x000B4B32u);
                        sub_0B1494(m, r);
                        if ((uint8_t)r->d[1] == c2) {
                            d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
                            goto got_col;
                        }
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(r->d[0] + 1u);
                        if ((uint8_t)r->d[0] >= 6u) {
                            break;
                        }
                    }
                }
            }
            if (c2 == 0x21u || c2 == 0x22u) {
                d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
            } else {
                d3w = (uint16_t)((int16_t)(int8_t)(c2 - 1u) + 0x0108u);
            }
got_col:
            r->d[3] = set_word(r->d[3], d3w);
            r->d[1] = rd32(m, r->a[7] + 0u);
            r->a[2] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;

            x = (uint16_t)(rd16(m, a2 + 0x0Cu) + rd16(m, 0x0041F784u) + 6u);
            y = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F786u) + 6u);
            r->d[1] = set_word(r->d[1], x);
            r->d[2] = set_word(r->d[2], y);
            push_word(m, r, 0u);
            push_word(m, r, d3w);
            push_word(m, r, y);
            push_word(m, r, x);
            push_word(m, r, 0u);
            push_long(m, r, 0x0001C93Eu);
            push_long(m, r, 0x000B4BBAu);
            Pb_002A70(m, r);
            r->a[7] += 14u;
        }

        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        if (cnt1 == 0u) {
            r->d[1] = set_word(r->d[1], 0xFFFFu);
            break;
        }
        r->d[1] = set_word(r->d[1], (uint16_t)(cnt1 - 1u));
    }

pop_all:
    r->d[0] = rd32(m, r->a[7] + 0u);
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
    r->a[7] += 4u;
    return 0;
}

/* 0x0ACFDA P2 helper (workaround for pbobble3/src/pb_0ACFDA.c:191 passing flip=1 instead of 0 on 0x0AD22A/0x0AD2BE). */
static int sub_0ACFDA_ae008(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0, d1;

    r->a[7] -= 16u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);

    d0 = (uint16_t)(r->d[0] + rd16(m, 0x0041F784u));
    d1 = (uint16_t)(r->d[1] + rd16(m, 0x0041F786u));
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, (uint16_t)r->d[3]);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, d1);
    push_word(m, r, d0);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AE02Cu);
    if (Pb_002A70(m, r) < 0) return -1;
    r->a[7] += 14u;

    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae0be(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u);
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_ae092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = rd32(m, 0x000C80DCu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[2] * 4));
    uint16_t d2w = rd16(m, a1);

    r->d[2] = (d2w == 0xFFFFu)
        ? (uint32_t)(uint16_t)((uint16_t)rd8(m, a0 + 2u) - 1u + 0x0108u)
        : set_word(r->d[2], d2w);
    r->a[1] = rd32(m, a1 + 4u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4));
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_flip(const f3mem_t *m, f3regs_t *r, uint8_t flip, uint32_t ret_addr)
{
    push_long(m, r, r->d[3]);
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | flip;
    push_long(m, r, ret_addr);
    if (sub_0ACFDA_ae008(m, r) < 0) return -1;
    r->d[3] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;
    return 0;
}

static int sub_0ACFDA_p2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t d0w, d2w;
    uint8_t d3b;
    uint32_t a2;

    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    /* 0x0ACFF4 */
    push_long(m, r, 0x000ACFE2u);
    r->d[0] = set_word(r->d[0], 0x0008u);
    r->d[1] = set_word(r->d[1], 0x009Du);
    r->d[2] = set_word(r->d[2], (rd16(m, 0x0041F76Eu) == 1u) ? 0x002Bu : 0x001Bu);
    push_long(m, r, 0x000AD014u);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD01Au);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD01C (P2: 41F83E bit 7 set) */
    push_long(m, r, 0x000ACFE6u);
    a2 = 0x000AD0BAu + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 3);
    r->a[2] = a2;
    d3b = (uint8_t)(rd8(m, a0 + 0x10u) + 0x40u);
    while (d3b >= 9u) d3b = (uint8_t)(d3b - 9u);
    r->d[3] = set_word(r->d[3], (uint16_t)(int16_t)(int8_t)d3b);
    r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a2 + 6u) + 1u));
    push_long(m, r, 0x000AD09Cu);
    sub_0ACFDA_ae092(m, r);
    d0w = rd16(m, a2 + 2u);
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 4u));
    push_long(m, r, 0x000AD0B8u);
    if (sub_0ACFDA_flip(m, r, 1u, 0x000ADFFEu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD1AC (P2: 41F83E bit 7 set -> jsr $adfe2, flip = 0) */
    push_long(m, r, 0x000ACFEAu);
    a2 = 0x000AD232u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0014u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00AEu);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD22Au);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD230u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    /* 0x0AD240 (P2: 41F83E bit 7 set -> jsr $adfe2, flip = 0) */
    push_long(m, r, 0x000ACFEEu);
    a2 = 0x000AD2C6u + (uint32_t)(int32_t)(int16_t)(((mode == 2u || mode == 3u) ? rd16(m, 0x0041F77Cu) : rd16(m, 0x0041F782u)) << 1);
    r->a[2] = a2;
    d0w = 0x0018u;
    if (rd16(m, 0x0041F76Eu) == 1u) d0w = (uint16_t)(d0w + 0x0048u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], 0x00C6u);
    d2w = (uint16_t)(rd16(m, a2) + 1u);
    r->d[2] = set_word(r->d[2], d2w);
    push_long(m, r, 0x000AD2BEu);
    sub_0ACFDA_ae0be(m, r);
    push_long(m, r, 0x000AD2C4u);
    if (sub_0ACFDA_flip(m, r, 0u, 0x000ADFEAu) < 0) return -1;
    r->a[7] += 4u;

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0ABBF2: wrapper calling Pb_0AE492 directly instead of pb_0ABBF2's stale internal helper. */
static int sub_0ABBF2_wrap(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d2 = (uint32_t)rd8(m, a0 + 0x56u);
    int rc;

    r->d[2] = d2;
    if ((uint8_t)d2 != rd8(m, a0 + 0x57u)) {
        if (rd8(m, a0 + 0x3Fu) == 5u && (uint8_t)d2 >= 2u && (uint8_t)d2 < 5u) {
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x01u));
            wr8(m, a0 + 0xC8u, 0u);
            wr8(m, a0 + 0xC9u, 0u);
            wr8(m, a0 + 0xCAu, 0u);
        }
        wr8(m, a0 + 0x57u, (uint8_t)d2);
        wr8(m, a0 + 0x58u, 0u);
        wr8(m, a0 + 0x59u, 0u);
        wr8(m, a0 + 0x5Cu, 0u);
        wr8(m, a0 + 0x5Du, 0u);
        wr8(m, a0 + 0xC4u, 0u);
        wr8(m, a0 + 0xC5u, 0u);
        wr8(m, a0 + 0xC6u, 0u);
        wr8(m, a0 + 0xC7u, 0u);
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a0 + 6u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a0 + 7u);
    wr8(m, a0 + 6u, rd8(m, a0 + 0x58u));
    wr8(m, a0 + 7u, rd8(m, a0 + 0x59u));

    push_long(m, r, 0x000ABC68u);
    if ((rc = Pb_0AE492(m, r)) < 0) return rc;

    wr8(m, a0 + 0x58u, rd8(m, a0 + 6u));
    wr8(m, a0 + 0x59u, rd8(m, a0 + 7u));
    wr8(m, a0 + 6u, (uint8_t)(r->d[0] & 0xFFu));
    wr8(m, a0 + 7u, (uint8_t)(r->d[1] & 0xFFu));

    if ((rd8(m, a0) & 0x04u) != 0u) {
        uint8_t st = rd8(m, a0 + 0x56u);
        if (st != 8u && st != 9u && st != 10u) {
            if ((rd8(m, 0x0041F83Eu) & 0x02u) != 0u) {
                wr8(m, a0 + 0x56u, 7u);
            } else if (rd16(m, 0x0041F76Cu) == 1u) {
                wr8(m, a0 + 0x56u, 1u);
            } else {
                uint8_t b = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) ? rd8(m, 0x0041F83Cu) : rd8(m, 0x0041F83Du);
                wr8(m, a0 + 0x56u, ((b & 0x02u) != 0u) ? 6u : 1u);
            }
        }
    }

    r->a[7] += 4u;
    return 0;
}

/* partial 0x0AA012: handle w772 == 0x0A where Pb_0AA012 returns -1, else delegate to Pb_0AA012. */
static int sub_0AA012_wrap(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd16(m, 0x0041F772u) != 0x000Au) {
        return Pb_0AA012(m, r);
    }

    r->a[7] -= 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (rd16(m, 0x0041F76Cu) == 3u) {
        wr16(m, 0x0040AF9Cu, 0x0018u);
        push_long(m, r, 0x000AA120u);
        if ((rc = Pb_08D282(m, r)) < 0) return rc;
    } else {
        wr16(m, 0x0040AF9Cu, 0x0028u);
        push_long(m, r, 0x000AA132u);
        if ((rc = Pb_08D282(m, r)) < 0) return rc;
        if (rd16(m, 0x001FFFFEu) == 2u) {
            r->d[2] = set_word(r->d[2], 0x0070u);
            r->d[1] = set_word(r->d[1], 0x0090u);
            r->a[1] = 0x000AA38Au;
            push_long(m, r, 0x000AA14Eu);
            if ((rc = Pb_0A9BF8(m, r)) < 0) return rc;
        } else {
            uint16_t d0w = 0u, d1w = 0x0060u, d2w = 0x0068u, d3w = 0x0130u;
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
            r->d[3] = set_word(r->d[3], d3w);
            while (d0w < 8u) {
                r->a[7] -= 16u;
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, r->d[1]);
                wr32(m, r->a[7] + 8u, r->d[2]);
                wr32(m, r->a[7] + 12u, r->d[3]);
                r->a[1] = 0x000AA62Au;
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[1] + d0w);
                r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
                push_long(m, r, 0x000AA174u);
                if ((rc = Pb_0A9326(m, r)) < 0) return rc;
                r->d[0] = rd32(m, r->a[7] + 0u);
                r->d[1] = rd32(m, r->a[7] + 4u);
                r->d[2] = rd32(m, r->a[7] + 8u);
                r->d[3] = rd32(m, r->a[7] + 12u);
                r->a[7] += 16u;
                push_word(m, r, 0u);
                push_word(m, r, (uint16_t)r->d[3]);
                push_word(m, r, (uint16_t)r->d[2]);
                push_word(m, r, (uint16_t)r->d[1]);
                push_word(m, r, 0u);
                push_long(m, r, r->a[1]);
                push_long(m, r, 0x000AA18Eu);
                if ((rc = Pb_002A70(m, r)) < 0) return rc;
                r->a[7] += 14u;
                d1w = (uint16_t)(r->d[1] + 0x10u);
                d0w = (uint16_t)(r->d[0] + 1u);
                r->d[1] = set_word(r->d[1], d1w);
                r->d[0] = set_word(r->d[0], d0w);
            }
        }
        r->d[1] = set_word(r->d[1], 0x0090u);
        r->d[2] = set_word(r->d[2], 0x0090u);
        r->d[3] = set_word(r->d[3], 0x0124u);
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[1]);
        wr32(m, r->a[7] + 4u, r->d[2]);
        wr32(m, r->a[7] + 8u, r->d[3]);
        {
            int16_t off = (int16_t)(int8_t)rd8(m, 0x0041F85Bu);
            r->a[1] = 0x000AA634u;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[1] + (uint32_t)(int32_t)off);
        }
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 3u;
        push_long(m, r, 0x000AA1CAu);
        if ((rc = Pb_0A9326(m, r)) < 0) return rc;
        r->d[1] = rd32(m, r->a[7] + 0u);
        r->d[2] = rd32(m, r->a[7] + 4u);
        r->d[3] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        push_word(m, r, 0u);
        push_word(m, r, (uint16_t)r->d[3]);
        push_word(m, r, (uint16_t)r->d[2]);
        push_word(m, r, (uint16_t)r->d[1]);
        push_word(m, r, 0u);
        push_long(m, r, r->a[1]);
        push_long(m, r, 0x000AA1E4u);
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;
    }

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;
    return 0;
}

/* partial 0x0A8F18 (0x0A8F2C branch when 0x41F772 != 1 && != 2; Pb_0A8F18 returns -1 there). */
static int sub_0A8F2C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A8F30u); if ((rc = Pb_0A9216(m, r)) < 0) return rc; /* 0x0A8F2C */
    push_long(m, r, 0x000A8F36u);
    if ((rd8(m, 0x0041F83Eu) & 0x80u) == 0u) {
        if ((rc = Pb_0ACFDA(m, r)) < 0) return rc; /* 0x0A8F30 */
    } else {
        if ((rc = sub_0ACFDA_p2(m, r)) < 0) return rc; /* 0x0A8F30 */
    }
    push_long(m, r, 0x000A8F3Au); if ((rc = Pb_0AD0EC(m, r)) < 0) return rc; /* 0x0A8F36 */
    push_long(m, r, 0x000A8F40u); if ((rc = Pb_0ABCE6(m, r)) < 0) return rc; /* 0x0A8F3A */
    push_long(m, r, 0x000A8F46u); if ((rc = sub_0B497A(m, r)) < 0) return rc; /* 0x0A8F40 */
    push_long(m, r, 0x000A8F4Cu); if ((rc = Pb_0ABDAE(m, r)) < 0) return rc; /* 0x0A8F46 */
    push_long(m, r, 0x000A8F52u); if ((rc = Pb_0ACD18(m, r)) < 0) return rc; /* 0x0A8F4C */
    push_long(m, r, 0x000A8F58u); if ((rc = Pb_0ACFB6(m, r)) < 0) return rc; /* 0x0A8F52 */
    push_long(m, r, 0x000A8F5Eu); if ((rc = Pb_0AD2D4(m, r)) < 0) return rc; /* 0x0A8F58 */
    push_long(m, r, 0x000A8F64u); if ((rc = sub_0ABBF2_wrap(m, r)) < 0) return rc; /* 0x0A8F5E */
    push_long(m, r, 0x000A8F6Au); if ((rc = Pb_0AD526(m, r)) < 0) return rc; /* 0x0A8F64 */
    push_long(m, r, 0x000A8F70u); if ((rc = Pb_0AFA34(m, r)) < 0) return rc; /* 0x0A8F6A */
    push_long(m, r, 0x000A8F76u); if ((rc = Pb_0A9F80(m, r)) < 0) return rc; /* 0x0A8F70 */
    r->a[7] += 4u;                                  /* 0x0A8F76 rts */
    return 0;
}

int Pb_0A2342(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd16(m, 0x0041F76Cu) == 3u) {               /* 0x0A2342..0x0A234A cmpi.w #$3, $41f76c.l ; bne.w $a2426 */
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A234E..0x0A2356 cmpi.b #$1, $41f85e.l ; bne.b $a23be */
            if ((rd8(m, 0x0041F83Cu) & 0x10u) != 0u) { /* 0x0A2358..0x0A2360 btst.b #$4, $41f83c.l ; bne.w $a2572 */
                wr16(m, 0x0041F772u, 0x001Fu);      /* 0x0A2572 move.w #$1f, $41f772.l */
                push_long(m, r, 0x000A257Eu);       /* 0x0A257A bsr.w $a3122 */
                if ((rc = sub_0A3122(m, r)) < 0) return rc;
                goto tail_0A2B0C;                   /* 0x0A257E bra.b $a256e */
            }
            r->a[7] -= 16u;                         /* 0x0A2364 movem.l d0-d1/a0-a1, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->a[0]);
            wr32(m, r->a[7] + 12u, r->a[1]);
            /* 0x0A2368..0x0A23B6 */
            if ((rc = send_player_packets(m, r, 0x00413410u, 0u,
                                          0x000A2386u, 0x000A238Cu, 0x000A2398u,
                                          0x000A23AAu, 0x000A23B6u)) < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A23B8 movem.l (a7)+, d0-d1/a0-a1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[0] = rd32(m, r->a[7] + 8u);
            r->a[1] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
            /* 0x0A23BC bra.b $a2422 ; 0x0A2422 bra.w $a24ce */
        } else {
            if ((rd8(m, 0x0041F83Du) & 0x10u) != 0u) { /* 0x0A23BE..0x0A23C6 btst.b #$4, $41f83d.l ; bne.w $a2572 */
                wr16(m, 0x0041F772u, 0x001Fu);      /* 0x0A2572 move.w #$1f, $41f772.l */
                push_long(m, r, 0x000A257Eu);       /* 0x0A257A bsr.w $a3122 */
                if ((rc = sub_0A3122(m, r)) < 0) return rc;
                goto tail_0A2B0C;                   /* 0x0A257E bra.b $a256e */
            }
            r->a[7] -= 16u;                         /* 0x0A23CA movem.l d0-d1/a0-a1, -(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->a[0]);
            wr32(m, r->a[7] + 12u, r->a[1]);
            /* 0x0A23CE..0x0A241C */
            if ((rc = send_player_packets(m, r, 0x00413510u, 1u,
                                          0x000A23ECu, 0x000A23F2u, 0x000A23FEu,
                                          0x000A2410u, 0x000A241Cu)) < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x0A241E movem.l (a7)+, d0-d1/a0-a1 */
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->a[0] = rd32(m, r->a[7] + 8u);
            r->a[1] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
            /* 0x0A2422 bra.w $a24ce */
        }
    } else {
        r->a[7] -= 16u;                             /* 0x0A2426 movem.l d0-d1/a0-a1, -(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);
        wr32(m, r->a[7] + 8u, r->a[0]);
        wr32(m, r->a[7] + 12u, r->a[1]);
        /* 0x0A242A..0x0A24C8 */
        if ((rc = send_player_packets(m, r, 0x00413410u, 0u,
                                      0x000A2448u, 0x000A244Eu, 0x000A245Au,
                                      0x000A246Cu, 0x000A2478u)) < 0) return rc;
        if ((rc = send_player_packets(m, r, 0x00413510u, 1u,
                                      0x000A2498u, 0x000A249Eu, 0x000A24AAu,
                                      0x000A24BCu, 0x000A24C8u)) < 0) return rc;
        r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0A24CA movem.l (a7)+, d0-d1/a0-a1 */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[0] = rd32(m, r->a[7] + 8u);
        r->a[1] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;
    }

    push_long(m, r, 0x000A24D2u);                   /* 0x0A24CE bsr.w $a13a8 */
    if ((rc = sub_0A13A8(m, r)) < 0) return rc;

    if (rd8(m, 0x0040796Eu) == 0u) {                /* 0x0A24D2..0x0A24D8 tst.b $40796e.l ; bne.b $a24fa */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A24DA clr.w $41f7da.l */
        wr16(m, 0x0041F774u, 0u);                   /* 0x0A24E0 clr.w $41f774.l */
        wr16(m, 0x0041F772u, 0x000Bu);              /* 0x0A24E6 move.w #$b, $41f772.l */
        wr8(m, 0x00407B90u, 0u);                    /* 0x0A24EE clr.b $407b90.l */
        push_long(m, r, 0x000A24F8u);               /* 0x0A24F4 bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) return rc;
        /* 0x0A24F8 bra.b $a256e */
    } else {
        wr8(m, 0x0041F85Bu, 9u);                    /* 0x0A24FA move.b #$9, $41f85b.l */
        wr8(m, 0x0041F85Cu, 0x45u);                 /* 0x0A2502 move.b #$45, $41f85c.l */
        wr16(m, 0x0041F774u, 0u);                   /* 0x0A250A clr.w $41f774.l */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A2510 clr.w $41f7da.l */
        wr8(m, 0x0041F875u, 0u);                    /* 0x0A2516 clr.b $41f875.l */
        wr8(m, 0x0041F873u, rd8(m, 0x0041F85Eu));   /* 0x0A251C move.b $41f85e.l, $41f873.l */
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A2526..0x0A252E cmpi.b #$1, $41f85e.l ; bne.b $a2538 */
            r->a[0] = 0x00413410u;                  /* 0x0A2530 lea.l $413410.l, a0 ; 0x0A2536 bra.b $a253e */
        } else {
            r->a[0] = 0x00413510u;                  /* 0x0A2538 lea.l $413510.l, a0 */
        }
        {
            uint8_t d0b = rd8(m, r->a[0] + 0x3Fu);  /* 0x0A253E move.b $3f(a0), d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            wr8(m, 0x0041F874u, d0b);               /* 0x0A2542 move.b d0, $41f874.l */
        }
        wr16(m, 0x0041F772u, 0x000Au);              /* 0x0A2548 move.w #$a, $41f772.l */
        wr8(m, 0x0041F87Cu, rd8(m, 0x0041F85Eu));   /* 0x0A2550 move.b $41f85e.l, $41f87c.l */
        wr8(m, 0x0041F85Fu, 0u);                    /* 0x0A255A clr.b $41f85f.l */
        wr8(m, 0x0040AFCAu, 0u);                    /* 0x0A2560 clr.b $40afca.l */
        wr16(m, 0x0041F7F2u, 0x00BAu);              /* 0x0A2566 move.w #$ba, $41f7f2.l */
    }

tail_0A2B0C:
    /* 0x0A256E bra.w $a2b0c */
    push_long(m, r, 0x000A2B12u); if ((rc = Pb_0A905C(m, r)) < 0) return rc; /* 0x0A2B0C */
    push_long(m, r, 0x000A2B18u); if ((rc = Pb_0A81E8(m, r)) < 0) return rc; /* 0x0A2B12 */
    push_long(m, r, 0x000A2B1Eu); if ((rc = Pb_0AFEA6(m, r)) < 0) return rc; /* 0x0A2B18 */
    push_long(m, r, 0x000A2B24u); if ((rc = Pb_0B5072(m, r)) < 0) return rc; /* 0x0A2B1E */
    push_long(m, r, 0x000A2B2Au); if ((rc = Pb_0B2362(m, r)) < 0) return rc; /* 0x0A2B24 */
    push_long(m, r, 0x000A2B30u);
    if (rd16(m, 0x0041F772u) == 1u || rd16(m, 0x0041F772u) == 2u) {
        if ((rc = Pb_0A8F18(m, r)) < 0) return rc; /* 0x0A2B2A */
    } else {
        if ((rc = sub_0A8F2C(m, r)) < 0) return rc; /* 0x0A2B2A */
    }
    push_long(m, r, 0x000A2B36u); if ((rc = Pb_0B462E(m, r)) < 0) return rc; /* 0x0A2B30 */
    push_long(m, r, 0x000A2B3Cu); if ((rc = Pb_0A8436(m, r)) < 0) return rc; /* 0x0A2B36 */
    push_long(m, r, 0x000A2B42u); if ((rc = Pb_0A829E(m, r)) < 0) return rc; /* 0x0A2B3C */
    push_long(m, r, 0x000A2B48u); if ((rc = Pb_0AFEA6(m, r)) < 0) return rc; /* 0x0A2B42 */
    push_long(m, r, 0x000A2B4Eu); if ((rc = Pb_0B5096(m, r)) < 0) return rc; /* 0x0A2B48 */
    push_long(m, r, 0x000A2B54u); if ((rc = Pb_0B2362(m, r)) < 0) return rc; /* 0x0A2B4E */
    push_long(m, r, 0x000A2B5Au);
    if (rd16(m, 0x0041F772u) == 1u || rd16(m, 0x0041F772u) == 2u) {
        if ((rc = Pb_0A8F18(m, r)) < 0) return rc; /* 0x0A2B54 */
    } else {
        if ((rc = sub_0A8F2C(m, r)) < 0) return rc; /* 0x0A2B54 */
    }
    push_long(m, r, 0x000A2B60u); if ((rc = Pb_0B462E(m, r)) < 0) return rc; /* 0x0A2B5A */
    push_long(m, r, 0x000A2B66u); if ((rc = Pb_0A8474(m, r)) < 0) return rc; /* 0x0A2B60 */
    push_long(m, r, 0x000A2B6Cu); if ((rc = sub_0AA012_wrap(m, r)) < 0) return rc; /* 0x0A2B66 */
    push_long(m, r, 0x000A2B72u); if ((rc = Pb_0AADEC(m, r)) < 0) return rc; /* 0x0A2B6C */
    push_long(m, r, 0x000A2B76u); if ((rc = Pb_0A2D66(m, r)) < 0) return rc; /* 0x0A2B72 */

    r->a[7] += 4u;                                  /* 0x0A2B76 rts */
    return 0;
}
