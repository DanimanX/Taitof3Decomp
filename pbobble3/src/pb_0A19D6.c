/* ROM 0x0A19D6: tick continue timer at 0x41F7DA, trigger sound/clear hooks at 0xF0/0xF1 or end-of-timer at 0x1E0, and draw via Pb_0AA012. */
#include "pb_auto.h"

/* ROM 0x003E00: dispatch sound-off command for channel arg0 via table A5-0x1B5C. */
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

/* ROM 0x003F14: silence all active sound channels in A5-0x1B54 and reset FM channel cache. */
static int sub_003F14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w, d4w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003F14 movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;                                   /* 0x003F18 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003F1E..0x003F22 */
    r->d[1] = set_word(r->d[1], d1w);
    d3w = 0u;                                       /* 0x003F24 moveq #$0, d3 */
    r->d[3] = 0u;
    r->d[0] = 0u;                                   /* 0x003F26 moveq #$0, d0 */
    d2w = 0x007Fu;                                  /* 0x003F28 moveq #$7f, d2 */
    r->d[2] = 0x7Fu;

    do {                                            /* 0x003F2A..0x003F5A */
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003F2A lea.l -$1b54(a5), a2 */
        uint8_t d4b = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w); /* 0x003F2E move.b (a2, d3.w), d4 */

        r->a[2] = a2;
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        if (d4b != 0u) {                            /* 0x003F32 beq.b $3f58 */
            wr8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w, 0u); /* 0x003F34 clr.b (a2, d3.w) */
            a2 = a5 - 0x1AD4u;                      /* 0x003F38 lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0486u);                   /* 0x003F3C move.w #$486, (a2)+ */
            a2 += 2u;
            wr8(m, a2++, d4b);                      /* 0x003F40 move.b d4, (a2)+ */
            wr8(m, a2++, 0u);                       /* 0x003F42 move.b #$0, (a2)+ */
            r->a[2] = a2;
            push_long(m, r, 0x00003F4Au);           /* 0x003F46 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003F4A lea.l -$1ad4(a5), a2 */
            wr16(m, a2, 0x0382u);                   /* 0x003F4E move.w #$382, (a2)+ */
            a2 += 2u;
            wr8(m, a2++, d4b);                      /* 0x003F52 move.b d4, (a2)+ */
            r->a[2] = a2;
            push_long(m, r, 0x00003F58u);           /* 0x003F54 bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003F58 addq.w #$1, d3 */
        r->d[3] = set_word(r->d[3], d3w);
    } while (d2w-- != 0u);                          /* 0x003F5A dbra d2, $3f2a */
    r->d[2] = set_word(r->d[2], d2w);

    d2w = 1u;                                       /* 0x003F5E move.w #$1, d2 */
    d4w = 2u;                                       /* 0x003F62 move.w #$2, d4 */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {                                      /* 0x003F66..0x003F9A */
        if (d4w-- == 0u) break;                     /* 0x003F9A dbra d4, $3f68 */
        d3w = 1u;                                   /* 0x003F68 moveq #$1, d3 */
        r->d[3] = 1u;
        do {                                        /* 0x003F6A..0x003F96 */
            uint16_t d0w = (uint16_t)((uint16_t)(d2w - 1u) << 3); /* 0x003F6A..0x003F70 */
            uint32_t a2;
            uint8_t d0b;

            d0w = (d0w & 0xFF00u) | (uint8_t)((uint8_t)d0w + (uint8_t)d3w); /* 0x003F72 add.b d3, d0 */
            a2 = a5 - 0x04A1u + (uint32_t)(int32_t)(int16_t)d0w; /* 0x003F74 lea.l -$4a1(a5, d0.w), a2 */
            d0b = rd8(m, a2);                       /* 0x003F7A move.b (a2), d0 */
            r->a[2] = a2;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            if (d0b != 0u) {                        /* 0x003F7C beq.b $3f90 */
                a2 = a5 - 0x1AD4u;                  /* 0x003F7E lea.l -$1ad4(a5), a2 */
                wr16(m, a2, 0x058Fu);               /* 0x003F82 move.w #$58f, (a2)+ */
                a2 += 2u;
                wr8(m, a2++, (uint8_t)d2w);         /* 0x003F86 move.b d2, (a2)+ */
                wr8(m, a2++, (uint8_t)d3w);         /* 0x003F88 move.b d3, (a2)+ */
                wr8(m, a2++, d0b);                  /* 0x003F8A move.b d0, (a2)+ */
                r->a[2] = a2;
                push_long(m, r, 0x00003F90u);       /* 0x003F8C bsr.w $3c32 */
                if ((rc = Pb_003C32(m, r)) < 0) return rc;
            }
            d3w = (uint16_t)(d3w + 1u);             /* 0x003F90 addq.w #$1, d3 */
            r->d[3] = set_word(r->d[3], d3w);
        } while (d3w <= 8u);                        /* 0x003F92..0x003F96 cmpi.w #$8, d3 ; bls.b $3f6a */
        d2w = (uint16_t)(d2w + 1u);                 /* 0x003F98 addq.w #$1, d2 */
        r->d[2] = set_word(r->d[2], d2w);
    }
    r->d[4] = set_word(r->d[4], d4w);

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003F9E add.w d1, d1 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003FA0 move.w d1, $480(a1) */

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

/* ROM 0x0043F4: write 0xFF command to sound DPRAM 0xC00488. */
static int sub_0043F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];

    push_long(m, r, a0);                            /* 0x0043F4 movem.l a0, -(a7) */
    wr8(m, 0x00C00488u, 0xFFu);                     /* 0x0043F8..0x0043FE lea $c00000, a0 ; move.b #$ff, $488(a0) */
    r->a[0] = rd32(m, sp - 4u);                     /* 0x004404 movem.l (a7)+, a0 */
    r->a[7] = sp + 4u;                              /* 0x004408 rts */
    return 0;
}

