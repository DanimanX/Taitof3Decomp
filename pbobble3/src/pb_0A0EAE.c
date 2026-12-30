/* ROM 0x0A0EAE: tick transition/fade step via Pb_094BC6 and advance 1P/2P state 0x41F772 when 0x40B03D != 0. */
#include "pb_auto.h"

/* ROM 0x003C32: copy a length-prefixed packet from A5-0x1AD4 into the 0x400-byte ring buffer at A1 indexed by D1.w. */
static int sub_003C32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint32_t a2 = a5 - 0x1AD4u;                   /* 0x003C32 lea.l -$1ad4(a5), a2 */
    uint32_t d1 = r->d[1];
    uint32_t d0 = rd8(m, a2);                     /* 0x003C36..0x003C38 moveq #$0, d0 ; move.b (a2)+, d0 */

    a2 += 1u;
    wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, (uint8_t)d0); /* 0x003C3A */
    d0 = set_word(d0, (uint16_t)(d0 - 1u));       /* 0x003C3E subq.w #$1, d0 */
    for (;;) {                                    /* 0x003C40 bra.b $3c46 */
        uint16_t cnt;
        d1 = set_word(d1, (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu)); /* 0x003C46..0x003C48 */
        cnt = (uint16_t)(d0 - 1u);                /* 0x003C4C dbra d0, $3c42 */
        d0 = set_word(d0, cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd8(m, a2)); /* 0x003C42 */
        a2 += 1u;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[2] = a2;
    r->a[7] += 4u;                                /* 0x003C50 rts */
    return 0;
}

/* ROM 0x003E42: stop single sound channel from (A0) & 0x7F. */
static int sub_003E42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = rd8(m, a0) & 0x7Fu;             /* 0x003E42..0x003E46 */
    uint32_t a2 = a5 - 0x1B54u;                   /* 0x003E4A */
    uint8_t d2b = rd8(m, a2 + d0);                /* 0x003E4E */

    r->d[0] = d0;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
    if (d2b != 0u) {                              /* 0x003E52 beq.b $3e78 */
        wr8(m, a2 + d0, 0u);                      /* 0x003E54 clr.b (a2, d0.w) */
        a2 = a5 - 0x1AD4u;                        /* 0x003E58 */
        wr16(m, a2, 0x0486u);                     /* 0x003E5C */
        a2 += 2u;
        wr8(m, a2, d2b);                          /* 0x003E60 */
        a2 += 1u;
        wr8(m, a2, 0u);                           /* 0x003E62 */
        a2 += 1u;
        r->a[2] = a2;
        push_long(m, r, 0x00003E6Au);             /* 0x003E66 bsr.w $3c32 */
        sub_003C32(m, r);

        a2 = a5 - 0x1AD4u;                        /* 0x003E6A */
        wr16(m, a2, 0x0382u);                     /* 0x003E6E */
        a2 += 2u;
        wr8(m, a2, d2b);                          /* 0x003E72 */
        a2 += 1u;
        r->a[2] = a2;
        push_long(m, r, 0x00003E78u);             /* 0x003E74 bsr.w $3c32 */
        sub_003C32(m, r);
    } else {
        r->a[2] = a2;
    }
    r->a[7] += 4u;                                /* 0x003E78 rts */
    return 0;
}

/* ROM 0x003E7A: stop FM/SSG voice from A0 descriptor if cached active. */
static int sub_003E7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = rd8(m, a0);                     /* 0x003E7A..0x003E7C */
    uint32_t a2;
    uint8_t v;

    d0 = set_word(d0, (uint16_t)(d0 - 1u));       /* 0x003E7E */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 << 3)); /* 0x003E82 */
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u)); /* 0x003E84 */
    a2 = a5 + (uint32_t)(int32_t)(int16_t)0xFB5Fu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x003E88 */
    v = rd8(m, a2);                               /* 0x003E8E */
    d0 = (d0 & 0xFFFFFF00u) | v;
    r->d[0] = d0;
    if (v != 0u) {                                /* 0x003E90 beq.b $3ea8 */
        wr8(m, a2, 0u);                           /* 0x003E92 clr.b (a2) */
        a2 = a5 - 0x1AD4u;                        /* 0x003E94 */
        wr16(m, a2, 0x058Fu);                     /* 0x003E98 */
        a2 += 2u;
        wr8(m, a2, rd8(m, a0));                   /* 0x003E9C */
        a2 += 1u;
        wr8(m, a2, rd8(m, a0 + 2u));              /* 0x003E9E */
        a2 += 1u;
        wr8(m, a2, v);                            /* 0x003EA2 */
        a2 += 1u;
        r->a[2] = a2;
        push_long(m, r, 0x00003EA8u);             /* 0x003EA4 bsr.w $3c32 */
        sub_003C32(m, r);
    } else {
        r->a[2] = a2;
    }
    r->a[7] += 4u;                                /* 0x003EA8 rts */
    return 0;
}

