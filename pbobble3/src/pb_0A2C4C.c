/* ROM 0x0A2C4C: advance countdown timer 0x41F7DA, flush sound at 0xF0/0xF1, send high-score names at >= 0x1E0, and draw HUD via Pb_0AA012. */
#include "pb_auto.h"

/* partial 0x003E00: execute sound sequence entry arg0.w from table *(A5-0x1B5C) via C00480 ring. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0, a1, a2;
    uint16_t d0w, d1w, target_off;
    uint8_t d2b;
    int rc;

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 move.w $1c(a7), d0 */
    a1 = 0x00C00000u;                               /* 0x003E08 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 */
    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 movea.l -$1b5c(a5), a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 */
    d0w = (uint16_t)rd8(m, a0);                     /* 0x003E1C..0x003E1E */
    a0 += 1u;
    target_off = rd16(m, 0x00003E38u + (uint32_t)d0w * 2u); /* 0x003E20 */

    r->d[0] = (uint32_t)target_off;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)target_off) {
    case 0x00003E42u: /* 0x003E42 (no capture reaches it yet, not counted) */
        d0w = (uint16_t)(rd8(m, a0) & 0x7Fu);       /* 0x003E42..0x003E46 */
        a2 = a5 - 0x1B54u;                          /* 0x003E4A */
        d2b = rd8(m, a2 + (uint32_t)d0w);           /* 0x003E4E */
        r->d[0] = (uint32_t)d0w;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {                            /* 0x003E52 */
            wr8(m, a2 + (uint32_t)d0w, 0u);         /* 0x003E54 */
            a2 = a5 - 0x1AD4u;                      /* 0x003E58 */
            wr16(m, a2, 0x0486u);                   /* 0x003E5C */
            wr8(m, a2 + 2u, d2b);                   /* 0x003E60 */
            wr8(m, a2 + 3u, 0u);                    /* 0x003E62 */
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);           /* 0x003E66 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
            a2 = a5 - 0x1AD4u;                      /* 0x003E6A */
            wr16(m, a2, 0x0382u);                   /* 0x003E6E */
            wr8(m, a2 + 2u, d2b);                   /* 0x003E72 */
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);           /* 0x003E74 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;                              /* 0x003E78 rts */
        break;
    case 0x00003E7Au: /* 0x003E7A (no capture reaches it yet, not counted) */
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;                              /* 0x003EAA rts */
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x003E2C add.w d1, d1 */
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

