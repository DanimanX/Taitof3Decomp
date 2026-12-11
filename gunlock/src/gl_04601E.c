/* ROM 0x04601E: count down A4+0x128; while >= 0 run the damped-velocity body
 * 0x045D18, on expiry switch A4+0xF4 to 0x046048 (A4+0x128 = 0xF), spawn the
 * effect at A4+0x100 from ROM 0x044CEC via 0x044BAA, then decrement A4+0x128
 * and continue into 0x045D18. */
#include "gl_auto.h"

/* ROM 0x045D18: damped-velocity body of 0x045CF8 (when entered past tst.b $12c). */
static int sub_045D18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d2;
    uint16_t w;

    /* 0x045D18..0x045D3E */
    r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x10Cu) >> 4);
    r->d[1] = (uint32_t)((int32_t)rd32(m, a4 + 0x110u) >> 4);
    r->d[2] = (uint32_t)((int32_t)rd32(m, a4 + 0x114u) >> 4);
    wr32(m, a4 + 0x10Cu, rd32(m, a4 + 0x10Cu) - r->d[0]);
    wr32(m, a4 + 0x110u, rd32(m, a4 + 0x110u) - r->d[1]);
    wr32(m, a4 + 0x114u, rd32(m, a4 + 0x114u) - r->d[2]);
    r->d[0] = rd32(m, a4 + 0x10Cu);
    r->d[1] = rd32(m, a4 + 0x110u);
    r->d[2] = rd32(m, a4 + 0x114u);
    wr32(m, a4 + 0x100u, rd32(m, a4 + 0x100u) + r->d[0]);
    wr32(m, a4 + 0x104u, rd32(m, a4 + 0x104u) + r->d[1]);
    wr32(m, a4 + 0x108u, rd32(m, a4 + 0x108u) + r->d[2]);

    if ((int16_t)rd16(m, a4 + 0x00F2u) < 0)
        goto e3a;
    if (rd32(m, a4 + 0x0108u) != 0u)
        goto e0e;
    if (rd8(m, a4 + 0x00FAu) != 0u)
        goto db0;

    r->d[2] = rd32(m, a4 + 0x100u);
    r->d[4] = rd32(m, a4 + 0x104u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00000800u;
    r->d[3] += 0x00001200u;
    r->d[4] -= 0x00002800u;
    r->d[5] -= 0x00001000u;
    push_long(m, r, 0x045D82u);
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x006Fu) == 0u) {
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu));
            w = (uint16_t)(rd16(m, a4 + 0x00F2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x00F2u, w);
            if ((w & 0x8000u) != 0u || (int16_t)w <= 0x27)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x00F8u) < 0)
            wr16(m, a4 + 0x00F8u, 0x0001u);
    }

db0:
    r->d[2] = rd32(m, a4 + 0x100u);
    r->d[4] = rd32(m, a4 + 0x104u);
    r->d[3] = r->d[2];
    r->d[5] = r->d[4];
    r->d[2] -= 0x00001000u;
    r->d[3] += 0x00001000u;
    r->d[4] -= 0x00001000u;
    r->d[5] += 0x00002600u;
    push_long(m, r, 0x045E0Eu);
    push_long(m, r, 0x02567Au);
    if (Gl_0256AA(m, r) < 0 || Gl_025930(m, r) < 0)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x006Fu) == 0u) {
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x3FFFu));
            w = (uint16_t)(rd16(m, a4 + 0x00F2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x00F2u, w);
            if ((w & 0x8000u) != 0u)
                return -1;
            if (rd8(m, a4 + 0x00FAu) == 0u && (int16_t)w <= 0x27)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x00F8u) < 0)
            wr16(m, a4 + 0x00F8u, 0x0001u);
    }