/* ROM 0x003E00: stop sound/music entry given by word arg at SP+4. */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0, a1;
    uint16_t d0w, d1w;
    int16_t disp;
    uint32_t target;

    r->a[7] = save_sp;                            /* 0x003E00 movem.l d0-d2/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);               /* 0x003E04 move.w $1c(a7), d0 */
    a1 = 0x00C00000u;                             /* 0x003E08 lea.l $c00000.l, a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);  /* 0x003E0E..0x003E12 */
    a0 = rd32(m, a5 - 0x1B5Cu);                   /* 0x003E14 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x003E18 */
    d0w = rd8(m, a0);                             /* 0x003E1C..0x003E1E */
    a0 += 1u;
    disp = (int16_t)rd16(m, 0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w * 2u); /* 0x003E20 */
    target = (uint32_t)((int32_t)0x00003E38 + (int32_t)disp);

    r->d[0] = (uint32_t)(uint16_t)disp;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x00003E2Cu);                 /* 0x003E28 jsr $3e38(pc, d0.w) */
    switch (target) {
    case 0x00003E42u:
        sub_003E42(m, r);
        break;
    case 0x00003E7Au:
        sub_003E7A(m, r);
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;                            /* 0x003EAA rts */
        break;
    default:
        return -1;
    }

    wr16(m, a1 + 0x480u, (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x003E2C..0x003E2E */

    r->d[0] = rd32(m, save_sp + 0u);              /* 0x003E32 movem.l (a7)+, d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                            /* 0x003E36 rts */
    return 0;
}

/* ROM 0x003EAC: stop all active sound channels in A5-0x1B54 table. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a5 = r->a[5];
    uint32_t a1 = 0x00C00000u;
    uint32_t a2;
    uint16_t d1w, d2w, d3w;

    r->a[7] = save_sp;                            /* 0x003EAC movem.l d0-d4/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);  /* 0x003EB0..0x003EBA */
    r->d[0] = 0u;                                 /* 0x003EBE */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;
    d3w = 0u;                                     /* 0x003EBC */
    d2w = 0x007Fu;                                /* 0x003EC0 */
    do {
        uint8_t d4b;
        a2 = a5 - 0x1B54u;                        /* 0x003EC2 */
        d4b = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w); /* 0x003EC6 */
        if (d4b != 0u) {                          /* 0x003ECA */
            wr8(m, a2 + (uint32_t)(int32_t)(int16_t)d3w, 0u); /* 0x003ECC */
            a2 = a5 - 0x1AD4u;                    /* 0x003ED0 */
            wr16(m, a2, 0x0486u);                 /* 0x003ED4 */
            a2 += 2u;
            wr8(m, a2, d4b);                      /* 0x003ED8 */
            a2 += 1u;
            wr8(m, a2, 0u);                       /* 0x003EDA */
            a2 += 1u;
            r->d[2] = d2w;
            r->d[3] = d3w;
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
            r->a[2] = a2;
            push_long(m, r, 0x00003EE2u);         /* 0x003EDE */
            sub_003C32(m, r);

            a2 = a5 - 0x1AD4u;                    /* 0x003EE2 */
            wr16(m, a2, 0x0382u);                 /* 0x003EE6 */
            a2 += 2u;
            wr8(m, a2, d4b);                      /* 0x003EEA */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EF0u);         /* 0x003EEC */
            sub_003C32(m, r);
        }
        d3w = (uint16_t)(d3w + 1u);               /* 0x003EF0 */
        d2w = (uint16_t)(d2w - 1u);               /* 0x003EF2 */
    } while (d2w != 0xFFFFu);

    wr16(m, a1 + 0x480u, (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x003EF6..0x003EF8 */

    r->d[0] = rd32(m, save_sp + 0u);              /* 0x003EFC movem.l (a7)+, d0-d4/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                            /* 0x003F00 rts */
    return 0;
}

/* ROM 0x0A3122: stop active BGM 0x41F7F2 (or all sound channels if <= 0). */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t bgm = (int16_t)rd16(m, 0x0041F7F2u);  /* 0x0A3122 tst.w $41f7f2.l */
    int rc;

    if (bgm <= 0) {                               /* 0x0A3128..0x0A312A bmi.b $a311a ; beq.b $a311a */
        push_long(m, r, 0x000A3120u);             /* 0x0A311A jsr $3eac.l */
        rc = sub_003EAC(m, r);
        if (rc < 0) return rc;
    } else {
        push_word(m, r, (uint16_t)bgm);           /* 0x0A312C move.w $41f7f2.l, -(a7) */
        push_long(m, r, 0x000A3138u);             /* 0x0A3132 jsr $3e00.l */
        rc = sub_003E00(m, r);
        if (rc < 0) return rc;
        r->a[7] += 2u;                            /* 0x0A3138 lea.l $2(a7), a7 */
    }
    r->a[7] += 4u;                                /* 0x0A3120 rts */
    return 0;
}

