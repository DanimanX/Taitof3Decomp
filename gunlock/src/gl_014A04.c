/* ROM 0x014A04: configure the layer and run its first scrolling update. */
#include "gl_auto.h"

/* ROM 0x0024A4: clear (D1.w+1) longs per row for (D1_hi.w+1) rows at A0 with stride 0x100. */
static int sGl_0024A4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t saved_d2 = (uint16_t)r->d[2];
    uint32_t a0 = r->a[0];
    uint32_t d1 = (r->d[1] >> 16) | (r->d[1] << 16);            /* 0x0024A8 swap d1 */
    uint16_t row = (uint16_t)(d1 >> 16);
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a1 = a0;

    push_word(m, r, saved_d2);                                  /* 0x0024A4, 0x0024A6 save d2.w and clear d2 */
    do {
        uint16_t col = d0w;                                     /* 0x0024AA move.w d0, d1 */
        a1 = a0;                                                /* 0x0024AC lea.l (a0), a1 */
        do {
            wr32(m, a1, 0u);                                    /* 0x0024AE move.l d2, (a1)+ */
            a1 += 4u;
        } while (col-- != 0u);                                  /* 0x0024B0 dbra d1 */
        a0 += 0x0100u;                                          /* 0x0024B4 lea.l $100(a0), a0 */
    } while (row-- != 0u);                                      /* 0x0024B8..0x0024BA swap d1 ; dbra d1 */

    r->d[1] = 0xFFFFFFFFu;
    r->d[2] = set_word(0u, rd16(m, r->a[7]));                   /* 0x0024BE move.w (a7)+, d2 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 2u;
    r->a[7] += 4u;                                              /* 0x0024C0 rts */
    return 0;
}

/* ROM 0x01310A: check scroll tilemap threshold (A4+0x18 - A4+0x1A >= 0x40); when reached, execute tilemap script commands at *(A4+0x1C). */
static int sGl_01310A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t diff = (int16_t)(rd16(m, a4 + 0x18u) - rd16(m, a4 + 0x1Au)); /* 0x01310A..0x01310E */
    uint16_t d0w;
    uint32_t a3, a2;

    if (diff < 0x40) {                                          /* 0x013112..0x013116 cmpi.w #$40 ; bge */
        r->d[0] = set_word(r->d[0], (uint16_t)diff);
        r->a[7] += 4u;                                          /* 0x013118 rts */
        return 0;
    }

    /* ROM 0x01311A: execute the tile commands for the next row of the layer. */
    d0w = rd16(m, a4 + 4u);                                     /* 0x01311A move.w $4(a4), d0 */
    a3 = rd32(m, 0x000131D8u + (uint32_t)(int16_t)d0w * 4u) + 0x1000u; /* 0x01311E..0x013124 */
    d0w = (uint16_t)(rd16(m, a4 + 0x1Au) + 0x0040u);            /* 0x013128..0x01312C */
    wr16(m, a4 + 0x1Au, d0w);                                   /* 0x013130 */
    d0w = (uint16_t)(((d0w + 0x0140u) & 0x03F0u) >> 2);         /* 0x013134..0x01313C */
    a3 += (uint32_t)(int16_t)d0w;                               /* 0x01313E adda.w d0, a3 */
    a2 = rd32(m, a4 + 0x1Cu);                                   /* 0x013140 movea.l $1c(a4), a2 */

    for (;;) {
        uint16_t cmd = rd16(m, a2);                             /* 0x013144 move.w (a2)+, d0 */
        a2 += 2u;
        if ((int16_t)cmd < 0) {                                 /* 0x013146 bmi.b $13186 */
            uint16_t sub = cmd & 0x00FFu;                       /* 0x013186 andi.w #$ff, d0 */
            if (sub == 0u) {                                    /* 0x01318A beq.b $131a8 */
                uint32_t a0 = a3;
                int16_t dx = (int16_t)(int8_t)rd8(m, a2++);
                int16_t dy = (int16_t)(int8_t)rd8(m, a2++);
                uint32_t d1v, d0v;
                a0 += (uint32_t)(int16_t)(dx * 256);             /* 0x0131AA..0x0131B0 */
                a0 += (uint32_t)(int16_t)(dy * 4);              /* 0x0131B2..0x0131BA */
                d1v = rd8(m, a2++);                             /* 0x0131BC..0x0131BE */
                d0v = rd8(m, a2++);                             /* 0x0131C0..0x0131C2 */
                r->a[0] = a0; r->a[2] = a2; r->a[3] = a3;
                r->d[0] = d0v; r->d[1] = d1v;
                push_long(m, r, 0x000131CAu);                   /* 0x0131C4 jsr $24a4.l */
                sGl_0024A4(m, r);
                a2 = r->a[2]; a3 = r->a[3];
                if ((rd8(m, a2) & 0x40u) == 0u) continue;       /* 0x0131CA..0x0131CE */
                wr32(m, a4 + 0x1Cu, a2);                        /* 0x0131D2 */
                r->a[7] += 4u;                                  /* 0x0131D6 rts */
                return 0;
            } else if (sub == 1u) {                             /* 0x01318C..0x013190 (0x01319A no capture reaches it yet, not counted) */
                a2 = rd32(m, a2);
                if ((rd8(m, a2) & 0x40u) == 0u) continue;
                r->d[0] = set_word(r->d[0], sub);
                r->a[2] = a2; r->a[3] = a3;
                wr32(m, a4 + 0x1Cu, a2);
                r->a[7] += 4u;
                return 0;
            } else {                                            /* 0x013192 (no capture reaches it yet, not counted) */
                a2 -= 2u;
                r->d[0] = set_word(r->d[0], sub);
                r->a[2] = a2; r->a[3] = a3;
                wr32(m, a4 + 0x1Cu, a2);
                r->a[7] += 4u;
                return 0;
            }
        } else {                                                /* 0x013148..0x013184 */
            uint32_t a0 = a3;
            int16_t dx = (int16_t)(int8_t)rd8(m, a2++);
            int16_t dy = (int16_t)(int8_t)rd8(m, a2++);
            uint32_t d1raw, rol, d1idx;
            static int (*const tile_writers[8])(const f3mem_t *, f3regs_t *) = {
                Gl_001F7C, Gl_0021A8, Gl_00208C, Gl_002320,
                Gl_002000, Gl_002260, Gl_002116, Gl_0023DE,
            };
            r->d[0] = (uint32_t)(cmd & 0x01FFu) << 16 | (r->d[0] >> 16);
            a0 += (uint32_t)(int16_t)(dx * 256);
            a0 += (uint32_t)(int16_t)(dy * 4);
            d1raw = rd32(m, a2);
            a2 += 4u;
            r->d[2] = d1raw & 0x0FFFFFFFu;
            r->a[1] = r->d[2];
            rol = (d1raw << 3) | (d1raw >> 29);
            d1idx = rol & 7u;
            r->d[1] = set_word(rol, (uint16_t)d1idx);
            r->a[0] = a0; r->a[2] = a2; r->a[3] = a3;
            push_long(m, r, 0x0001317Au);                       /* 0x013174, table at 0x0130D4 */
            if (tile_writers[d1idx](m, r) < 0)
                return -1;
            a2 = r->a[2]; a3 = r->a[3];
            if ((rd8(m, a2) & 0x40u) == 0u) continue;
            wr32(m, a4 + 0x1Cu, a2);
            r->a[7] += 4u;
            return 0;
        }
    }
}

