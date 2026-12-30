/* ROM 0x0A1B84: tick join-in handler via 0x098804 and, when RAM_40B0CE is set, stop sound via 0x0A3122 and clear RAM_41F772. */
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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6-0x003EBA move.w $480(a1), d1 ; lsr.w #$1, d1 */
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
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E-0x003E12 move.w $480(a1), d1 ; lsr.w #$1, d1 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 movea.l (a0, d0.w * 4), a0 */
    d0w = rd8(m, a0);                               /* 0x003E1C-0x003E1E moveq #$0, d0 ; move.b (a0)+, d0 */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 move.w $3e38(pc, d0.w*2), d0 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu); /* 0x003E42-0x003E46 */
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003E4A lea.l -$1b54(a5), a2 */
        uint8_t d2b = rd8(m, a2 + ch);              /* 0x003E4E move.b (a2, d0.w), d2 */

        r->d[0] = (uint32_t)ch;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {                            /* 0x003E52 beq.b $3e78 */
            wr8(m, a2 + ch, 0u);                    /* 0x003E54 clr.b (a2, d0.w) */

            a2 = a5 - 0x1AD4u;                      /* 0x003E58 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003E5C move.w #$486, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d2b);                        /* 0x003E60 move.b d2, (a2)+ */
            a2 += 1u;
            wr8(m, a2, 0u);                         /* 0x003E62 move.b #$0, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E6Au);           /* 0x003E66 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003E6A lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003E6E move.w #$382, (a2)+ */
            a2 += 2u;
            wr8(m, a2, d2b);                        /* 0x003E72 move.b d2, (a2)+ */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003E78u);           /* 0x003E74 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;                              /* 0x003E78 rts */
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

    if (snd <= 0) {                                 /* 0x0A3128-0x0A312A bmi/beq $a311a */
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

/* ROM 0x0989FE: poll confirmation flags via Pb_098920 and tick animations via Pb_08A6C0. */
static int sub_0989FE(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00098A04u);                   /* 0x0989FE jsr $98920.l */
    if ((rc = Pb_098920(m, r)) < 0) return rc;
    push_long(m, r, 0x00098A0Au);                   /* 0x098A04 jsr $8a6c0.l */
    if ((rc = Pb_08A6C0(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x098A0A rts */
    return 0;
}

/* partial 0x09887C: tick join-in confirmation phase; stop at unreached 0x09A5A8 transition. */
static int sub_09887C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00098882u);                   /* 0x09887C jsr $989fe.l */
    if ((rc = sub_0989FE(m, r)) < 0) return rc;
    if (rd8(m, a5 + 0x30D4u) == 0u) {               /* 0x098882-0x098886 tst.b $30d4(a5) ; beq.b $98872 */
        wr32(m, a5 + 0x30CAu, 0x0009887Cu);         /* 0x098872 move.l #$9887c, $30ca(a5) */
        r->a[7] += 4u;                              /* 0x09887A rts */
        return 0;
    }
    return -1;                                      /* 0x098888 (no capture reaches it yet, not counted) jsr $9a5a8.l */
}

/* partial 0x098804: dispatch active join-in sub-handler at A5+0x30CA and blink WAIT via Pb_096154. */
static int sub_098804(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd32(m, r->a[5] + 0x30CAu);       /* 0x098804 move.l $30ca(a5), d0 */
    int rc;

    r->d[0] = d0;
    if (d0 == 0u) {                                 /* 0x098808 beq.w $98816 */
        r->a[7] += 4u;                              /* 0x098816 rts */
        return 0;
    }

    r->a[0] = d0;                                   /* 0x09880C movea.l d0, a0 */
    push_long(m, r, 0x00098810u);                   /* 0x09880E jsr (a0) */
    if (d0 == 0x0009887Cu) {
        if ((rc = sub_09887C(m, r)) < 0) return rc;
    } else {
        return -1;                                  /* 0x09880E (no capture reaches other states yet, not counted) */
    }

    push_long(m, r, 0x00098816u);                   /* 0x098810 jsr $96154.l */
    if ((rc = Pb_096154(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x098816 rts */
    return 0;
}

int Pb_0A1B84(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A1B8Au);                   /* 0x0A1B84 jsr $98804.l */
    if ((rc = sub_098804(m, r)) < 0) return rc;

    if (rd8(m, 0x0040B0CEu) != 0u) {                /* 0x0A1B8A-0x0A1B90 tst.b $40b0ce.l ; beq */
        push_long(m, r, 0x000A1B96u);               /* 0x0A1B92 bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) return rc;
        wr16(m, 0x0041F772u, 0u);                   /* 0x0A1B96 move.w #$0, $41f772.l */
    }

    r->a[7] += 4u;                                  /* 0x0A1B9E rts */
    return 0;
}
