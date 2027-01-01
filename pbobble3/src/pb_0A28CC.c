/* ROM 0x0A28CC: handle P2 continue selection and countdown tick, then run playfield/HUD update at 0x0A2B0C. */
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

/* ROM 0x0A3122: stop sound RAM_41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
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

/* Local fallback for 0ABBF2 calling full Pb_0AE492 (not counted here). */
static int sub_0ABBF2_fallback(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d2 = (uint32_t)rd8(m, a0 + 0x56u);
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

    uint8_t save6 = rd8(m, a0 + 6u);
    uint8_t save7 = rd8(m, a0 + 7u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | save6;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | save7;
    wr8(m, a0 + 6u, rd8(m, a0 + 0x58u));
    wr8(m, a0 + 7u, rd8(m, a0 + 0x59u));

    push_long(m, r, 0x000ABC68u);
    if (Pb_0AE492(m, r) < 0) return -1;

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
                if ((b & 0x02u) != 0u) {
                    wr8(m, a0 + 0x56u, 6u);
                } else {
                    wr8(m, a0 + 0x56u, 1u);
                }
            }
        }
    }

    r->a[7] += 4u;
    return 0;
}

/* Local fallback for 0B497A aim guide dots (not counted here). */
static int sub_0B497A_fallback(const f3mem_t *m, f3regs_t *r)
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
        uint16_t d0w, d1w, d2w;
        uint32_t a3, a4 = r->a[4];
        uint16_t m6e = rd16(m, 0x0041F76Eu);
        uint32_t d0l;

        wr8(m, a0 + 0x15u, b2);
        push_long(m, r, 0x000B49C8u);
        push_long(m, r, r->a[4]);
        push_long(m, r, r->a[3]);
        push_long(m, r, r->a[2]);
        push_long(m, r, r->a[1]);
        push_long(m, r, r->a[0]);
        push_long(m, r, r->d[2]);
        push_long(m, r, r->d[1]);
        push_long(m, r, r->d[0]);
        if (m6e == 0u) a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001170C0u : 0x001172BCu;
        else if (m6e == 1u) a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00180404u : 0x00180600u;
        else a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001540E4u : 0x001542E0u;
        d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
        a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w);
        d1w = 0u;
        for (;;) {
            d2w = rd16(m, a2);
            if ((int16_t)d2w < 0) {
                if (m6e == 0u || m6e == 1u) wr16(m, 0x0041F78Cu, 0x2000u);
                else { wr32(m, 0x0041F680u, 0xFFFFFFFFu); wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u)); }
                goto cc6_done;
            }
            a3 = a4 + (uint32_t)(int32_t)(int16_t)d2w;
            if ((rd8(m, a3) & 0x80u) != 0u) {
                wr32(m, 0x0041F680u, a4 + (uint32_t)(int32_t)(int16_t)d2w);
                wr16(m, 0x0041F78Cu, rd16(m, a2 + 6u));
                break;
            }
            d1w = (uint16_t)(d1w + 1u);
            a2 += 8u;
        }
        if (m6e == 0u) a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00132308u : 0x00132504u;
        else if (m6e == 1u) a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x001A4DDCu : 0x001A4FD8u;
        else a2 = ((rd8(m, 0x0041F838u) & 0x02u) != 0u) ? 0x00167B9Cu : 0x00167D98u;
        d0w = (uint16_t)((int16_t)(int8_t)rd8(m, a0 + 0x10u) << 2);
        a2 = rd32(m, a2 + (uint32_t)(int32_t)(int16_t)d0w);
        a2 += (uint32_t)(uint16_t)(d1w * 10u);
        wr8(m, 0x0041F855u, rd8(m, a2 + 8u));
        wr8(m, 0x0041F856u, rd8(m, a2 + 9u));
        d2w = rd16(m, a2);
        wr32(m, 0x0041F694u, a4 + (uint32_t)(int32_t)(int16_t)d2w);