/* ROM 0x014A2A: advance the transition or disable the layer at its scroll limit. */
static int update_transition(const f3mem_t *m, f3regs_t *r)
{
    uint32_t layer = r->a[4];
    if ((int16_t)rd16(m, r->a[5] - 0x7F4Cu) >= 0x300) {         /* 0x014A2A, 0x014A30 */
        /* 0x014A4C (no capture reaches it yet, not counted) */
        wr32(m, layer, 0u);                                    /* 0x014A4C */
        r->a[7] += 4u;                                        /* 0x014A4E */
        return 0;
    }

    wr32(m, layer + 0x08u, rd32(m, layer + 0x08u) - 0x68u);    /* 0x014A32 */
    wr32(m, layer + 0x0Cu, rd32(m, layer + 0x0Cu) + 0xB0u);    /* 0x014A3A */
    push_long(m, r, 0x014A46u);                                /* 0x014A42 */
    if (Gl_012B24(m, r) < 0)
        return -1;
    push_long(m, r, 0x014A4Au);                                /* 0x014A46 */
    if (sGl_01310A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                            /* 0x014A4A */
    return 0;
}

int Gl_014A04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t layer = r->a[4];

    wr16(m, layer + 0x16u, 0x0108u);            /* 0x014A04 */
    r->d[0] = 0x00070000u;                      /* 0x014A0A */
    r->d[1] = set_word(r->d[1], 0xE000u);       /* 0x014A10 */
    r->a[0] = 0x014A50u;                        /* 0x014A14 */
    push_long(m, r, 0x014A1Cu);                 /* 0x014A18 */
    if (Gl_013250(m, r) < 0)
        return -1;
    wr32(m, layer + 0x08u, 0x4000u);            /* 0x014A1C */
    wr32(m, layer, 0x014A2Au);                  /* 0x014A24 */
    return update_transition(m, r);            /* 0x014A2A fallthrough */
}
