/* ROM 0x0A1D8A: handle player-drop / round-over countdown and transition to state 0x13, 0x1E, 0x26, or 0x00 via 0x0A1AB6. */
#include "pb_auto.h"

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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6..0x003EBA */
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

/* ROM 0x003E00: stop/release sound entry arg0 via table A5-0x1B5C and C00480 ring. */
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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        /* 0x003E42 (no capture reaches it yet, not counted) */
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
        r->a[7] += 4u;                              /* 0x003EAA (no capture reaches it yet, not counted) rts */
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

    push_word(m, r, (uint16_t)snd);                 /* 0x0A312C move.w $41f7f2.l, -(a7) */
    push_long(m, r, 0x000A3138u);                   /* 0x0A3132 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0A3138 lea.l $2(a7), a7 */
    r->a[7] += 4u;                                  /* 0x0A3120 rts */
    return 0;
}

int Pb_0A1D8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    int rc;

    if (rd16(m, 0x0041F76Cu) == 3u) {               /* 0x0A1D8A..0x0A1D92 cmpi.w #$3, $41f76c.l ; bne.w $a1e78 */
        push_long(m, r, 0x000A1D9Au);               /* 0x0A1D96 bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) return rc;

        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A1D9A..0x0A1DA2 cmpi.b #$1, $41f85e.l ; bne.b $a1e20 */
            uint16_t w76 = (uint16_t)(rd16(m, 0x0041F776u) + 1u);
            uint8_t b59 = (uint8_t)(rd8(m, 0x0041F859u) + 1u);
            wr16(m, 0x0041F776u, w76);              /* 0x0A1DA4 addi.w #$1, $41f776.l */
            wr8(m, 0x0041F859u, b59);               /* 0x0A1DAC addi.b #$1, $41f859.l */
            if (w76 == 9u) {                        /* 0x0A1DB4..0x0A1DBC cmpi.w #$9, $41f776.l ; beq.w $a1e78 */
                goto L_A1E78;
            }
            wr16(m, 0x0041F772u, 0x0013u);          /* 0x0A1DC0 move.w #$13, $41f772.l */
            if (rd16(m, 0x0040B05Cu) == 0u) {       /* 0x0A1DC8..0x0A1DD0 cmpi.w #$0, $40b05c.l ; bne.b $a1df0 */
                if (b59 < 3u) {                     /* 0x0A1DD2..0x0A1DDA cmpi.b #$3, $41f859.l ; bcs.w $a1ee4 */
                    goto L_A1EE4;
                }
                wr16(m, 0x0041F776u, 2u);           /* 0x0A1DDE move.w #$2, $41f776.l */
                wr8(m, 0x0041F859u, 2u);            /* 0x0A1DE6 move.b #$2, $41f859.l */
                goto L_A1DFC;                       /* 0x0A1DEE bra.b $a1dfc */
            }
            if (b59 < 0x0Au) {                      /* 0x0A1DF0..0x0A1DF8 cmpi.b #$a, $41f859.l ; bcs.w $a1ee4 */
                goto L_A1EE4;
            }
            goto L_A1DFC;
        } else {
            uint16_t w76 = (uint16_t)(rd16(m, 0x0041F776u) + 1u);
            uint8_t b58 = (uint8_t)(rd8(m, 0x0041F858u) + 1u);
            wr16(m, 0x0041F776u, w76);              /* 0x0A1E20 addi.w #$1, $41f776.l */
            wr8(m, 0x0041F858u, b58);               /* 0x0A1E28 addi.b #$1, $41f858.l */
            if (w76 == 9u) {                        /* 0x0A1E30..0x0A1E38 cmpi.w #$9, $41f776.l ; beq.w $a1e78 */
                goto L_A1E78;
            }
            wr16(m, 0x0041F772u, 0x0013u);          /* 0x0A1E3C move.w #$13, $41f772.l */
            if (rd16(m, 0x0040B05Cu) == 0u) {       /* 0x0A1E44..0x0A1E4C cmpi.w #$0, $40b05c.l ; bne.b $a1e6c */
                if (b58 < 3u) {                     /* 0x0A1E4E..0x0A1E56 cmpi.b #$3, $41f858.l ; bcs.w $a1ee4 */
                    goto L_A1EE4;
                }
                wr16(m, 0x0041F776u, 2u);           /* 0x0A1E5A move.w #$2, $41f776.l */
                wr8(m, 0x0041F858u, 2u);            /* 0x0A1E62 move.b #$2, $41f858.l */
                goto L_A1DFC;                       /* 0x0A1E6A bra.b $a1dfc */
            }
            if (b58 < 0x0Au) {                      /* 0x0A1E6C..0x0A1E74 cmpi.b #$a, $41f858.l ; bcs.b $a1ee4 */
                goto L_A1EE4;
            }
            goto L_A1DFC;                           /* 0x0A1E76 bra.b $a1dfc */
        }