cc6_done:
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[2] = rd32(m, r->a[7] + 8u);
        r->a[0] = rd32(m, r->a[7] + 12u);
        r->a[1] = rd32(m, r->a[7] + 16u);
        r->a[2] = rd32(m, r->a[7] + 20u);
        r->a[3] = rd32(m, r->a[7] + 24u);
        r->a[4] = rd32(m, r->a[7] + 28u);
        r->a[7] += 36u;
        d0w = rd16(m, 0x0041F78Cu);
        wr16(m, a0 + 0xB8u, d0w);
        d0l = rd32(m, 0x0041F694u);
        r->d[0] = d0l;
        wr32(m, a0 + 0xBCu, d0l);
    }
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xB8u));
    wr16(m, a0 + 0xBAu, (uint16_t)r->d[0]);
    push_long(m, r, r->a[4]); push_long(m, r, r->a[3]); push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]); push_long(m, r, r->a[0]); push_long(m, r, r->d[4]);
    push_long(m, r, r->d[3]); push_long(m, r, r->d[2]); push_long(m, r, r->d[1]);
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
    wr32(m, a2 + 0x20u, d0); wr32(m, a2 + 0x28u, 0u);
    wr32(m, a2 + 0x24u, d1); wr32(m, a2 + 0x2Cu, 0u);
    wr8(m, a2, 0x80u); wr8(m, a2 + 1u, 0u);
    wr16(m, a2 + 0x0Cu, rd16(m, a0 + 0x0Cu));
    wr16(m, a2 + 0x0Eu, rd16(m, a0 + 0x0Eu));
    wr8(m, a0 + 0x88u, 0u); wr8(m, a0 + 0x89u, 0u);
    r->d[0] = d0; r->d[1] = 0x0000000Fu; r->a[1] = 0x0000A65Cu; r->a[2] = a2;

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
            push_long(m, r, r->a[2]); push_long(m, r, r->a[0]); push_long(m, r, r->d[0]);
            r->a[0] = a2;
            push_long(m, r, 0x000B4A9Eu);
            Pb_0B4EBE(m, r);
            push_long(m, r, 0x000B4AA2u);
            Pb_0B39F8(m, r);
            r->d[0] = rd32(m, r->a[7] + 0u); r->a[0] = rd32(m, r->a[7] + 4u); r->a[2] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            wr16(m, a0 + 0xBAu, (uint16_t)(rd16(m, a0 + 0xBAu) - 1u));
            if (rd16(m, a0 + 0xBAu) == 0u) {
                r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
                goto b49_done;
            }
            cnt0 = (uint16_t)(cnt0 - 1u);
            if (cnt0 == 0xFFFFu) { r->d[0] = set_word(r->d[0], 0xFFFFu); break; }
            r->d[0] = set_word(r->d[0], cnt0);
        }
        if (rd8(m, a0 + 0x88u) < 2u) {
            wr8(m, a0 + 0x88u, (uint8_t)(rd8(m, a0 + 0x88u) + 1u));
        } else {
            uint8_t c2 = rd8(m, a0 + 2u);
            push_long(m, r, r->a[2]); push_long(m, r, r->d[1]);
            if (rd16(m, 0x0041F78Cu) != 0x2000u) {
                uint32_t a1p = rd32(m, 0x0041F694u);
                uint32_t tbl;
                int16_t dir;
                int8_t c, row;
                uint8_t res = 0xFFu;
                if (c2 == 0x21u || c2 == 0x22u) {
                    for (uint8_t k = 0u; k < 6u; k++) {
                        if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) tbl = ((rd8(m, a1p + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
                        else tbl = ((rd8(m, a1p + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
                        dir = (int16_t)(int8_t)k;
                        c = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1p + 4u));
                        row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1p + 5u));
                        if ((uint8_t)row < 0x0Fu && row >= 0 && c >= 0 && (uint8_t)c < rd8(m, 0x0041F828u)) {
                            uint16_t idx = (uint16_t)(((uint16_t)(uint8_t)row * rd8(m, 0x0041F828u)) + (uint8_t)c) << 4;
                            res = rd8(m, r->a[4] + (uint32_t)(int32_t)(int16_t)idx + 2u);
                        } else res = 0xFFu;
                        if (res < 9u) { d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u); goto b49_got; }
                    }
                } else {
                    for (uint8_t k = 0u; k < 6u; k++) {
                        if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) tbl = ((rd8(m, a1p + 5u) & 0x01u) != 0u) ? 0x000B1500u : 0x000B150Cu;
                        else tbl = ((rd8(m, a1p + 5u) & 0x01u) == 0u) ? 0x000B1500u : 0x000B150Cu;
                        dir = (int16_t)(int8_t)k;
                        c = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2)) + (int8_t)rd8(m, a1p + 4u));
                        row = (int8_t)((int8_t)rd8(m, tbl + (uint32_t)(dir * 2 + 1)) + (int8_t)rd8(m, a1p + 5u));
                        if ((uint8_t)row < 0x0Fu && row >= 0 && c >= 0 && (uint8_t)c < rd8(m, 0x0041F828u)) {
                            uint16_t idx = (uint16_t)(((uint16_t)(uint8_t)row * rd8(m, 0x0041F828u)) + (uint8_t)c) << 4;
                            res = rd8(m, r->a[4] + (uint32_t)(int32_t)(int16_t)idx + 2u);
                        } else res = 0xFFu;
                        if (res == c2) { d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u); goto b49_got; }
                    }
                }
            }
            if (c2 == 0x21u || c2 == 0x22u) d3w = (uint16_t)((rd16(m, 0x0041F84Cu) & 7u) + 0x0108u);
            else d3w = (uint16_t)((int16_t)(int8_t)(c2 - 1u) + 0x0108u);