/* ROM 0x003F14: flush queued sound stop/channel packets from A5-0x1B54 and A5-0x4A1 into C00480 ring via Pb_003C32. */
static int sub_003F14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;                      /* 0x003F18 lea.l $c00000.l, a1 */
    uint16_t d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1); /* 0x003F1E..0x003F22 */
    uint16_t d3w = 0u;                              /* 0x003F24 moveq #$0, d3 */
    uint16_t d2w = 0x007Fu;                         /* 0x003F28 moveq #$7f, d2 */
    uint16_t d4w;

    r->a[7] = save_sp;                              /* 0x003F14 movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->d[0] = 0u;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;

    for (;;) {                                      /* 0x003F2A..0x003F5A */
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003F2A lea.l -$1b54(a5), a2 */
        uint8_t val = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w); /* 0x003F2E move.b (a2, d3.w), d4 */
        if (val != 0u) {                            /* 0x003F32 beq.b $3f58 */
            uint32_t pkt = a5 - 0x1AD4u;
            wr8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w, 0u); /* 0x003F34 clr.b (a2, d3.w) */
            wr16(m, pkt, 0x0486u);                  /* 0x003F38..0x003F3C */
            wr8(m, pkt + 2u, val);                  /* 0x003F40 */
            wr8(m, pkt + 3u, 0u);                   /* 0x003F42 */
            r->a[2] = pkt + 4u;
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | val;
            push_long(m, r, 0x00003F4Au);           /* 0x003F46 bsr.w $3c32 */
            if (Pb_003C32(m, r) < 0) return -1;

            wr16(m, pkt, 0x0382u);                  /* 0x003F4A..0x003F4E */
            wr8(m, pkt + 2u, val);                  /* 0x003F52 */
            r->a[2] = pkt + 3u;
            push_long(m, r, 0x00003F58u);           /* 0x003F54 bsr.w $3c32 */
            if (Pb_003C32(m, r) < 0) return -1;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003F58 addq.w #$1, d3 */
        if (d2w == 0u) break;                       /* 0x003F5A dbra d2, $3f2a */
        d2w--;
    }

    d2w = 1u;                                       /* 0x003F5E move.w #$1, d2 */
    d4w = 2u;                                       /* 0x003F62 move.w #$2, d4 */
    for (;;) {                                      /* 0x003F66..0x003F9A */
        if (d4w == 0u) break;
        d4w--;
        d3w = 1u;                                   /* 0x003F68 moveq #$1, d3 */
        do {                                        /* 0x003F6A..0x003F96 */
            uint16_t idx = (uint16_t)((uint16_t)(d2w - 1u) << 3);
            uint8_t val;
            idx = (uint16_t)((idx & 0xFF00u) | (uint8_t)((idx & 0xFFu) + (uint8_t)d3w));
            val = rd8(m, a5 - 0x04A1u + (uint32_t)(int32_t)(int16_t)idx); /* 0x003F74..0x003F7A */
            if (val != 0u) {                        /* 0x003F7C beq.b $3f90 */
                uint32_t pkt = a5 - 0x1AD4u;
                wr16(m, pkt, 0x058Fu);              /* 0x003F7E..0x003F82 */
                wr8(m, pkt + 2u, (uint8_t)d2w);     /* 0x003F86 */
                wr8(m, pkt + 3u, (uint8_t)d3w);     /* 0x003F88 */
                wr8(m, pkt + 4u, val);              /* 0x003F8A */
                r->d[0] = (r->d[0] & 0xFFFFFF00u) | val;
                r->a[2] = pkt + 5u;
                push_long(m, r, 0x00003F90u);       /* 0x003F8C bsr.w $3c32 */
                if (Pb_003C32(m, r) < 0) return -1;
            }
            d3w = (uint16_t)(d3w + 1u);             /* 0x003F90 addq.w #$1, d3 */
        } while (d3w <= 8u);                        /* 0x003F92..0x003F96 */
        d2w = (uint16_t)(d2w + 1u);                 /* 0x003F98 addq.w #$1, d2 */
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x003F9E add.w d1, d1 */
    wr16(m, a1 + 0x0480u, d1w);                     /* 0x003FA0 move.w d1, $480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003FA4 movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003FA8 rts */
    return 0;
}

/* ROM 0x0043F4: write 0xFF to sound control register 0xC00488. */
static int sub_0043F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 4u;

    r->a[7] = save_sp;                              /* 0x0043F4 movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);
    wr8(m, 0x00C00488u, 0xFFu);                     /* 0x0043F8..0x0043FE lea.l $c00000.l, a0 ; move.b #$ff, $488(a0) */
    r->a[0] = rd32(m, save_sp);                     /* 0x004404 movem.l (a7)+, a0 */
    r->a[7] = save_sp + 4u;
    r->a[7] += 4u;                                  /* 0x004408 rts */
    return 0;
}

