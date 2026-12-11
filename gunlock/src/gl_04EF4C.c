/* ROM 0x04EF4C: initialize diving/swooping enemy at A4, run initial descent
 * or horizontal turn phase (calling 0x04F1BA), run hit check 0x025632, emit
 * sprites via 0x02AEF0/0x02DB44, and clear (A4) if off-screen via 0x04F21C. */
#include "gl_auto.h"

/* 0x04F1BA: fire aimed shot via 0x0424AE at ticks 0x28, 0x48, 0x68 */
static int sub_04F1BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t = rd16(m, a4 + 0x70u);

    if (t == 0x28u || t == 0x48u || t == 0x68u) {
        return -1; /* 0x04F1D4..0x04F1FA (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                              /* 0x04F1D2 rts */
    return 0;
}

/* 0x04F21C: return D0=0 if |D0| <= 0x60(A4) and |D1| <= 0x64(A4), else D0=1 */
static int sub_04F21C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0 = (int32_t)r->d[0];
    int32_t d1 = (int32_t)r->d[1];

    if (d0 < 0)                                 /* 0x04F21C tst.l d0 ; bpl.b $4f222 */
        d0 = -d0;                               /* 0x04F220 neg.l d0 */
    r->d[0] = (uint32_t)d0;
    if (d0 > (int32_t)rd32(m, a4 + 0x60u)) {    /* 0x04F222 cmp.l $60(a4), d0 ; bgt.b $4f238 */
        r->d[0] = 1u;                           /* 0x04F238 moveq #$1, d0 */
        r->a[7] += 4u;
        return 0;
    }
    if (d1 < 0)                                 /* 0x04F228 tst.l d1 ; bpl.b $4f22e */
        d1 = -d1;                               /* 0x04F22C neg.l d1 */
    r->d[1] = (uint32_t)d1;
    if (d1 > (int32_t)rd32(m, a4 + 0x64u)) {    /* 0x04F22E cmp.l $64(a4), d1 ; bgt.b $4f238 */
        r->d[0] = 1u;                           /* 0x04F238 moveq #$1, d0 */
        r->a[7] += 4u;
        return 0;
    }
    r->d[0] = 0u;                               /* 0x04F234 moveq #$0, d0 */
    r->a[7] += 4u;                              /* 0x04F236 rts */
    return 0;
}

