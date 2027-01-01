/* ROM 0x0A1518: handle game-over/continue transition when 0x41F7DA < 0x78 and run per-frame playfield update pipeline. */
#include "pb_auto.h"

/* 0x0A13A8 (no capture reaches it yet, not counted): update active player score mirrors at 0x41F6B0/0x41F6B4 (or clear when 0x41F863 != 0). */
static int sub_0A13A8(const f3mem_t *m, f3regs_t *r)
{
    uint8_t mode;

    if (rd8(m, 0x0041F863u) != 0u) {                /* 0x0A13A8..0x0A13AE (no capture reaches it yet, not counted) */
        wr8(m, 0x0041F863u, 0u);                    /* 0x0A13B0 (no capture reaches it yet, not counted) */
        wr32(m, 0x0041F6B0u, 0u);                   /* 0x0A13B6 (no capture reaches it yet, not counted) */
        wr32(m, 0x0041F6B4u, 0u);                   /* 0x0A13BC (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                              /* 0x0A13C2 (no capture reaches it yet, not counted) */
        return 0;
    }

    mode = rd8(m, 0x0041F85Eu);                     /* 0x0A13C4..0x0A13E0 (no capture reaches it yet, not counted) */
    if (mode == 1u) {
        r->a[0] = 0x00413410u;                      /* 0x0A13E4 (no capture reaches it yet, not counted) */
        wr32(m, 0x0041F6B0u, rd32(m, r->a[0] + 0x78u)); /* 0x0A13EA (no capture reaches it yet, not counted) */
    } else if (mode == 2u) {
        r->a[0] = 0x00413510u;                      /* 0x0A1402 (no capture reaches it yet, not counted) */
        wr32(m, 0x0041F6B4u, rd32(m, r->a[0] + 0x78u)); /* 0x0A1408 (no capture reaches it yet, not counted) */
    } else if (mode == 3u) {
        r->a[0] = 0x00413410u;                      /* 0x0A13F4 (no capture reaches it yet, not counted) */
        wr32(m, 0x0041F6B0u, rd32(m, r->a[0] + 0x78u)); /* 0x0A13FA (no capture reaches it yet, not counted) */
        r->a[0] = 0x00413510u;                      /* 0x0A1402 (no capture reaches it yet, not counted) */
        wr32(m, 0x0041F6B4u, rd32(m, r->a[0] + 0x78u)); /* 0x0A1408 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                  /* 0x0A13E2 (no capture reaches it yet, not counted) */
    return 0;
}

/* 0x003EAC (no capture reaches it yet, not counted): stop all active sound channels in A5-0x1B54 by emitting 0x0486/0x0382 packets via Pb_003C32. */
static int sub_003EAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a1 = 0x00C00000u;
    uint16_t d1w, d2w, d3w;
    int rc;

    r->a[7] = save_sp;                              /* 0x003EAC (no capture reaches it yet, not counted) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);
    wr32(m, save_sp + 24u, r->a[1]);
    wr32(m, save_sp + 28u, r->a[2]);

    r->a[1] = a1;                                   /* 0x003EB0 (no capture reaches it yet, not counted) */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003EB6..0x003EBA (no capture reaches it yet, not counted) */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[3] = 0u;                                   /* 0x003EBC (no capture reaches it yet, not counted) */
    r->d[0] = 0u;                                   /* 0x003EBE (no capture reaches it yet, not counted) */
    d2w = 0x007Fu;                                  /* 0x003EC0 (no capture reaches it yet, not counted) */
    d3w = 0u;

    for (;;) {
        uint32_t a2 = a5 - 0x1B54u;                 /* 0x003EC2 (no capture reaches it yet, not counted) */
        uint32_t idx = (uint32_t)(int32_t)(int16_t)d3w;
        uint8_t d4b = rd8(m, a2 + idx);             /* 0x003EC6 (no capture reaches it yet, not counted) */

        r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
        r->a[2] = a2;
        if (d4b != 0u) {                            /* 0x003ECA (no capture reaches it yet, not counted) */
            wr8(m, a2 + idx, 0u);                   /* 0x003ECC (no capture reaches it yet, not counted) */
            a2 = a5 - 0x1AD4u;                      /* 0x003ED0 (no capture reaches it yet, not counted) */
            wr16(m, a2, 0x0486u);                   /* 0x003ED4 (no capture reaches it yet, not counted) */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003ED8 (no capture reaches it yet, not counted) */
            a2 += 1u;
            wr8(m, a2, 0u);                         /* 0x003EDA (no capture reaches it yet, not counted) */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EE2u);           /* 0x003EDE (no capture reaches it yet, not counted) */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;

            a2 = a5 - 0x1AD4u;                      /* 0x003EE2 (no capture reaches it yet, not counted) */
            wr16(m, a2, 0x0382u);                   /* 0x003EE6 (no capture reaches it yet, not counted) */
            a2 += 2u;
            wr8(m, a2, d4b);                        /* 0x003EEA (no capture reaches it yet, not counted) */
            a2 += 1u;
            r->a[2] = a2;
            push_long(m, r, 0x00003EF0u);           /* 0x003EEC (no capture reaches it yet, not counted) */
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        d3w = (uint16_t)(d3w + 1u);                 /* 0x003EF0 (no capture reaches it yet, not counted) */
        r->d[3] = set_word(r->d[3], d3w);
        if (d2w-- == 0u) break;                     /* 0x003EF2 (no capture reaches it yet, not counted) */
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003EF6 (no capture reaches it yet, not counted) */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003EF8 (no capture reaches it yet, not counted) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003EFC (no capture reaches it yet, not counted) */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[1] = rd32(m, save_sp + 24u);
    r->a[2] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x003F00 (no capture reaches it yet, not counted) */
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

    r->a[7] = save_sp;                              /* 0x003E00 (no capture reaches it yet, not counted) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);                 /* 0x003E04 (no capture reaches it yet, not counted) */
    r->a[1] = a1;                                   /* 0x003E08 (no capture reaches it yet, not counted) */
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x003E0E..0x003E12 (no capture reaches it yet, not counted) */
    r->d[1] = set_word(r->d[1], d1w);

    a0 = rd32(m, a5 - 0x1B5Cu);                     /* 0x003E14 (no capture reaches it yet, not counted) */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x003E18 (no capture reaches it yet, not counted) */
    d0w = rd8(m, a0);                               /* 0x003E1C..0x003E1E (no capture reaches it yet, not counted) */
    a0 += 1u;
    r->a[0] = a0;

    d0w = rd16(m, 0x00003E38u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x003E20 (no capture reaches it yet, not counted) */
    r->d[0] = (uint32_t)d0w;
    push_long(m, r, 0x00003E2Cu);                   /* 0x003E28 (no capture reaches it yet, not counted) */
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
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    d1w = (uint16_t)(d1w + d1w);                    /* 0x003E2C (no capture reaches it yet, not counted) */
    wr16(m, a1 + 0x480u, d1w);                      /* 0x003E2E (no capture reaches it yet, not counted) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x003E32 (no capture reaches it yet, not counted) */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x003E36 (no capture reaches it yet, not counted) */
    return 0;
}

/* 0x0A3122 (no capture reaches it yet, not counted): stop sound 0x41F7F2 if > 0 via 0x003E00, else stop all channels via 0x003EAC. */
static int sub_0A3122(const f3mem_t *m, f3regs_t *r)
{
    int16_t snd = (int16_t)rd16(m, 0x0041F7F2u);    /* 0x0A3122 (no capture reaches it yet, not counted) */
    int rc;

    if (snd <= 0) {                                 /* 0x0A3128..0x0A312A (no capture reaches it yet, not counted) */
        push_long(m, r, 0x000A3120u);               /* 0x0A311A (no capture reaches it yet, not counted) */
        if ((rc = sub_003EAC(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x0A3120 (no capture reaches it yet, not counted) */
        return 0;
    }

    push_word(m, r, (uint16_t)snd);                 /* 0x0A312C (no capture reaches it yet, not counted) */
    push_long(m, r, 0x000A3138u);                   /* 0x0A3132 (no capture reaches it yet, not counted) */
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x0A3138 (no capture reaches it yet, not counted) */
    r->a[7] += 4u;                                  /* 0x0A3120 (no capture reaches it yet, not counted) */
    return 0;
}

/* ROM 0x0A81DC: dispatch to P1 (Pb_0A81E8) or P2 (Pb_0A829E) state save based on 0x41F85E. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A81DC..0x0A81E4 */
        return Pb_0A829E(m, r);
    }
    return Pb_0A81E8(m, r);
}

/* ROM 0x0A842A: dispatch to P1 (Pb_0A8436) or P2 (Pb_0A8474) state restore based on 0x41F85E. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A842A..0x0A8432 */
        return Pb_0A8474(m, r);
    }
    return Pb_0A8436(m, r);
}

/* ROM 0x0B5062: dispatch P1 AI controller if 0x40AFE5==1 and 0x41F772==2, else tail-jump to Pb_0B04CA. */
static int sub_0B5062(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0B5062..0x0B506A */
        wr8(m, 0x0041F831u, 0u);                    /* 0x0B50BE */
        wr8(m, 0x0041F832u, 0u);                    /* 0x0B50C4 */
        if (rd16(m, 0x0041F772u) == 2u) {           /* 0x0B50CA..0x0B50D2 */
            return -1;
        }
    }
    return Pb_0B04CA(m, r);                         /* 0x0B50B8 jmp $b04ca.l */
}