int Pb_0A2C4C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u);
    int rc;

    wr16(m, 0x0041F7DAu, cnt);                      /* 0x0A2C4C addi.w #$1, $41f7da.l */

    if (cnt == 0x00F0u) {                           /* 0x0A2C54..0x0A2C5C */
        push_long(m, r, 0x000A2D14u);               /* 0x0A2D0E jsr $3f14.l */
        if ((rc = sub_003F14(m, r)) < 0) return rc;
        push_word(m, r, 0x0000u);                   /* 0x0A2D14 move.w #$0, -(a7) */
        push_long(m, r, 0x000A2D1Eu);               /* 0x0A2D18 jsr $3e00.l */
        if ((rc = sub_003E00(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0A2D1E lea.l $2(a7), a7 */
    } else if (cnt == 0x00F1u) {                    /* 0x0A2C60..0x0A2C68 */
        push_long(m, r, 0x000A2D2Au);               /* 0x0A2D24 jsr $43f4.l */
        if ((rc = sub_0043F4(m, r)) < 0) return rc;
    } else if (cnt >= 0x01E0u) {                    /* 0x0A2C6C..0x0A2C74 bcs.w $a2d06 */
        uint32_t save_sp = r->a[7] - 16u;

        r->a[7] = save_sp;                          /* 0x0A2C82/0x0A2CBA movem.l d0-d1/a0-a1, -(a7) */
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->a[0]);
        wr32(m, save_sp + 12u, r->a[1]);

        if (rd8(m, 0x0041F85Eu) != 3u) {            /* 0x0A2C78..0x0A2C80 */
            uint8_t d0b = (uint8_t)(rd8(m, 0x0041F85Eu) - 1u); /* 0x0A2C86..0x0A2C8C */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            r->a[7] -= 2u;                          /* 0x0A2C90 move.b d0, -(a7) */
            wr8(m, r->a[7], d0b);
            push_long(m, r, 0x000A2C98u);           /* 0x0A2C92 jsr $2220.l */
            if ((rc = Pb_002220(m, r)) < 0) return rc;
            r->a[7] += 2u;                          /* 0x0A2C98 addq.l #$2, a7 */

            push_long(m, r, 0x000A2C9Eu);           /* 0x0A2C9A bsr.w $a31d6 */
            if ((rc = Pb_0A31D6(m, r)) < 0) return rc;

            d0b = (uint8_t)(rd8(m, 0x0041F85Eu) - 1u); /* 0x0A2C9E..0x0A2CA4 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            push_long(m, r, r->a[1]);               /* 0x0A2CA8 move.l a1, -(a7) */
            r->a[7] -= 2u;                          /* 0x0A2CAA move.b d0, -(a7) */
            wr8(m, r->a[7], d0b);
            push_long(m, r, 0x000A2CB2u);           /* 0x0A2CAC jsr $22c4.l */
            if ((rc = Pb_0022C4(m, r)) < 0) return rc;
            r->a[7] += 6u;                          /* 0x0A2CB2 addq.l #$6, a7 */
        } else {
            r->a[7] -= 2u;                          /* 0x0A2CBE move.b #$0, -(a7) */
            wr8(m, r->a[7], 0u);
            push_long(m, r, 0x000A2CC8u);           /* 0x0A2CC2 jsr $2220.l */
            if ((rc = Pb_002220(m, r)) < 0) return rc;
            r->a[7] += 2u;                          /* 0x0A2CC8 addq.l #$2, a7 */

            push_long(m, r, 0x000A2CCEu);           /* 0x0A2CCA bsr.w $a31d6 */
            if ((rc = Pb_0A31D6(m, r)) < 0) return rc;

            push_long(m, r, r->a[1]);               /* 0x0A2CCE move.l a1, -(a7) */
            r->a[7] -= 2u;                          /* 0x0A2CD0 move.b #$0, -(a7) */
            wr8(m, r->a[7], 0u);
            push_long(m, r, 0x000A2CDAu);           /* 0x0A2CD4 jsr $22c4.l */
            if ((rc = Pb_0022C4(m, r)) < 0) return rc;
            r->a[7] += 6u;                          /* 0x0A2CDA addq.l #$6, a7 */

            r->a[7] -= 2u;                          /* 0x0A2CDC move.b #$1, -(a7) */
            wr8(m, r->a[7], 1u);
            push_long(m, r, 0x000A2CE6u);           /* 0x0A2CE0 jsr $2220.l */
            if ((rc = Pb_002220(m, r)) < 0) return rc;
            r->a[7] += 2u;                          /* 0x0A2CE6 addq.l #$2, a7 */

            push_long(m, r, 0x000A2CECu);           /* 0x0A2CE8 bsr.w $a31d6 */
            if ((rc = Pb_0A31D6(m, r)) < 0) return rc;

            push_long(m, r, r->a[1]);               /* 0x0A2CEC move.l a1, -(a7) */
            r->a[7] -= 2u;                          /* 0x0A2CEE move.b #$1, -(a7) */
            wr8(m, r->a[7], 1u);
            push_long(m, r, 0x000A2CF8u);           /* 0x0A2CF2 jsr $22c4.l */
            if ((rc = Pb_0022C4(m, r)) < 0) return rc;
            r->a[7] += 6u;                          /* 0x0A2CF8 addq.l #$6, a7 */
        }

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0A2CB4/0x0A2CFA movem.l (a7)+, d0-d1/a0-a1 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->a[0] = rd32(m, save_sp + 8u);
        r->a[1] = rd32(m, save_sp + 12u);
        r->a[7] = save_sp + 16u;

        wr16(m, 0x0041F772u, 0x000Du);              /* 0x0A2CFE move.w #$d, $41f772.l */
    }

    push_long(m, r, 0x000A2D0Cu);                   /* 0x0A2D06 jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A2D0C rts */
    return 0;
}
