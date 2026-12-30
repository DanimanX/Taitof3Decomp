/* ROM 0x0A12E2: stop active sound via 0x0A3122, latch player mode, advance round/continue counters, and branch to 0x0A13A2 (state 0xE) or tail-jump to Pb_0A0C98 (state 0 or 0x12). */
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
            wr8(m, a2 + 2u, d2b);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, d2b);
            r->a[2] = a2 + 3u;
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
        /* 0x003EAA (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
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

/* ROM 0x0A13A2: call 0x0A13A8 to refresh or clear player score mirrors, then return. */
static int sub_0A13A2(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A13A6u);                   /* 0x0A13A2 bsr.w $a13a8 */
    if ((rc = sub_0A13A8(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0A13A6 rts */
    return 0;
}

int Pb_0A12E2(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A12E6u);                   /* 0x0A12E2 bsr.w $a3122 */
    if ((rc = sub_0A3122(m, r)) < 0) return rc;

    wr8(m, 0x0041F85Fu, rd8(m, 0x0041F85Eu));       /* 0x0A12E6 move.b $41f85e.l, $41f85f.l */
    wr8(m, 0x0040AFCAu, 0u);                        /* 0x0A12F0 clr.b $40afca.l */

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0A12F6..0x0A12FE cmpi.w #$2, $41f76e.l ; bne.b $a131a */
        if (rd16(m, 0x0041F780u) != 1u) {           /* 0x0A1300..0x0A1308 cmpi.w #$1, $41f780.l ; bne.b $a133a */
            goto label_0a133a;
        }
        wr16(m, 0x0041F776u, (uint16_t)(rd16(m, 0x0041F776u) + 4u)); /* 0x0A130A addi.w #$4, $41f776.l */
        wr16(m, 0x0041F780u, (uint16_t)(rd16(m, 0x0041F780u) + 4u)); /* 0x0A1312 addi.w #$4, $41f780.l */
    }

    if (rd16(m, 0x0041F780u) == 5u) {               /* 0x0A131A..0x0A1322 cmpi.w #$5, $41f780.l ; bne.b $a133a */
        wr16(m, 0x0041F782u, (uint16_t)(rd16(m, 0x0041F782u) + 1u)); /* 0x0A1324 addi.w #$1, $41f782.l */
        push_long(m, r, 0x000A1330u);               /* 0x0A132C bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) return rc;
        wr16(m, 0x0041F772u, 0x000Eu);              /* 0x0A1330 move.w #$e, $41f772.l */
        return sub_0A13A2(m, r);                    /* 0x0A1338 bra.b $a13a2 */
    }

label_0a133a:
    /* 0x0A133A..0x0A135E (no capture reaches it yet, not counted) */
    if (rd8(m, 0x0041F863u) == 0u) {                /* 0x0A133A..0x0A1340 tst.b $41f863.l ; bne.w $a1352 */
        push_long(m, r, 0x000A1348u);               /* 0x0A1344 bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) return rc;
        wr16(m, 0x0041F772u, 0u);                   /* 0x0A1348 move.w #$0, $41f772.l */
    } else {
        push_long(m, r, 0x000A1356u);               /* 0x0A1352 bsr.w $a3122 */
        if ((rc = sub_0A3122(m, r)) < 0) return rc;
        wr16(m, 0x0041F772u, 0x0012u);              /* 0x0A1356 move.w #$12, $41f772.l */
    }
    return Pb_0A0C98(m, r);                         /* 0x0A135E bra.w $a0c98 */
}
