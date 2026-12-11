/* ROM 0x06656E: dispatch enemy setup by A4+0x42 (0/1: 0x0665A4; 2: 0x0665FE; 3: 0x066624), run trail update and draw. */
#include "gl_auto.h"

/* ROM 0x047DEA: seed an animation descriptor at A3 from tables 0x047ECC (D1) and 0x047EEC (D0). */
static void s_047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];

    wr16(m, a3, 0xFFFFu);
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu + (uint32_t)(int16_t)d1w * 4u));
    r->a[0] = rd32(m, 0x00047EECu + (uint32_t)(int16_t)d0w * 4u);
    wr32(m, a3 + 0x08u, rd32(m, r->a[0]));
    r->a[0] += 4u;
    wr16(m, a3 + 0x02u, rd16(m, r->a[0]));
    r->a[0] += 2u;
    wr32(m, a3 + 0x04u, r->a[0]);
    r->a[7] += 4u;
}

/* ROM 0x0307F4: lea $3c(a4), a0 ; fall into Gl_0307F8. */
static int s_0307F4(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;                           /* 0x0307F4 lea.l $3c(a4), a0 */
    return Gl_0307F8(m, r);
}

static int run_066C78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d1w, d3w, flash;
    uint32_t d0, d1, d2;

    /* 0x066C78..0x066C96: compute distance/angle from A4+8/+C to A4+0x78/+0x7C */
    r->d[0] = 0u;
    r->d[1] = 0u;
    r->d[2] = rd32(m, a4 + 0x78u) - rd32(m, a4 + 0x08u);
    r->d[3] = rd32(m, a4 + 0x7Cu) - rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x00066C92u);
    if (Gl_00A6EA(m, r) < 0)
        return -1;

    d1w = (uint16_t)r->d[1];
    if (d1w <= 0x0100u) {                                /* 0x066C92..0x066C96 cmpi.w #$100, d1 ; bls.b $66ce8 */
        wr32(m, a4 + 0x78u, rd32(m, a4 + 0x08u));        /* 0x066CE8 */
        wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x0Cu));        /* 0x066CEE */
    } else {
        if (rd8(m, a4 + 0x64u) != 0u) {                  /* 0x066C98..0x066C9C tst.b $64(a4) ; beq.b */
            /* 0x066C9E..0x066CA4 (no capture reaches it yet, not counted) */
            if (d1w >= 0x0700u) {
                r->d[1] = set_word(r->d[1], 0x0600u);
                goto l_066CD2;
            }
            goto l_066CAC;
        }
        if (d1w >= 0x0500u) {                            /* 0x066CA6..0x066CAA */
            r->d[1] = set_word(r->d[1], 0x0400u);        /* 0x066CCE */
            goto l_066CD2;
        }
l_066CAC:
        d1w >>= 2;                                       /* 0x066CAC lsr.w #2, d1 */
        if (d1w < 0x0080u)                               /* 0x066CAE..0x066CB4 */
            d1w = 0x0080u;
        r->d[1] = set_word(r->d[1], d1w);
        push_long(m, r, 0x00066CBEu);                    /* 0x066CB8 jsr $4b638.l */
        if (Gl_04B638(m, r) < 0)
            return -1;
        wr32(m, a4 + 0x78u, rd32(m, a4 + 0x78u) - r->d[0]); /* 0x066CBE */
        wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x7Cu) - r->d[1]); /* 0x066CC2 */
        goto l_066CF4;
l_066CD2:
        push_long(m, r, 0x00066CD8u);                    /* 0x066CD2 jsr $4b638.l */
        if (Gl_04B638(m, r) < 0)
            return -1;
        d0 = rd32(m, a4 + 0x08u) + r->d[0];              /* 0x066CD8 */
        d1 = rd32(m, a4 + 0x0Cu) + r->d[1];              /* 0x066CDC */
        r->d[0] = d0;
        r->d[1] = d1;
        wr32(m, a4 + 0x78u, d0);                         /* 0x066CE0 */
        wr32(m, a4 + 0x7Cu, d1);
    }