int Pb_0A0EAE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t mode;
    int rc;

    push_long(m, r, 0x000A0EB4u);                 /* 0x0A0EAE jsr $94bc6.l */
    rc = Pb_094BC6(m, r);
    if (rc < 0) return rc;

    if (rd8(m, 0x0040B03Du) == 0u) {              /* 0x0A0EB4..0x0A0EBA tst.b $40b03d.l ; beq.b $a0f24 */
        r->a[7] += 4u;                            /* 0x0A0F24 rts */
        return 0;
    }

    mode = rd16(m, 0x0041F76Cu);                  /* 0x0A0EBC cmpi.w #$3, $41f76c.l */
    if (mode == 3u) {                             /* 0x0A0EC4 bne.b $a0ef0 */
        if (rd8(m, 0x0041F863u) == 0u) {          /* 0x0A0EC6..0x0A0ECC tst.b $41f863.l ; bne.b $a0edc */
            push_long(m, r, 0x000A0ED2u);         /* 0x0A0ECE bsr.w $a3122 */
            rc = sub_0A3122(m, r);
            if (rc < 0) return rc;
            wr16(m, 0x0041F772u, 0x0013u);        /* 0x0A0ED2 move.w #$13, $41f772.l */
            r->a[7] += 4u;                        /* 0x0A0EDA bra.b $a0f24 ; rts */
            return 0;
        }
        /* 0x0A0EDC (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A0EE0u);             /* 0x0A0EDC bsr.w $a3122 */
        rc = sub_0A3122(m, r);
        if (rc < 0) return rc;
        wr8(m, 0x0041F863u, 0u);                  /* 0x0A0EE0 clr.b $41f863.l */
        wr16(m, 0x0041F772u, 0x0012u);            /* 0x0A0EE6 move.w #$12, $41f772.l */
    } else if (mode == 1u) {                      /* 0x0A0EF0..0x0A0EF8 cmpi.w #$1, $41f76c.l ; bne.b $a0f08 */
        push_long(m, r, 0x000A0EFEu);             /* 0x0A0EFA bsr.w $a3122 */
        rc = sub_0A3122(m, r);
        if (rc < 0) return rc;
        wr16(m, 0x0041F772u, 0x000Eu);            /* 0x0A0EFE move.w #$e, $41f772.l */
        r->a[7] += 4u;                            /* 0x0A0F06 bra.b $a0f24 ; rts */
        return 0;
    } else {
        /* 0x0A0F08 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A0F0Cu);             /* 0x0A0F08 bsr.w $a3122 */
        rc = sub_0A3122(m, r);
        if (rc < 0) return rc;
        wr16(m, 0x0041F772u, 0x001Bu);            /* 0x0A0F0C move.w #$1b, $41f772.l */
    }

    /* 0x0A0F14 (no capture reaches it yet, not counted) */
    if (rd16(m, 0x0041F76Cu) == 1u) {             /* 0x0A0F14..0x0A0F1C cmpi.w #$1, $41f76c.l ; beq.w $a0c98 */
        return Pb_0A0C98(m, r);
    }
    return Pb_0A1AB6(m, r);                      /* 0x0A0F20 bra.w $a1ab6 */
}