int Gl_04EF4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int32_t d0, d1;
    uint32_t u;
    uint16_t w;
    uint8_t b;

    /* 0x04EF4C..0x04EF6C */
    wr32(m, a4 + 0x68u, 0u);
    wr32(m, a4 + 0x6Cu, 0u);
    wr16(m, a4 + 0x70u, 0u);
    wr16(m, a4 + 0x46u, 0x0022u);
    d0 = 0x0C00;
    wr32(m, a4 + 0x28u, (uint32_t)d0);
    wr32(m, a4 + 0x2Cu, (uint32_t)d0);
    wr16(m, a4 + 0x36u, 0x003Bu);

    /* 0x04EF72..0x04EFA0 */
    d0 = 0x80 + 0x100;
    d1 = d0;
    d0 = (int16_t)d0 * (int16_t)0xB8;
    d0 = (d0 >> 8) + 0x0C;
    d0 <<= 8;
    wr32(m, a4 + 0x60u, (uint32_t)d0);
    d1 = (int16_t)d1 * (int16_t)0xA0;
    d1 = (d1 >> 8) + 0x0C;
    d1 <<= 8;
    wr32(m, a4 + 0x64u, (uint32_t)d1);

    /* 0x04EFA4..0x04EFF8 */
    wr32(m, a4 + 0x18u, 0u);
    wr32(m, a4 + 0x1Cu, 0xFFFFFD80u);
    wr32(m, a4 + 0x20u, 0u);
    wr16(m, a4 + 0x38u, 0xC000u);
    d0 = ((int32_t)rd32(m, a5 - 0x7F0Au) & 0x1FFF) - 0xFFF;
    d1 = 0x5000;
    if (rd8(m, a4 + 0x41u) == 0u)
        d1 = -d1;
    d1 += d0 + (int32_t)rd32(m, a5 - 0x2968u);
    wr32(m, a4 + 8u, (uint32_t)d1);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x64u));
    d0 = (uint16_t)(((uint16_t)rd8(m, a4 + 0x42u) + 0x30u) << 8);
    wr32(m, a4 + 0x74u, (uint32_t)d0);
    wr32(m, a4 + 4u, 0x0004F000u);

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;

    /* 0x04F000 move.l $c(a4), d0 ; cmp.l $74(a4), d0 ; ble.b $4f02a */
    d0 = (int32_t)rd32(m, a4 + 0x0Cu);
    r->d[0] = (uint32_t)d0;
    if (d0 > (int32_t)rd32(m, a4 + 0x74u)) {
        /* 0x04F00A..0x04F026 */
        d0 = (int32_t)rd32(m, a4 + 0x1Cu);
        if (d0 < -0x180) {
            r->d[0] = (uint32_t)d0;
            d0 -= (d0 >> 5);
            wr32(m, a4 + 0x1Cu, (uint32_t)d0);
        }
        d0 = (int32_t)rd32(m, a4 + 0x1Cu);
        r->d[0] = (uint32_t)d0;
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + (uint32_t)d0);
    } else {
        /* 0x04F02A..0x04F04A */
        wr32(m, a4 + 0x6Cu, 0xA0u);
        d1 = 0x180;
        d0 = (int32_t)rd32(m, a4 + 8u);
        if (d0 >= (int32_t)rd32(m, a5 - 0x2968u)) {
            d1 = -d1;
            r->d[2] = (uint32_t)(-(int32_t)r->d[2]);
        }
        r->d[0] = (uint32_t)d0;
        r->d[1] = (uint32_t)d1;
        wr32(m, a4 + 0x68u, (uint32_t)d1);
        wr32(m, a4 + 4u, 0x0004F052u);

        /* 0x04F052 cmpi.w #$78, $70(a4) ; beq.b $4f0bc */
        if (rd16(m, a4 + 0x70u) == 0x78u) {
            return -1; /* 0x04F0BC..0x04F106 (no capture reaches it yet, not counted) */
        }

        /* 0x04F05A..0x04F0B4 */
        d0 = ((int32_t)rd32(m, a4 + 0x68u) - (int32_t)rd32(m, a4 + 0x18u)) >> 5;
        if (d0 == 0)
            d0 = 1;
        wr32(m, a4 + 0x18u, rd32(m, a4 + 0x18u) + (uint32_t)d0);
        if ((int32_t)rd32(m, a4 + 0x1Cu) > 0x40)
            wr32(m, a4 + 0x6Cu, 0xFFFFFF60u);
        if ((int32_t)rd32(m, a4 + 0x1Cu) < -0x40)
            wr32(m, a4 + 0x6Cu, 0xA0u);
        d0 = ((int32_t)rd32(m, a4 + 0x6Cu) - (int32_t)rd32(m, a4 + 0x1Cu)) >> 6;
        r->d[0] = (uint32_t)d0;
        wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + (uint32_t)d0);
        u = rd32(m, a4 + 0x18u);
        wr32(m, a4 + 8u, rd32(m, a4 + 8u) + u);
        u = rd32(m, a4 + 0x1Cu);
        r->d[0] = u;
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + u);
        wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + 1u));
        push_long(m, r, 0x0004F0B8u);
        if (sub_04F1BA(m, r) < 0)
            return -1;
    }

    /* 0x04F10A cmpi.w #$2, -$5ce2(a5) ; beq.w $4f1ae */
    if (rd16(m, a5 - 0x5CE2u) == 2u) {
        return -1; /* 0x04F1AE..0x04F1B0 (no capture reaches it yet, not counted) */
    }

    /* 0x04F114 jsr $25632.l */
    push_long(m, r, 0x0004F11Au);
    if (Gl_025632(m, r) < 0)
        return -1;

    /* 0x04F11A..0x04F134 */
    w = (uint16_t)r->d[1];
    r->d[0] = set_word(r->d[0], w);
    if (w != 0u) {
        w &= 0x3FFFu;
        r->d[0] = set_word(r->d[0], w);
        w = (uint16_t)(rd16(m, a4 + 0x36u) - w);
        wr16(m, a4 + 0x36u, w);
        if ((int16_t)w < 0) {
            return -1; /* 0x04F19E..0x04F1B0 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x3Au) < 0)
            wr16(m, a4 + 0x3Au, 1u);
    }

    /* 0x04F136..0x04F150 */
    r->a[0] = 0x000C23C4u;
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], 0x0040u);
    b = (uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | b;
    push_long(m, r, 0x0004F156u);
    if (Gl_02AEF0(m, r) < 0)
        return -1;

    /* 0x04F156..0x04F17E */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    w = rd16(m, a4 + 0x3Au);
    if ((int16_t)w >= 0) {
        w = (uint16_t)(w - 1u);
        wr16(m, a4 + 0x3Au, w);
        if ((int16_t)w >= 0)
            r->d[3] = 2u;
    }
    r->a[0] = 0x000C23C4u;
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    b = (uint8_t)(rd8(m, a4 + 0x38u) + 8u) >> 4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | b;
    push_long(m, r, 0x0004F184u);
    if (Gl_02DB44(m, r) < 0)
        return -1;

    /* 0x04F184..0x04F19C */
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = rd32(m, a4 + 8u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    push_long(m, r, 0x0004F198u);
    if (sub_04F21C(m, r) < 0)
        return -1;
    if (r->d[0] != 0u) {
        wr16(m, a4, 0u);                        /* 0x04F1B6 clr.w (a4) */
    }
    r->a[7] += 4u;                              /* 0x04F19C / 0x04F1B8 rts */
    return 0;
}