l_066CF4:
    d0 = rd32(m, a4 + 0x10u);                            /* 0x066CF4 */
    if (d0 != 0u)                                        /* 0x066CF8 */
        d0 += 0x00000100u;                               /* 0x066CFA */
    r->d[0] = d0;
    wr32(m, a4 + 0x80u, d0);                             /* 0x066D00 */

    if (rd32(m, a4 + 0x10u) == 0u) {                     /* 0x066D04..0x066D08 */
        /* 0x066D0A..0x066D2E (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00066D10u);
        if (Gl_025632(m, r) < 0)
            return -1;
        d0 = set_word(r->d[0], (uint16_t)r->d[1]);
        r->d[0] = d0;
        if ((uint16_t)d0 != 0u) {
            uint16_t dmg = (uint16_t)((d0 & 0x3FFFu) << 2);
            d0 = set_word(d0, dmg);
            r->d[0] = d0;
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);
            wr16(m, a4 + 0x36u, hp);
            if ((int16_t)hp < 0)
                return -1;                               /* 0x066E9C */
            if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
                wr16(m, a4 + 0x3Au, 1u);
        }
    }

    push_long(m, r, 0x00066D36u);                        /* 0x066D30 jsr $307f4.l */
    if (s_0307F4(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                       /* 0x066D36 (checks Z from 0307F8; let us verify) */
        /* 0x066D3A..0x066D52 (no capture reaches it yet, not counted) */
        uint16_t dmg = (uint16_t)((uint16_t)r->d[1] & 0x3FFFu);
        r->d[0] = set_word(r->d[0], dmg);
        uint16_t hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);
        wr16(m, a4 + 0x36u, hp);
        if ((int16_t)hp < 0)
            return -1;
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    if (rd8(m, a4 + 0x42u) == 2u) {                      /* 0x066D54..0x066D5A */
        /* 0x066D74..0x066DAC (no capture reaches it yet, not counted) */
        return -1;
    }

    d2 = rd32(m, a4 + 0x10u);                            /* 0x066D5C */
    r->d[2] = d2;
    if (d2 == 0u) {                                      /* 0x066D60 */
        /* 0x066D6E (no capture reaches it yet, not counted) */
        d3w = 0x0018u;
    } else {
        push_long(m, r, 0x00066D68u);                    /* 0x066D62 jsr $28c36.l */
        if (Gl_028C36(m, r) < 0)
            return -1;
        d3w = (uint16_t)(r->d[3] + 0x34u);               /* 0x066D68 addi.w #$34, d3 */
    }
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a4 + 0x46u, d3w);                            /* 0x066DCE move.w d3, $46(a4) */
    r->a[0] = 0x000C1078u;                               /* 0x066DD2 lea.l $c1078.l, a0 */
    r->d[5] = (uint32_t)((uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4); /* 0x066DD8..0x066DE2 */
    if (rd8(m, a4 + 0x42u) > 1u) {                       /* 0x066DE4..0x066DEA */
        /* 0x066DEC..0x066DF8 (no capture reaches it yet, not counted) */
        r->d[0] = rd32(m, a4 + 0x08u);
        r->d[1] = rd32(m, a4 + 0x0Cu);
        r->d[2] = rd32(m, a4 + 0x10u);
        push_long(m, r, 0x00066DF8u);
        if (Gl_02B310(m, r) < 0)
            return -1;
        d3w = rd16(m, a4 + 0x46u);
        r->d[3] = set_word(r->d[3], d3w);
    }

    flash = rd16(m, a4 + 0x3Au);                         /* 0x066DFC */
    if ((int16_t)flash >= 0) {                           /* 0x066E00 */
        flash = (uint16_t)(flash - 1u);                  /* 0x066E02 */
        wr16(m, a4 + 0x3Au, flash);
        if ((int16_t)flash >= 0) {                       /* 0x066E06 */
            d3w = (uint16_t)((d3w & 0x00C0u) + 2u);      /* 0x066E08..0x066E0C */
            r->d[3] = set_word(r->d[3], d3w);
        }
    }

    r->d[0] = rd32(m, a4 + 0x08u);                       /* 0x066E10 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    if (r->d[2] == 0u) {                                 /* 0x066E1A */
        /* 0x066E1C (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00066E2Au);
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x00066E2Au);                    /* 0x066E24 jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);              /* 0x066E2A */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x44u, (uint8_t)r->d[4]);                /* 0x066E30 */

    r->a[0] = 0x000C10D8u;                               /* 0x066E34 */
    r->d[0] = rd32(m, a4 + 0x78u);                       /* 0x066E3A */
    r->d[1] = rd32(m, a4 + 0x7Cu);
    r->d[2] = rd32(m, a4 + 0x80u);                       /* 0x066E40 */
    if (r->d[2] == 0u) {                                 /* 0x066E44 */
        /* 0x066E46 (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00066E54u);
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x00066E54u);                    /* 0x066E4E jsr $29bd8.l */
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    {
        uint16_t x = (uint16_t)rd16(m, a4 + 0x24u);      /* 0x066E54 */
        uint16_t y = (uint16_t)rd16(m, a4 + 0x26u);
        r->d[0] = set_word(r->d[0], (uint16_t)(x + 0x0120u)); /* 0x066E5A */
        r->d[1] = set_word(r->d[1], y);
        if ((uint16_t)r->d[0] > 0x0240u || (uint16_t)(y + 0x0110u) > 0x0220u) {
            /* 0x066E6E..0x066E7A (no capture reaches it yet, not counted) */
            return -1;
        }
        if ((uint16_t)r->d[0] <= 0x0240u) {
            r->d[1] = set_word(r->d[1], (uint16_t)(y + 0x0110u)); /* 0x066E64 */
        }
    }

    if ((int16_t)rd16(m, a4 + 0x36u) < 0) {              /* 0x066E7C..0x066E80 */
        r->a[7] += 4u;                                   /* 0x066E9A rts */
        return 0;
    }
    if (rd32(m, a4 + 0x10u) == 0u)                       /* 0x066E82..0x066E86 */
        return Gl_030738(m, r);                          /* beq.l $30738 */
    r->d[2] = set_word(r->d[2], 5u);                     /* 0x066E8C */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x44u); /* 0x066E90 */
    return Gl_03058A(m, r);                              /* 0x066E94 jmp $3058a.l */
}