/* 0x0AA012: draw continue overlay when state == 0x0C, otherwise delegate to Pb_0AA012. */
static int sPb_0AA012_or_auto(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t mode = rd16(m, 0x0041F76Cu);
    uint16_t state = rd16(m, 0x0041F772u);
    int rc;

    if (state != 0x0Cu) {
        return Pb_0AA012(m, r);
    }

    r->a[7] = sp - 20u;                             /* 0x0AA012 movem.l a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

    if (mode != 1u && state == 8u) {                /* 0x0AA016..0x0AA028 (no capture reaches it yet, not counted) */
        return -1;
    }

    {                                               /* 0x0AA064..0x0AA06C */
        uint16_t d1w = 0x0018u;                     /* 0x0AA910 move.w #$18,d1 */
        uint16_t d2w = 0x0050u;                     /* 0x0AA914 move.w #$50,d2 */
        uint16_t d3w = 0x012Eu;                     /* 0x0AA918 move.w #$12e,d3 */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        push_word(m, r, 0u);                        /* 0x0AA91C move.w #$0,-(a7) */
        push_word(m, r, d3w);                       /* 0x0AA920 move.w d3,-(a7) */
        push_word(m, r, d2w);                       /* 0x0AA922 move.w d2,-(a7) */
        push_word(m, r, d1w);                       /* 0x0AA924 move.w d1,-(a7) */
        push_word(m, r, 0u);                        /* 0x0AA926 move.w #$0,-(a7) */
        push_long(m, r, 0x000150DAu);               /* 0x0AA92A move.l #$150da,-(a7) */
        push_long(m, r, 0x000AA936u);               /* 0x0AA930 jsr $2a70.l */
        rc = Pb_002A70(m, r);
        if (rc < 0) {
            return rc;
        }
        r->a[7] += 14u;                             /* 0x0AA936 lea.l $e(a7),a7 */
    }

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x0AA00C movem.l (a7)+,a0-a4 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                              /* 0x0AA010 rts */
    return 0;
}

int Pb_0A19D6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t timer = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u);
    int rc;

    wr16(m, 0x0041F7DAu, timer);                    /* 0x0A19D6 addi.w #$1,$41f7da.l */
    if (timer == 0x00F0u) {                         /* 0x0A19DE..0x0A19E6 */
        push_long(m, r, 0x000A1A48u);               /* 0x0A1A42 jsr $3f14.l */
        if ((rc = sub_003F14(m, r)) < 0) return rc;
        push_word(m, r, 0u);                        /* 0x0A1A48 move.w #$0, -(a7) */
        push_long(m, r, 0x000A1A52u);               /* 0x0A1A4C jsr $3e00.l */
        if ((rc = sub_003E00(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0A1A52 lea.l $2(a7), a7 */
        goto L_0A1A3A;                              /* 0x0A1A56 bra.b $a1a3a */
    } else if (timer == 0x00F1u) {                  /* 0x0A19E8..0x0A19F0 */
        push_long(m, r, 0x000A1A5Eu);               /* 0x0A1A58 jsr $43f4.l */
        if ((rc = sub_0043F4(m, r)) < 0) return rc;
        goto L_0A1A3A;                              /* 0x0A1A5E bra.b $a1a3a */
    } else if (timer >= 0x01E0u) {                  /* 0x0A19F2..0x0A19FA */
        uint32_t save_sp = r->a[7] - 16u;
        uint8_t d0b;

        r->a[7] = save_sp;                          /* 0x0A19FC movem.l d0-d1/a0-a1, -(a7) */
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->a[0]);
        wr32(m, save_sp + 12u, r->a[1]);

        d0b = (uint8_t)(rd8(m, 0x0041F85Eu) - 1u);  /* 0x0A1A00..0x0A1A06 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        r->a[7] -= 2u;                              /* 0x0A1A0A move.b d0, -(a7) */
        wr8(m, r->a[7], d0b);
        push_long(m, r, 0x000A1A12u);               /* 0x0A1A0C jsr $2220.l */
        if ((rc = Pb_002220(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0A1A12 addq.l #$2, a7 */

        push_long(m, r, 0x000A1A18u);               /* 0x0A1A14 bsr.w $a31d6 */
        if ((rc = Pb_0A31D6(m, r)) < 0) return rc;

        d0b = (uint8_t)(rd8(m, 0x0041F85Eu) - 1u);  /* 0x0A1A18..0x0A1A1E */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        push_long(m, r, r->a[1]);                   /* 0x0A1A22 move.l a1, -(a7) */
        r->a[7] -= 2u;                              /* 0x0A1A24 move.b d0, -(a7) */
        wr8(m, r->a[7], d0b);
        push_long(m, r, 0x000A1A2Cu);               /* 0x0A1A26 jsr $22c4.l */
        if ((rc = Pb_0022C4(m, r)) < 0) return rc;
        r->a[7] += 6u;                              /* 0x0A1A2C addq.l #$6, a7 */

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0A1A2E movem.l (a7)+, d0-d1/a0-a1 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->a[0] = rd32(m, save_sp + 8u);
        r->a[1] = rd32(m, save_sp + 12u);
        r->a[7] = save_sp + 16u;
        wr16(m, 0x0041F772u, 0x000Du);              /* 0x0A1A32 move.w #$d, $41f772.l */
    }

L_0A1A3A:
    push_long(m, r, 0x000A1A40u);                   /* 0x0A1A3A jsr $aa012.l */
    rc = sPb_0AA012_or_auto(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x0A1A40 rts */
    return 0;
}