b49_got:
            r->d[3] = set_word(r->d[3], d3w);
            r->d[1] = rd32(m, r->a[7] + 0u); r->a[2] = rd32(m, r->a[7] + 4u); r->a[7] += 8u;
            x = (uint16_t)(rd16(m, a2 + 0x0Cu) + rd16(m, 0x0041F784u) + 6u);
            y = (uint16_t)(rd16(m, a2 + 0x0Eu) + rd16(m, 0x0041F786u) + 6u);
            r->d[1] = set_word(r->d[1], x); r->d[2] = set_word(r->d[2], y);
            push_word(m, r, 0u); push_word(m, r, d3w); push_word(m, r, y);
            push_word(m, r, x); push_word(m, r, 0u); push_long(m, r, 0x0001C93Eu);
            push_long(m, r, 0x000B4BBAu); Pb_002A70(m, r); r->a[7] += 14u;
        }
        r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
        if (cnt1 == 0u) { r->d[1] = set_word(r->d[1], 0xFFFFu); break; }
        r->d[1] = set_word(r->d[1], (uint16_t)(cnt1 - 1u));
    }
b49_done:
    r->d[0] = rd32(m, r->a[7] + 0u); r->d[1] = rd32(m, r->a[7] + 4u); r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u); r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u); r->a[1] = rd32(m, r->a[7] + 24u); r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u); r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 44u;
    return 0;
}