static int run_06667C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int16_t d0s;
    uint16_t timer;

    wr32(m, a4 + 0x78u, rd32(m, a4 + 0x08u));            /* 0x06667C..0x066682 */
    wr32(m, a4 + 0x7Cu, rd32(m, a4 + 0x0Cu));
    wr32(m, a4 + 0x80u, rd32(m, a4 + 0x10u));
    r->d[0] = 2u;                                        /* 0x066688 */
    r->d[1] = 6u;                                        /* 0x06668A */
    r->a[3] = a4 + 0xB0u;                                /* 0x06668C */
    push_long(m, r, 0x00066696u);                        /* 0x066690 jsr $47dea.l */
    s_047DEA(m, r);

    d0s = (int16_t)((rd16(m, a4 + 0x02u) & 0x000Fu) << 3); /* 0x066696..0x06669E */
    d0s = (int16_t)(d0s + (int16_t)rd16(m, a5 - 0x5CF0u)); /* 0x0666A0 */
    d0s = (int16_t)(-d0s + 0x0090);                      /* 0x0666A4..0x0666A6 */
    wr32(m, a4 + 0x74u, (uint32_t)((int32_t)d0s << 7)); /* 0x0666AA..0x0666AE */
    wr8(m, a4 + 0x64u, 0u);                              /* 0x0666B2 */
    r->d[0] = (uint32_t)rd8(m, a4 + 0x41u);              /* 0x0666B6..0x0666B8 */
    wr16(m, a4 + 0x66u, (uint16_t)r->d[0]);              /* 0x0666BC */

    if (rd8(m, a4 + 0x42u) == 2u) {                      /* 0x0666C0..0x0666C6 (no capture reaches it yet, not counted) */
        return -1;
    }
    if (rd8(m, a4 + 0x42u) >= 3u) {                      /* 0x0666CA..0x0666D0 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr32(m, a4 + 0x04u, 0x000666DAu);                    /* 0x0666D2 */
    timer = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);        /* 0x0666DA */
    wr16(m, a4 + 0x60u, timer);
    if ((int16_t)timer < 0)                              /* 0x0666DE (no capture reaches it yet, not counted) */
        return -1;
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + rd32(m, a4 + 0x18u)); /* 0x0666E2..0x0666E8 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + rd32(m, a4 + 0x1Cu)); /* 0x0666EC */
    return run_066C78(m, r);                             /* 0x0666F0 bra.w $66c78 */
}