/* partial 0x0A8F18: delegate st==1/2 to Pb_0A8F18, otherwise run non-1/2 pipeline. */
static int sPb_0A8F18(const f3mem_t *m, f3regs_t *r)
{
    uint16_t st = rd16(m, 0x0041F772u);
    int rc;

    if (st == 1u || st == 2u) {
        return Pb_0A8F18(m, r);
    }

    push_long(m, r, 0x000A8F30u);
    if ((rc = Pb_0A9216(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F36u);
    if ((rc = Pb_0ACFDA(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F3Au);
    if ((rc = Pb_0AD0EC(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F40u);
    if ((rc = Pb_0ABCE6(m, r)) < 0) return rc;
    /* 0x0A8F40 jsr $b497a.l: returns immediately when st != 1 && st != 2 && 0x40AFE4 == 0 */
    if (rd8(m, 0x0040AFE4u) != 0u && (rd8(m, 0x0041F838u) & 0x80u) != 0u) return -1;
    push_long(m, r, 0x000A8F4Cu);
    if ((rc = Pb_0ABDAE(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F52u);
    if ((rc = Pb_0ACD18(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F58u);
    if ((rc = Pb_0ACFB6(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F5Eu);
    if ((rc = Pb_0AD2D4(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F64u);
    if ((rc = Pb_0ABBF2(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F6Au);
    if ((rc = Pb_0AD526(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F70u);
    if ((rc = Pb_0AFA34(m, r)) < 0) return rc;
    push_long(m, r, 0x000A8F76u);
    if ((rc = Pb_0A9F80(m, r)) < 0) return rc;

    r->a[7] += 4u;
    return 0;
}

/* partial 0x0AA012: delegate to Pb_0AA012 except for unimplemented w772 == 0x0A branch. */
static int sPb_0AA012(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t w772 = rd16(m, 0x0041F772u);
    uint16_t d0w, d1w, d2w, d3w;
    int rc;

    if (w772 != 0x000Au) {
        return Pb_0AA012(m, r);
    }
    if (rd16(m, 0x0041F76Cu) != 1u) {
        return -1;
    }

    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    wr32(m, r->a[7] + 8u, r->a[2]);
    wr32(m, r->a[7] + 12u, r->a[3]);
    wr32(m, r->a[7] + 16u, r->a[4]);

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
        d1w = 0x0060u;
        d2w = 0x0068u;
        d3w = 0x0130u;
        for (d0w = 0u; d0w < 8u; d0w++) {
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
            r->d[2] = set_word(r->d[2], d2w);
            r->d[3] = set_word(r->d[3], d3w);
            r->a[7] -= 16u;
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, r->d[1]);
            wr32(m, r->a[7] + 8u, r->d[2]);
            wr32(m, r->a[7] + 12u, r->d[3]);
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA62Au + d0w);
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | 2u;
            push_long(m, r, 0x000AA174u);
            if ((rc = Pb_0A9326(m, r)) < 0) return rc;
            r->d[0] = rd32(m, r->a[7] + 0u);
            r->d[1] = rd32(m, r->a[7] + 4u);
            r->d[2] = rd32(m, r->a[7] + 8u);
            r->d[3] = rd32(m, r->a[7] + 12u);
            r->a[7] += 16u;
            push_word(m, r, 0u);
            push_word(m, r, d3w);
            push_word(m, r, d2w);
            push_word(m, r, d1w);
            push_word(m, r, 0u);
            push_long(m, r, r->a[1]);
            push_long(m, r, 0x000AA18Eu);
            if ((rc = Pb_002A70(m, r)) < 0) return rc;
            r->a[7] += 14u;
            d1w = (uint16_t)(d1w + 0x10u);
        }
    }

    d1w = 0x0090u;
    d2w = 0x0090u;
    d3w = 0x0124u;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->d[3]);
    {
        int16_t cnt = (int8_t)rd8(m, 0x0041F85Bu);
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000AA634u + (uint32_t)(int32_t)cnt);
    }
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 3u;
    push_long(m, r, 0x000AA1CAu);
    if ((rc = Pb_0A9326(m, r)) < 0) return rc;
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    push_word(m, r, 0u);
    push_word(m, r, d3w);
    push_word(m, r, d2w);
    push_word(m, r, d1w);
    push_word(m, r, 0u);
    push_long(m, r, r->a[1]);
    push_long(m, r, 0x000AA1E4u);
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 14u;

    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[3] = rd32(m, r->a[7] + 12u);
    r->a[4] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;
    return 0;
}

/* partial 0x0AB082: shared prompt text body for 0x0AB07E (P1) and 0x0AB078 (P2). */
static int sPb_0AB082(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w72 = rd16(m, 0x0041F772u);
    uint16_t w6c = rd16(m, 0x0041F76Cu);
    uint8_t b4c = rd8(m, 0x0041F84Cu);

    if (rd8(m, 0x0040796Fu) == 0u
        && rd8(m, 0x0040AFE5u) == 0u
        && rd8(m, 0x0040AFE4u) == 0u
        && w72 != 0x000Au) {
        r->a[7] += 4u;
        return 0;
    }

    r->d[2] = set_word(r->d[2], 0u);
    if (w6c == 8u) {
        if (rd16(m, 0x00405BE0u) != 0u) {
            if ((b4c & 0x20u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            r->a[1] = 0x000AB13Cu;
            return Pb_0A9C68(m, r);
        }
    } else if (w72 == 1u || w72 == 2u) {
    } else if (w72 == 0x0Au) {
        if ((b4c & 0x20u) == 0u) {
            r->a[1] = 0x000AB130u;
        }
        return Pb_0A9C68(m, r);
    } else {
        if (rd16(m, 0x00405BE0u) != 0u) {
            if ((b4c & 0x20u) == 0u) {
                r->a[7] += 4u;
                return 0;
            }
            r->a[1] = 0x000AB13Cu;
            return Pb_0A9C68(m, r);
        }
    }

    if ((b4c & 0x20u) == 0u) {
        r->a[1] = 0x000AB126u;
    }
    return Pb_0A9C68(m, r);
}

/* partial 0x0AADEC: delegate 0x40AFE4 != 0 to Pb_0AADEC, handle 0x40AFE4 == 0 locally. */
static int sPb_0AADEC(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd8(m, 0x0040AFE4u) != 0u) {
        return Pb_0AADEC(m, r);
    }

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    if (rd16(m, 0x0041F76Cu) != 2u) {
        push_long(m, r, 0x000AAE06u);
        if ((rc = Pb_0AB1A0(m, r)) < 0) return rc;
    } else {
        if (rd8(m, 0x0040AFE5u) == 0u) {
            push_long(m, r, 0x000AAE14u);
            if ((rc = Pb_0AB84C(m, r)) < 0) return rc;
        }
        push_long(m, r, 0x000AAE18u);
        if ((rc = Pb_0ABAA4(m, r)) < 0) return rc;
    }

    if (rd8(m, 0x0040AFE5u) == 0u) {
        r->d[0] = set_word(r->d[0], 0u);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x000AAE36u);
        if ((rc = Pb_08D1D2(m, r)) < 0) return rc;
        r->a[1] = r->a[0];
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = r->a[1];
        if (r->d[0] != 0u) {
            r->d[1] = set_word(r->d[1], 8u);
            push_long(m, r, 0x000AAE46u);
            if ((rc = sPb_0AB082(m, r)) < 0) return rc;
            goto p2_side;
        }
        if (rd8(m, 0x0041F85Eu) == 3u || rd8(m, 0x0041F85Eu) == 1u) {
            if (rd16(m, 0x0041F772u) == 0x000Au) {
                push_long(m, r, 0x000AAEFCu);
                if ((rc = Pb_0AB20E(m, r)) < 0) return rc;
            } else {
                push_long(m, r, 0x000AAEF6u);
                if ((rc = Pb_0AAFF0(m, r)) < 0) return rc;
            }
            goto p2_side;
        }
        if (rd8(m, 0x0040796Fu) == 0u) {
            if (rd16(m, 0x0041F772u) != 0x000Au) {
                goto p2_side;
            }
            push_long(m, r, 0x000AAE90u);
            if ((rc = Pb_0027E2(m, r)) < 0) return rc;
            if ((uint8_t)r->d[0] != 0u) {
                if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                    r->d[1] = set_word(r->d[1], 8u);
                    r->d[2] = set_word(r->d[2], 0u);
                    r->a[1] = 0x000AB068u;
                    push_long(m, r, 0x000AAEDEu);
                    Pb_0A9C68(m, r);
                    goto p2_side;
                }
            } else if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                r->d[1] = set_word(r->d[1], 8u);
                r->d[2] = set_word(r->d[2], 0u);
                r->a[1] = 0x000AB044u;
                push_long(m, r, 0x000AAECEu);
                Pb_0A9C68(m, r);
                goto p2_side;
            }
            r->d[1] = set_word(r->d[1], 8u);
            r->d[2] = set_word(r->d[2], 0u);
            r->a[1] = 0x000AB15Au;
            push_long(m, r, 0x000AAEE4u);
            Pb_0A9C68(m, r);
            goto p2_side;
        }
    }

    r->d[0] = set_word(r->d[0], 0u);
    push_long(m, r, r->a[0]);
    push_long(m, r, 0x000AAEA4u);
    if ((rc = Pb_08D1D2(m, r)) < 0) return rc;
    r->a[1] = r->a[0];
    r->a[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[0] = r->a[1];
    if (r->d[0] != 0u) {
        r->d[1] = set_word(r->d[1], 8u);
        push_long(m, r, 0x000AAEB4u);
        if ((rc = sPb_0AB082(m, r)) < 0) return rc;
    } else {
        push_long(m, r, 0x000AAEBCu);
        if ((rc = Pb_0027E2(m, r)) < 0) return rc;
        if ((uint8_t)r->d[0] != 0u && (rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
            r->d[1] = set_word(r->d[1], 8u);
            r->d[2] = set_word(r->d[2], 0u);
            r->a[1] = 0x000AB068u;
            push_long(m, r, 0x000AAEDEu);
            Pb_0A9C68(m, r);
        } else if ((uint8_t)r->d[0] == 0u && (rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
            r->d[1] = set_word(r->d[1], 8u);
            r->d[2] = set_word(r->d[2], 0u);
            r->a[1] = 0x000AB044u;
            push_long(m, r, 0x000AAECEu);
            Pb_0A9C68(m, r);
        } else {
            r->d[1] = set_word(r->d[1], 8u);
            r->d[2] = set_word(r->d[2], 0u);
            r->a[1] = 0x000AB15Au;
            push_long(m, r, 0x000AAEE4u);
            Pb_0A9C68(m, r);
        }
    }

p2_side:
    if (rd8(m, 0x0040796Au) != 0u) {
        if (rd8(m, 0x0040AFE5u) == 0u) {
            r->d[0] = set_word(r->d[0], 1u);
            push_long(m, r, r->a[0]);
            push_long(m, r, 0x000AAF24u);
            if ((rc = Pb_08D1D2(m, r)) < 0) return rc;
            r->a[1] = r->a[0];
            r->a[0] = rd32(m, r->a[7]);
            r->a[7] += 4u;
            r->d[0] = r->a[1];
            if (r->d[0] != 0u) {
                r->d[1] = set_word(r->d[1], 0xD0u);
                push_long(m, r, 0x000AAF34u);
                if ((rc = sPb_0AB082(m, r)) < 0) return rc;
                goto done;
            }
            if (rd8(m, 0x0041F85Eu) == 3u || rd8(m, 0x0041F85Eu) == 2u) {
                if (rd16(m, 0x0041F772u) == 0x000Au) {
                    push_long(m, r, 0x000AAFEAu);
                    if ((rc = Pb_0AB208(m, r)) < 0) return rc;
                } else {
                    push_long(m, r, 0x000AAFE4u);
                    if ((rc = Pb_0AB164(m, r)) < 0) return rc;
                }
                goto done;
            }
            if (rd8(m, 0x0040796Fu) == 0u) {
                if (rd16(m, 0x0041F772u) != 0x000Au) {
                    goto done;
                }
                push_long(m, r, 0x000AAF7Eu);
                if ((rc = Pb_0027E2(m, r)) < 0) return rc;
                if ((uint8_t)r->d[0] != 0u) {
                    if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                        push_long(m, r, 0x000AAFCCu);
                        if ((rc = Pb_0AB050(m, r)) < 0) return rc;
                        goto done;
                    }
                } else if ((rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                    push_long(m, r, 0x000AAFBCu);
                    if ((rc = Pb_0AB02C(m, r)) < 0) return rc;
                    goto done;
                }
                push_long(m, r, 0x000AAFD2u);
                if ((rc = Pb_0AB142(m, r)) < 0) return rc;
                goto done;
            }
        }

        r->d[0] = set_word(r->d[0], 1u);
        push_long(m, r, r->a[0]);
        push_long(m, r, 0x000AAF92u);
        if ((rc = Pb_08D1D2(m, r)) < 0) return rc;
        r->a[1] = r->a[0];
        r->a[0] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->d[0] = r->a[1];
        if (r->d[0] != 0u) {
            r->d[1] = set_word(r->d[1], 0xD0u);
            push_long(m, r, 0x000AAFA2u);
            if ((rc = sPb_0AB082(m, r)) < 0) return rc;
        } else {
            push_long(m, r, 0x000AAFAAu);
            if ((rc = Pb_0027E2(m, r)) < 0) return rc;
            if ((uint8_t)r->d[0] != 0u && (rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                push_long(m, r, 0x000AAFCCu);
                if ((rc = Pb_0AB050(m, r)) < 0) return rc;
            } else if ((uint8_t)r->d[0] == 0u && (rd8(m, 0x0041F84Cu) & 0x20u) != 0u) {
                push_long(m, r, 0x000AAFBCu);
                if ((rc = Pb_0AB02C(m, r)) < 0) return rc;
            } else {
                push_long(m, r, 0x000AAFD2u);
                if ((rc = Pb_0AB142(m, r)) < 0) return rc;
            }
        }
    }

done:
    r->a[0] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;
    return 0;
}

static int emit_continue_records(const f3mem_t *m, f3regs_t *r, uint32_t player_addr,
                                 uint8_t side, uint32_t ret1, uint32_t ret2,
                                 uint32_t ret3, uint32_t ret4, uint32_t ret5,
                                 uint32_t ret6, uint32_t ret7)
{
    uint32_t save_sp = r->a[7] - 16u;
    uint16_t d0w;
    uint32_t d1;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    r->a[0] = player_addr;
    d0w = rd16(m, 0x0041F776u);
    d1 = rd32(m, player_addr + 0x78u);
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = d1;
    push_word(m, r, d0w);
    push_long(m, r, d1);
    r->a[7] -= 2u;
    wr8(m, r->a[7], side);
    push_long(m, r, ret1);
    if ((rc = Pb_0021DE(m, r)) < 0) return rc;
    r->a[7] += 8u;

    push_long(m, r, ret2);
    if ((rc = Pb_0A3246(m, r)) < 0) return rc;
    push_long(m, r, r->a[1]);
    r->a[7] -= 2u;
    wr8(m, r->a[7], side);
    push_long(m, r, ret3);
    if ((rc = Pb_0022C4(m, r)) < 0) return rc;
    r->a[7] += 6u;

    push_long(m, r, ret4);
    if ((rc = Pb_0A31D6(m, r)) < 0) return rc;
    push_long(m, r, r->a[1]);
    r->a[7] -= 2u;
    wr8(m, r->a[7], side);
    push_long(m, r, ret5);
    if ((rc = Pb_0022C4(m, r)) < 0) return rc;
    r->a[7] += 6u;

    r->a[0] = player_addr;
    r->d[0] = (uint32_t)rd8(m, player_addr + 0x3Fu);
    push_long(m, r, ret6);
    if ((rc = Pb_0A313E(m, r)) < 0) return rc;
    push_long(m, r, r->a[1]);
    r->a[7] -= 2u;
    wr8(m, r->a[7], side);
    push_long(m, r, ret7);
    if ((rc = Pb_0022C4(m, r)) < 0) return rc;
    r->a[7] += 6u;

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[7] = save_sp + 16u;
    return 0;
}

int Pb_0A1518(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    if (rd8(m, 0x0040AFE4u) == 0u) {                /* 0x0A1518..0x0A151E tst.b $40afe4.l ; bne.w $a16c6 */
        uint16_t t = (uint16_t)(rd16(m, 0x0041F7DAu) + 1u); /* 0x0A1522 addi.w #$1, $41f7da.l */
        wr16(m, 0x0041F7DAu, t);
        if (t < 0x0078u) {                          /* 0x0A152A..0x0A1532 cmpi.w #$78, $41f7da.l ; bcc.w $a16c6 */
            push_long(m, r, 0x000A153Au);           /* 0x0A1536 bsr.w $a13a8 */
            if ((rc = sub_0A13A8(m, r)) < 0) return rc;

            if (rd8(m, 0x0040796Eu) == 0u) {        /* 0x0A153A..0x0A1540 tst.b $40796e.l ; bne.b $a1568 */
                push_long(m, r, 0x000A1546u);       /* 0x0A1542 bsr.w $a3122 */
                if ((rc = sub_0A3122(m, r)) < 0) return rc;
                wr16(m, 0x0041F7DAu, 0u);           /* 0x0A1546 clr.w $41f7da.l */
                wr16(m, 0x0041F774u, 0u);           /* 0x0A154C clr.w $41f774.l */
                wr16(m, 0x0041F772u, 0x000Bu);      /* 0x0A1552 move.w #$b, $41f772.l */
                wr8(m, 0x00407B90u, 0u);            /* 0x0A155A clr.b $407b90.l */
                push_long(m, r, 0x000A1564u);       /* 0x0A1560 bsr.w $a3122 */
                if ((rc = sub_0A3122(m, r)) < 0) return rc;
                goto L_0A16C6;                      /* 0x0A1564 bra.w $a16c6 */
            } else {
                uint8_t p = rd8(m, 0x0041F85Eu);
                if (p == 1u) {                      /* 0x0A1568..0x0A1570 cmpi.b #$1, $41f85e.l ; bne.b $a15de */
                    if ((rc = emit_continue_records(m, r, 0x00413410u, 0u, /* 0x0A1572..0x0A15DC */
                            0x000A1594u, 0x000A159Au, 0x000A15A6u, 0x000A15ACu,
                            0x000A15B8u, 0x000A15CAu, 0x000A15D6u)) < 0) return rc;
                } else if (p == 2u) {               /* 0x0A15DE..0x0A15E6 cmpi.b #$2, $41f85e.l ; bne.b $a1652 */
                    if ((rc = emit_continue_records(m, r, 0x00413510u, 1u, /* 0x0A15E8..0x0A164E */
                            0x000A160Au, 0x000A1610u, 0x000A161Cu, 0x000A1622u,
                            0x000A162Eu, 0x000A1640u, 0x000A164Cu)) < 0) return rc;
                }

                wr8(m, 0x0041F85Bu, 9u);            /* 0x0A1652 move.b #$9, $41f85b.l */
                wr8(m, 0x0041F85Cu, 0x45u);         /* 0x0A165A move.b #$45, $41f85c.l */
                wr16(m, 0x0041F774u, 0u);           /* 0x0A1662 clr.w $41f774.l */
                wr16(m, 0x0041F7DAu, 0u);           /* 0x0A1668 clr.w $41f7da.l */
                wr8(m, 0x0041F875u, 0u);            /* 0x0A166E clr.b $41f875.l */
                wr8(m, 0x0041F873u, p);             /* 0x0A1674 move.b $41f85e.l, $41f873.l */
                if (p == 1u) {                      /* 0x0A167E..0x0A1686 cmpi.b #$1, $41f85e.l ; bne.b $a1690 */
                    r->a[0] = 0x00413410u;          /* 0x0A1688..0x0A168E lea.l $413410.l, a0 ; bra.b $a1696 */
                } else {
                    r->a[0] = 0x00413510u;          /* 0x0A1690 lea.l $413510.l, a0 */
                }
                {
                    uint8_t d0b = rd8(m, r->a[0] + 0x3Fu); /* 0x0A1696 */
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
                    wr8(m, 0x0041F874u, d0b);       /* 0x0A169A */
                }
                wr16(m, 0x0041F772u, 0x000Au);      /* 0x0A16A0 move.w #$a, $41f772.l */
                wr8(m, 0x0041F87Cu, p);             /* 0x0A16A8 move.b $41f85e.l, $41f87c.l */
                wr8(m, 0x0041F85Fu, 0u);            /* 0x0A16B2 clr.b $41f85f.l */
                wr8(m, 0x0040AFCAu, 0u);            /* 0x0A16B8 clr.b $40afca.l */
                wr16(m, 0x0041F7F2u, 0x00BAu);      /* 0x0A16BE move.w #$ba, $41f7f2.l */
            }
        }
    }

L_0A16C6:
    push_long(m, r, 0x000A16CCu);                   /* 0x0A16C6 jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;

    push_long(m, r, 0x000A16D2u);                   /* 0x0A16CC jsr $afea6.l */
    if ((rc = Pb_0AFEA6(m, r)) < 0) return rc;

    push_long(m, r, 0x000A16D8u);                   /* 0x0A16D2 jsr $b5062.l */
    if ((rc = sub_0B5062(m, r)) < 0) return rc;

    push_long(m, r, 0x000A16DEu);                   /* 0x0A16D8 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;

    push_long(m, r, 0x000A16E4u);                   /* 0x0A16DE jsr $a8f18.l */
    if ((rc = sPb_0A8F18(m, r)) < 0) return rc;

    push_long(m, r, 0x000A16EAu);                   /* 0x0A16E4 jsr $b462e.l */
    if ((rc = Pb_0B462E(m, r)) < 0) return rc;

    push_long(m, r, 0x000A16F0u);                   /* 0x0A16EA jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;

    push_long(m, r, 0x000A16F6u);                   /* 0x0A16F0 jsr $aa012.l */
    if ((rc = sPb_0AA012(m, r)) < 0) return rc;

    push_long(m, r, 0x000A16FCu);                   /* 0x0A16F6 jsr $aadec.l */
    if ((rc = sPb_0AADEC(m, r)) < 0) return rc;

    push_long(m, r, 0x000A1700u);                   /* 0x0A16FC bsr.w $a2d66 */
    if ((rc = Pb_0A2D66(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x0A1700 rts */
    return 0;
}