/* Local fallback for 0A8F18's uncaptured st != 1 && st != 2 path (0A8F2C..0A8F76, not counted here). */
static int sub_0A8F2C_fallback(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x000A8F30u); if ((rc = Pb_0A9216(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F36u); if ((rc = Pb_0ACFDA(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F3Au); if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F40u); if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F46u); if ((rc = sub_0B497A_fallback(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F4Cu); if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F52u); if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F58u); if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F5Eu); if ((rc = Pb_0AD2D4(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F64u); if ((rc = sub_0ABBF2_fallback(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F6Au); if ((rc = Pb_0AD526(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F70u); if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F76u); if ((rc = Pb_0A9F80(m, r)) < 0) return rc;
    r->a[7] += 4u;
    return 0;
}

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
        if ((rc = seq[i].fn(m, r)) < 0) {
            if (seq[i].fn == Pb_0A8F18 && rd16(m, 0x0041F772u) != 1u && rd16(m, 0x0041F772u) != 2u) {
                rc = sub_0A8F2C_fallback(m, r);
                if (rc < 0) return rc;
            } else {
                return rc;
            }
        }
    }
    return 0;
}

int Pb_0A28CC(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    /* 0x0A2986 is dead code right after unconditional 0x0A2982 bra.w $a2b0c; never reached by the game. */
    if (r->pc == 0x000A2986u) {
        r->pc = 0x000A2A68u;                        /* 0x0A2986 bra.w $a2a68 */
        return 0;
    }

    if (rd8(m, 0x0041F861u) == 2u) {                /* 0x0A28CC..0x0A28D4 */
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A28D8..0x0A28E0 */
            wr8(m, 0x0041F859u, rd8(m, 0x0041F858u)); /* 0x0A28E2 */
        }
        if (rd8(m, 0x0041F85Eu) == 3u) {            /* 0x0A28EC..0x0A28F4 */
            r->a[0] = 0x00413510u;                  /* 0x0A298A */
            push_long(m, r, 0x000A2994u);           /* 0x0A2990 bsr.w $a2b78 */
            if ((rc = Pb_0A2B78(m, r)) < 0) return rc;
            goto L_0A2966;                          /* 0x0A2994 bra.b $a2966 */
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
L_0A2966:
        wr8(m, 0x0041F875u, 1u);                    /* 0x0A2966 */
        wr16(m, 0x0041F7DAu, 0u);                   /* 0x0A296E */
        wr16(m, 0x0041F772u, 0x001Au);              /* 0x0A2974 */
        wr8(m, 0x00407B90u, 0u);                    /* 0x0A297C */
        goto run_frame;                             /* 0x0A2982 bra.w $a2b0c */
    } else {
        uint8_t st = rd8(m, 0x0041F85Eu);           /* 0x0A2996 cmpi.b #$3, $41f85e.l */
        int fast = 0;

        if (st == 3u) {                             /* 0x0A299E beq.b $a29cc */
            if ((rd8(m, 0x00407955u) & 0x10u) != 0u) { /* 0x0A29CC btst.b #$4, $407955.l ; 0x0A29D4 bne.b $a29ec */
                fast = 1;
            } else if ((rd8(m, 0x00407959u) & 0x10u) != 0u) { /* 0x0A29D6 btst.b #$4, $407959.l ; 0x0A29DE bne.b $a29ec */
                fast = 1;
            }
        } else if (st == 1u) {                      /* 0x0A29A0 cmpi.b #$1, $41f85e.l ; 0x0A29A8 bne.b $a29b6 */
            if ((rd8(m, 0x00407955u) & 0x10u) != 0u) { /* 0x0A29AA btst.b #$4, $407955.l ; 0x0A29B2 bne.b $a29ec */
                fast = 1;
            } else {
                fast = 0;                           /* 0x0A29B4 bra.b $a29e0 */
            }
        } else if (st == 2u) {                      /* 0x0A29B6 cmpi.b #$2, $41f85e.l ; 0x0A29BE bne.b $a29e0 */
            if ((rd8(m, 0x00407959u) & 0x10u) != 0u) { /* 0x0A29C0 btst.b #$4, $407959.l ; 0x0A29C8 bne.b $a29ec */
                fast = 1;
            } else {
                fast = 0;                           /* 0x0A29CA bra.b $a29e0 */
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
            if (c5b < 1u) {                         /* 0x0A2A02 */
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
    if (r->pc == 0x000A28CCu) {
        r->pc = 0x000A2B0Cu;
        return 0;
    }
    if ((rc = sub_0A2B0C(m, r)) < 0) return rc;     /* 0x0A2B0C..0x0A2B72 */
    r->a[7] += 4u;                                  /* 0x0A2B76 rts */
    return 0;
}