e0e:
    r->a[0] = a4 + 0x0124u;
    push_long(m, r, 0x045E18u);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {
        if (rd8(m, a4 + 0x006Fu) == 0u) {
            d0 = r->d[1] & 0x3FFFu;
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
            w = (uint16_t)(rd16(m, a4 + 0x00F2u) - (uint16_t)d0);
            wr16(m, a4 + 0x00F2u, w);
            if ((w & 0x8000u) != 0u)
                return -1;
        }
        if ((int16_t)rd16(m, a4 + 0x00F8u) < 0)
            wr16(m, a4 + 0x00F8u, 0x0001u);
    }

e3a:
    r->a[0] = 0x000C143Eu;
    r->d[3] = 0x0000002Au;
    if (rd32(m, a4 + 0x0108u) != 0u)
        r->d[3] = 0x00000030u;
    w = rd16(m, a4 + 0x00F8u);
    if ((w & 0x8000u) == 0u) {
        w = (uint16_t)(w - 1u);
        wr16(m, a4 + 0x00F8u, w);
        if ((w & 0x8000u) == 0u)
            r->d[3] = 0x00000002u;
    }

    r->d[5] = rd8(m, a4 + 0x00FAu) != 0u ? 1u : 0u;
    d2 = rd32(m, a4 + 0x0108u);
    r->d[2] = d2;
    r->d[0] = rd32(m, a4 + 0x100u);
    r->d[1] = rd32(m, a4 + 0x104u);
    if (d2 == 0u) {
        push_long(m, r, 0x045E74u);
        if (Gl_02DB44(m, r) < 0)
            return -1;
    } else {
        push_long(m, r, 0x045E82u);
        if (Gl_029BD8(m, r) < 0)
            return -1;
    }

    wr16(m, a4 + 0x00FCu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x00FEu, (uint16_t)r->d[1]);
    wr8(m, a4 + 0x00FBu, (uint8_t)r->d[4]);
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x00F2u));
    if ((r->d[2] & 0x8000u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    r->a[0] = a4 + 0x0124u;
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x00FCu);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x00FEu);
    r->d[5] = rd32(m, a4 + 0x100u);
    r->d[6] = rd32(m, a4 + 0x104u);
    r->d[7] = rd32(m, a4 + 0x108u);
    if (r->d[7] == 0u)
        return Gl_0306E6(m, r);

    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);
    r->d[2] = set_word(r->d[2], 0x0002u);
    r->d[3] = set_word(r->d[3], 0x0006u);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x00FBu);
    return Gl_030446(m, r);
}

int Gl_04601E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t timer = (uint16_t)(rd16(m, a4 + 0x0128u) - 1u); /* 0x04601E subq.w #$1,$128(a4) */

    wr16(m, a4 + 0x0128u, timer);
    if ((int16_t)timer >= 0)                            /* 0x046022 bpl.w $45d18 */
        return sub_045D18(m, r);

    wr32(m, a4 + 0x00F4u, 0x00046048u);                 /* 0x046026 move.l #$46048,$f4(a4) */
    wr16(m, a4 + 0x0128u, 0x000Fu);                     /* 0x04602E move.w #$f,$128(a4) */
    r->d[3] = set_word(r->d[3], (uint16_t)(rd8(m, a5 - 0x7F0Au) & 1u)); /* 0x046034..046038 */
    r->a[0] = 0x00044CECu;                              /* 0x04603C lea.l $44cec(pc),a0 */
    r->a[2] = a4 + 0x0100u;                             /* 0x046040 lea.l $100(a4),a2 */
    push_long(m, r, 0x046048u);                         /* 0x046044 jsr $44baa(pc) */
    if (Gl_044BAA(m, r) < 0)
        return -1;

    timer = (uint16_t)(rd16(m, a4 + 0x0128u) - 1u);     /* 0x046048 subq.w #$1,$128(a4) */
    wr16(m, a4 + 0x0128u, timer);
    if ((int16_t)timer >= 0)                            /* 0x04604C bpl.w $45d18 */
        return sub_045D18(m, r);

    wr16(m, a4 + 0x00F0u, 0u);                          /* 0x046050 clr.w $f0(a4) */
    r->a[7] += 4u;                                      /* 0x046054 rts */
    return 0;
}