L_A1DFC:
        push_long(m, r, 0x000A1E00u);               /* 0x0A1DFC bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) return rc;
        wr16(m, 0x0041F7F2u, 0x00B4u);              /* 0x0A1E00 move.w #$b4, $41f7f2.l */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A1E08 clr.w $41f7da.l */
        wr16(m, 0x0041F774u, 0u);                   /* 0x0A1E0E clr.w $41f774.l */
        wr16(m, 0x0041F772u, 0x001Eu);              /* 0x0A1E14 move.w #$1e, $41f772.l */
        r->a[7] = sp;
        /* 0x0A1E1C..0x0A1F00 bra.w $a1ab6: captured with F3_EXIT=0A1AB6 F3_INJECT_ABORT=1, SP stays at entry_SP */
        return 0;
    }

L_A1E78:
    if (rd8(m, 0x0041F85Eu) == 3u) {                /* 0x0A1E78..0x0A1E80 cmpi.b #$3, $41f85e.l ; beq.w $a1ed8 */
        push_long(m, r, 0x000A1EDCu);               /* 0x0A1ED8 bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) return rc;
        wr16(m, 0x0041F772u, 0u);                   /* 0x0A1EDC move.w #$0, $41f772.l */
        goto L_A1EE4;
    }

    {
        uint32_t a0, a1;
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A1E84..0x0A1EA0 */
            a0 = 0x00413410u;
            a1 = 0x00413510u;
        } else {
            a0 = 0x00413510u;
            a1 = 0x00413410u;
        }
        r->a[0] = a0;
        r->a[1] = a1;
        wr8(m, a1 + 0x56u, 0x0Au);                  /* 0x0A1EA6 move.b #$a, $56(a1) */
        wr8(m, a1 + 6u, 0u);                        /* 0x0A1EAC clr.b $6(a1) */
        wr8(m, a1 + 7u, 0u);                        /* 0x0A1EB0 clr.b $7(a1) */
        wr8(m, a0 + 0x56u, 5u);                     /* 0x0A1EB4 move.b #$5, $56(a0) */
        wr8(m, a0 + 6u, 0u);                        /* 0x0A1EBA clr.b $6(a0) */
        wr8(m, a0 + 7u, 0u);                        /* 0x0A1EBE clr.b $7(a0) */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A1EC2 clr.w $41f7da.l */
        push_long(m, r, 0x000A1ECCu);               /* 0x0A1EC8 bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) return rc;
        wr16(m, 0x0041F772u, 0x0026u);              /* 0x0A1ECC move.w #$26, $41f772.l */
        r->a[7] = sp;
        /* 0x0A1ED4 bra.w $a1ab6: captured with F3_EXIT=0A1AB6 F3_INJECT_ABORT=1, SP stays at entry_SP */
        return 0;
    }

L_A1EE4:
    r->a[0] = 0x00413410u;                          /* 0x0A1EE4 lea.l $413410.l, a0 */
    wr32(m, 0x0041F6B0u, rd32(m, 0x00413410u + 0x78u)); /* 0x0A1EEA move.l $78(a0), $41f6b0.l */
    r->a[0] = 0x00413510u;                          /* 0x0A1EF2 lea.l $413510.l, a0 */
    wr32(m, 0x0041F6B4u, rd32(m, 0x00413510u + 0x78u)); /* 0x0A1EF8 move.l $78(a0), $41f6b4.l */
    r->a[7] = sp;
    /* 0x0A1F00 bra.w $a1ab6: captured with F3_EXIT=0A1AB6 F3_INJECT_ABORT=1, SP stays at entry_SP */
    return 0;
}