int Gl_06656E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t idx;

    wr16(m, a4 + 0x36u, 0x02ABu);                        /* 0x06656E move.w #$2ab, $36(a4) */
    wr16(m, a4 + 0x46u, 0x00F4u);                        /* 0x066574 move.w #$f4, $46(a4) */
    r->d[0] = 0x00001400u;                               /* 0x06657A move.l #$1400, d0 */
    wr32(m, a4 + 0x28u, 0x00001400u);                    /* 0x066580 move.l d0, $28(a4) */
    wr32(m, a4 + 0x2Cu, 0x00001400u);                    /* 0x066584 move.l d0, $2c(a4) */
    idx = rd8(m, a4 + 0x42u);                            /* 0x066588..0x06658A */
    r->d[0] = (uint32_t)idx;

    if (idx <= 1u) {                                     /* 0x06658E jmp ([$66594, pc, d0.w * 4]) -> 0x0665A4 */
        uint16_t dir;
        wr32(m, a4 + 0xA0u, rd32(m, a4 + 0x08u));        /* 0x0665A4..0x0665AE */
        wr32(m, a4 + 0xA4u, rd32(m, a4 + 0x0Cu) + rd32(m, a5 - 0x2964u));
        wr32(m, a4 + 0xA8u, rd32(m, a4 + 0x10u));
        wr16(m, a4 + 0x60u, 0x001Eu);                    /* 0x0665B4 */
        dir = rd16(m, a5 - 0x7F0Au) & 0xFF00u;           /* 0x0665BA..0x0665BE */
        wr16(m, a4 + 0x38u, dir);                        /* 0x0665C2 */
        wr16(m, a4 + 0x98u, dir);                        /* 0x0665C6 */
        wr16(m, a4 + 0x9Au, dir);                        /* 0x0665CA */
        wr16(m, a4 + 0x68u, dir);                        /* 0x0665CE */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(dir >> 8); /* 0x0665D2 */
        r->d[1] = set_word(r->d[1], 0x0080u);            /* 0x0665D6 */
        push_long(m, r, 0x000665E0u);                    /* 0x0665DA jsr $4b65c.l */
        if (Gl_04B65C(m, r) < 0)
            return -1;
        wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) - r->d[0]); /* 0x0665E0 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) - r->d[1]); /* 0x0665E4 */
        r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);     /* 0x0665E8 */
        r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);     /* 0x0665EA */
        wr32(m, a4 + 0x18u, r->d[0]);                    /* 0x0665EC */
        r->d[1] += rd32(m, a5 - 0x294Cu);                /* 0x0665F0 */
        wr32(m, a4 + 0x1Cu, r->d[1]);                    /* 0x0665F4 */
        wr32(m, a4 + 0x20u, 0u);                         /* 0x0665F8 */
        return run_06667C(m, r);                         /* 0x0665FC bra.b $6667c */
    }
    if (idx == 2u)                                       /* 0x06659C -> 0x0665FE */
        return Gl_0665FE(m, r);

    /* 0x0665A0 -> 0x066624 (no capture reaches it yet, not counted) */
    return -1;
}
