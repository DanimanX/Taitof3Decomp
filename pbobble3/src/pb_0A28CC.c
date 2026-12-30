/* ROM 0x0A28CC: handle P2 continue selection and countdown tick, then run playfield/HUD update at 0x0A2B0C. */
#include "pb_auto.h"

/* 0x003EAC (no capture reaches it yet, not counted): stop all active sound channels in A5-0x1B54 by emitting 0x0486/0x0382 packets via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003EAC movem.l d0-d4/a0-a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;                                   /* 0x003EB0 lea.l $c00000.l,a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6..0x003EBA */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;                                   /* 0x003EBC */
    r->d[0] = 0u;                                   /* 0x003EBE */
    d2w = 0x007Fu;                                  /* 0x003EC0 */
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003EC2 */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);             /* 0x003EC6 */

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {                            /* 0x003ECA */
            wr8(m, a2 + idx, 0u);                   /* 0x003ECC */

            a2 = a5 - 0x1AD4u;                      /* 0x003ED0 */
            wr16(m, a2, 0x0486u);                   /* 0x003ED4 */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003ED8 */
            a2 += 1u;
            wr8(m, a2, 0u);                         /* 0x003EDA */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003EE2 */
            wr16(m, a2, 0x0382u);                   /* 0x003EE6 */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003EEA */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC bsr.w $3c32 */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 */
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) break;                     /* 0x003EF2 */
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003EF6 */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003EF8 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003EFC movem.l (a7)+,d0-d4/a0-a2 */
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

    r->a[7] = save_sp;                              /* 0x003E00 movem.l d0-d2/a0-a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 */
    r->a[1] = a1;                                   /* 0x003E08 */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 */
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)d0w) {
    case 0x00003E42u: {
        uint8_t ch = (uint8_t)(rd8(m, a0) & 0x7Fu); /* 0x003E42..0x003E46 (no capture reaches it yet, not counted) */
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
            push_long(m, r, 0x00003EE2u);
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
        r->a[7] += 4u;                              /* 0x003EAA (no capture reaches it yet, not counted) */
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003E2C */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 movem.l (a7)+,d0-d2/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 rts */
    return 0;
}

/* 0x0A3122 (no capture reaches it yet, not counted): stop sound RAM_41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);    /* 0x0A3122 */
    int rc;

    if (snd <= 0) {                                 /* 0x0A3128..0x0A312A */
        push_long(m, r, 0x000A3120u);               /* 0x0A311A jsr $3eac.l */
        if ((rc = sub_003EAC(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A3120 rts */
        return 0;
    }

    push_word(m, r, (uint16_t)snd);                 /* 0x0A312C */
    push_long(m, r, 0x000A3138u);                   /* 0x0A3132 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0A3138 */
    r->a[7] += 4u;                                  /* 0x0A3120 rts */
    return 0;
}

typedef int (*pb_fn_t)(const f3mem_t *, f3regs_t *);

/* partial 0x0A2A28: tail playfield/HUD update at 0x0A2B0C..0x0A2B76. */
static int sub_0A2B0C(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        pb_fn_t fn;
        uint32_t ret_pc;
    } seq[18] = {
        { Pb_0A905C, 0x000A2B12u }, { Pb_0A81E8, 0x000A2B18u },
        { Pb_0AFEA6, 0x000A2B1Eu }, { Pb_0B5072, 0x000A2B24u },
        { Pb_0B2362, 0x000A2B2Au }, { Pb_0A8F18, 0x000A2B30u },
        { Pb_0B462E, 0x000A2B36u }, { Pb_0A8436, 0x000A2B3Cu },
        { Pb_0A829E, 0x000A2B42u }, { Pb_0AFEA6, 0x000A2B48u },
        { Pb_0B5096, 0x000A2B4Eu }, { Pb_0B2362, 0x000A2B54u },
        { Pb_0A8F18, 0x000A2B5Au }, { Pb_0B462E, 0x000A2B60u },
        { Pb_0A8474, 0x000A2B66u }, { Pb_0AA012, 0x000A2B6Cu },
        { Pb_0AADEC, 0x000A2B72u }, { Pb_0A2D66, 0x000A2B76u },
    };
    int i, rc;

    for (i = 0; i < 18; i++) {
        push_long(m, r, seq[i].ret_pc);
        if ((rc = seq[i].fn(m, r)) < 0) return rc;
    }
    return 0;
}

int Pb_0A28CC(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd8(m, 0x0041F861u) == 2u) {                /* 0x0A28CC..0x0A28D4 (no capture reaches it yet, not counted) */
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A28D8..0x0A28E0 */
            wr8(m, 0x0041F859u, rd8(m, 0x0041F858u)); /* 0x0A28E2 */
        }
        if (rd8(m, 0x0041F85Eu) == 3u) {            /* 0x0A28EC..0x0A28F4 */
            r->a[0] = 0x00413510u;                  /* 0x0A298A */
            push_long(m, r, 0x000A2994u);           /* 0x0A2990 bsr.w $a2b78 */
            if ((rc = Pb_0A2B78(m, r)) < 0) return rc;
        } else {
            uint32_t save_sp;
            uint16_t d0w;

            wr8(m, 0x0041F85Eu, 2u);                /* 0x0A28F8 */
            wr8(m, 0x0041F875u, 1u);                /* 0x0A2900 */
            r->a[0] = 0x00413510u;                  /* 0x0A2908 */
            push_long(m, r, 0x000A2912u);           /* 0x0A290E bsr.w $a2b78 */
            if ((rc = Pb_0A2B78(m, r)) < 0) return rc;

            save_sp = r->a[7] - 16u;                /* 0x0A2912 movem.l d0-d1/a0-a1,-(a7) */
            r->a[7] = save_sp;
            wr32(m, save_sp + 0u, r->d[0]);
            wr32(m, save_sp + 4u, r->d[1]);
            wr32(m, save_sp + 8u, r->a[0]);
            wr32(m, save_sp + 12u, r->a[1]);

            d0w = rd16(m, 0x0041F776u);             /* 0x0A2916 */
            r->d[0] = set_word(r->d[0], d0w);
            push_word(m, r, d0w);                   /* 0x0A291C */
            r->a[7] -= 2u;                          /* 0x0A291E move.b #$0,-(a7) */
            wr8(m, r->a[7], 0u);
            push_long(m, r, 0x000A2928u);           /* 0x0A2922 jsr $2176.l */
            if ((rc = Pb_002176(m, r)) < 0) return rc;
            r->a[7] += 4u;                          /* 0x0A2928 */

            push_long(m, r, 0x000A292Eu);           /* 0x0A292A bsr.w $a31d6 */
            if ((rc = Pb_0A31D6(m, r)) < 0) return rc;
            push_long(m, r, r->a[1]);               /* 0x0A292E */
            r->a[7] -= 2u;                          /* 0x0A2930 move.b #$0,-(a7) */
            wr8(m, r->a[7], 0u);
            push_long(m, r, 0x000A293Au);           /* 0x0A2934 jsr $22c4.l */
            if ((rc = Pb_0022C4(m, r)) < 0) return rc;
            r->a[7] += 6u;                          /* 0x0A293A */

            r->d[0] = rd32(m, save_sp + 0u);        /* 0x0A293C movem.l (a7)+,d0-d1/a0-a1 */
            r->d[1] = rd32(m, save_sp + 4u);
            r->a[0] = rd32(m, save_sp + 8u);
            r->a[1] = rd32(m, save_sp + 12u);
            r->a[7] += 16u;

            wr32(m, 0x0041F6B4u, 0u);               /* 0x0A2940 */
            wr8(m, 0x0041F863u, 1u);                /* 0x0A2946 */
            if (rd16(m, 0x0041F76Cu) == 3u) {       /* 0x0A294E..0x0A2956 */
                d0w = rd16(m, 0x0041F776u);         /* 0x0A295A */
                r->d[0] = set_word(r->d[0], d0w);
                wr8(m, 0x0041F858u, (uint8_t)d0w);  /* 0x0A2960 */
            }
        }
        wr8(m, 0x0041F875u, 1u);                    /* 0x0A2966 */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A296E */
        wr16(m, 0x0041F772u, 0x001Au);              /* 0x0A2974 */
        wr8(m, 0x00407B90u, 0u);                    /* 0x0A297C */
    } else {
        uint8_t st = rd8(m, 0x0041F85Eu);           /* 0x0A2996..0x0A29DE */
        int fast = 0;

        if (st == 3u) {
            if ((rd8(m, 0x00407955u) & 0x10u) != 0u || (rd8(m, 0x00407959u) & 0x10u) != 0u) {
                fast = 1;
            }
        } else if (st == 1u) {
            if ((rd8(m, 0x00407955u) & 0x10u) != 0u) {
                fast = 1;
            }
        } else if (st == 2u) {
            if ((rd8(m, 0x00407959u) & 0x10u) != 0u) {
                fast = 1;
            }
        }

        if (!fast) {
            uint8_t c5c = rd8(m, 0x0041F85Cu);      /* 0x0A29E0 */
            wr8(m, 0x0041F85Cu, (uint8_t)(c5c - 1u));
            if (c5c >= 1u) {                        /* 0x0A29E8 */
                goto run_frame;
            }
        }

        push_word(m, r, 0x001Au);                   /* 0x0A29EC */
        push_long(m, r, 0x000A29F6u);               /* 0x0A29F0 jsr $3c72.l */
        if ((rc = Pb_003C72(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0A29F6 */

        {
            uint8_t c5b = rd8(m, 0x0041F85Bu);      /* 0x0A29FA */
            wr8(m, 0x0041F85Bu, (uint8_t)(c5b - 1u));
            if (c5b < 1u) {                         /* 0x0A2A02 (no capture reaches it yet, not counted) */
                wr16(m, 0x0041F7DAu, 0u);           /* 0x0A2A06 */
                wr16(m, 0x0041F774u, 0u);           /* 0x0A2A0C */
                wr16(m, 0x0041F772u, 0x000Bu);      /* 0x0A2A12 */
                wr8(m, 0x00407B90u, 0u);            /* 0x0A2A1A */
                push_long(m, r, 0x000A2A24u);       /* 0x0A2A20 bsr.w $a3122 */
                if ((rc = sub_0A3122(m, r)) < 0) return rc;
            }
        }
        wr8(m, 0x0041F85Cu, 0x45u);                 /* 0x0A2B04 */
    }

run_frame:
    if ((rc = sub_0A2B0C(m, r)) < 0) return rc;     /* 0x0A2B0C..0x0A2B72 */
    r->a[7] += 4u;                                  /* 0x0A2B76 rts */
    return 0;
}
