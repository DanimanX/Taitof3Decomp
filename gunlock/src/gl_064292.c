/* ROM 0x064292: full arming/behaviour of the giant missile A4: 0x047DEA seeds
 * its $c0 script block, then it aims 0x1A6-scaled from $11(a4), builds the ink
 * and velocity fields, and runs the entry / $643EA / $643F6 / $6448E / $64504
 * states, each ending in the 0x0649FA (or 0x064AB0) tick through a tail jump. */
#include "gl_auto.h"

/* the $4(a4) state entries are also entered by fall-through here */
#pragma GCC diagnostic ignored "-Wunused-label"

/* ROM 0x009E4E: D0 = (int16)0x9EF6[D0.b], A0 = 0x9EF6 (rts pops). */
static void q42_ang4e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009EF6u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu));
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    r->a[7] += 4u;
}

/* ROM 0x009E5E: D0 = (int16)0x9F76[D0.b], A0 = 0x9F76 (rts pops). */
static void q42_ang5e(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00009F76u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu));
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + (uint32_t)(uint16_t)r->d[0] * 2u));
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    r->a[7] += 4u;
}

/* ROM 0x047DEA: seed the A3 script block from the 0x47ECC/0x47EEC tables. */
static void q42_47dea(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a0;

    wr16(m, a3, 0xFFFFu);                                    /* 0x047DEA move.w #$ffff, (a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x00047ECCu +
                             (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u)); /* 0x047DEE */
    a0 = rd32(m, 0x00047EECu +
              (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u); /* 0x047DF6 */
    r->a[0] = a0;
    wr32(m, a3 + 0x08u, rd32(m, a0));                        /* 0x047DFC move.l (a0)+, $8(a3) */
    a0 += 4u;
    wr16(m, a3 + 0x02u, rd16(m, a0));                        /* 0x047E00 move.w (a0)+, $2(a3) */
    a0 += 2u;
    wr32(m, a3 + 0x04u, a0);                                 /* 0x047E04 move.l a0, $4(a3) */
    r->a[0] = a0;
    r->a[7] += 4u;                                           /* 0x047E08 rts */
}

/* ROM 0x03C830: effect sprite at (D0,D1) around A0, angle D5.b. */
static void q42_3c830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, d4;

    push_long(m, r, 0x0003C834u);
    if (Gl_03C61C(m, r) < 0) { r->a[7] -= 4u; return; }
    a1 = r->a[1];
    d4 = set_word(r->d[4], (uint16_t)((uint16_t)r->d[4] & 3u));
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 << 4));
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 + rd16(m, a5 - 0x5CF0u)));
    d4 = set_word(d4, rd16(m, 0x0003C59Cu +
                          (uint32_t)(int32_t)(int16_t)(uint16_t)d4 * 2u));
    if (rd8(m, a5 - 0x34EFu) == 0u) {
        wr32(m, a1, 0xFFFFFFFFu);
        a1 = 0u;
        r->d[4] = d4;
        r->a[1] = a1;
        r->a[7] += 4u;
        return;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5];
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];
    push_long(m, r, 0x0003C856u);
    q42_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)d4);
    r->d[0] = r->d[0] << 6;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    wr32(m, a1 + 0x14u, r->d[0]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[1];
    push_long(m, r, 0x0003C86Au);
    q42_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)d4);
    r->d[0] = r->d[0] << 6;
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];
    wr32(m, a1 + 0x18u, r->d[0]);
    r->d[4] = d4;
    r->a[1] = a1;
    r->a[7] += 4u;
}

/* ROM 0x0645B4 (shared body; its jmp 0x03C830 ends in that rts). */
static void q42_645b4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5];
    push_long(m, r, 0x000645BCu);
    q42_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    r->d[0] += rd32(m, a4 + 0x0Cu);
    r->d[1] = r->d[0];
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5];
    push_long(m, r, 0x000645CCu);
    q42_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 2);
    r->d[0] += rd32(m, a4 + 0x08u);
    r->d[4] = 0x00070001u;
    r->a[0] = a4 + 0x08u;
    q42_3c830(m, r);
}

/* ROM 0x064592: two draws of the 0x0645B4 body around the $82(a4) spin. */
static void q42_64592(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d7 = r->d[7];

    d7 = (d7 & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x82u);
    d7 = (d7 & 0xFFFFFF00u) |
         (uint8_t)((uint8_t)d7 + (uint8_t)rd8(m, a4 + 0x83u));
    r->d[7] = d7;
    wr8(m, a4 + 0x82u, (uint8_t)d7);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);
    r->d[5] = set_word(r->d[5], (uint16_t)((((uint16_t)r->d[5]) + 8u) & 0x00FFu));
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] & 0x00F0u));
    push_word(m, r, (uint16_t)r->d[5]);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)r->d[5] + (uint8_t)d7);
    push_long(m, r, 0x000645B0u);
    q42_645b4(m, r);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)((uint8_t)r->d[5] - (uint8_t)d7);
    q42_645b4(m, r);
}

/* ROM 0x047E32 with the 0x02A04E draw entry this object uses. */
static int q42_47e32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t v, idx;
    uint32_t target;

    r->d[2] = r->d[2] + 0x00000100u;
    r->a[0] = rd32(m, a3 + 0x04u);
    wr16(m, a3, (uint16_t)(rd16(m, a3) + 1u));
    r->d[6] = (r->d[6] & 0xFFFF0000u) | rd16(m, a3);
    v = rd16(m, r->a[0] + (uint32_t)((uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu) * 2u));
    r->d[6] = (r->d[6] & 0xFFFF0000u) | v;
    if ((int16_t)v < 0) {
        r->d[6] = 0u;
        wr16(m, a3, 0u);
    }
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    idx = rd16(m, a3 + 0x02u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | idx;
    switch ((int16_t)idx) {
    case 0:
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 5);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 4u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 3);
        break;
    case 1:
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 4);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) + 8u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x00FFu);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (uint16_t)((r->d[5] & 0xFFFFu) >> 4);
        break;
    case 2:
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        break;
    case 3:
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 8);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00F0u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x000Fu);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[3] & 0xFFFFu);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 3);
        r->d[5] = (r->d[5] & 0xFFFF0000u) |
                  (uint16_t)((r->d[5] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
        r->d[6] = (r->d[6] & 0xFFFF0000u) |
                  (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[5] & 0xFFFFu));
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        break;
    case 4:
        { uint32_t t = r->d[5]; r->d[5] = r->d[6]; r->d[6] = t; }
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) * 2u);
        break;
    default:
        return -1;
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 2);
    r->d[3] = set_word(r->d[3], (uint16_t)(((uint16_t)r->d[3] & 0xFFFFu) * 2u));
    r->d[6] = (r->d[6] & 0xFFFF0000u) |
              (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[3] & 0xFFFFu));
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00C0u);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) + 0x0012u);
    r->a[0] = rd32(m, a3 + 0x08u);
    r->a[0] += (uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu);
    target = rd32(m, a3 + 0x0Cu);
    r->a[3] = target;
    if (target == 0x00029BD8u) return Gl_029BD8(m, r);
    if (target == 0x0002C0DEu) return Gl_02C0DE(m, r);
    if (target == 0x0002A04Eu) return Gl_02A04E(m, r);
    return -1;
}

/* ROM 0x0649FA as a tail-jump target (its 0x03058A call pops the caller PC). */
static int q42_649fa(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x60u) + 1u);
    wr16(m, a4 + 0x60u, w);
    r->d[0] = set_word(r->d[0], w);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 7u));
    if ((uint16_t)r->d[0] == 0u) {
        push_long(m, r, 0x00064A0Eu);
        if (Gl_028C52(m, r) < 0) return -1;
    }
    push_long(m, r, 0x00064A14u);
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {
            r->d[0] = 0x00000300u;
            push_long(m, r, 0x00064B6Au);
            return -1;                                       /* 0x0308B8 not translated */
        }
        if (rd8(m, a4 + 0x3Au) == 0u) {
            wr8(m, a4 + 0x3Au, 0xFFu);
            r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a4 + 0x46u) & 0x00C0u));
            r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 2u));
            goto L42A3C;
        }
    }
    wr8(m, a4 + 0x3Au, 0x00u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));

L42A3C:
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[5] = 0x00000000u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);
    r->d[5] = set_word(r->d[5], (uint16_t)((((uint16_t)r->d[5]) + 8u) & 0x00FFu));
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[5] & 0x00FFu) >> 4);
    r->a[0] = 0x000C2484u;
    push_long(m, r, 0x00064A58u);
    if (Gl_029BD8(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x44u, (uint16_t)r->d[4]);
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x00064A6Eu);
    if (Gl_02C0DE(m, r) < 0) return -1;
    if ((rd8(m, a4 + 0x62u) & 0x80u) == 0u) goto L42AA2;

    r->d[0] = 0x0000E000u;
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x11u));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x100u));
    {   /* divs.w d1, d0 */
        int16_t den = (int16_t)(uint16_t)r->d[1];
        if (den != 0) {
            int32_t q = (int32_t)r->d[0] / (int32_t)den;
            int32_t qs = (int16_t)q;
            if ((int32_t)qs == q) {
                r->d[0] = ((uint32_t)((int32_t)r->d[0] % (int32_t)den) << 16) |
                          ((uint32_t)q & 0xFFFFu);
            }
        }
    }
    r->d[4] = set_word(r->d[4], 0x0100u);
    r->d[4] = set_word(r->d[4], (uint16_t)(0x0100u - (uint16_t)r->d[0]));
    r->d[5] = 0x00000000u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[0] & 0x00FFu) + 0x80u);
    r->d[1] = 0x00000008u;
    r->a[3] = a4 + 0xC0u;
    push_long(m, r, 0x00064AA2u);
    push_long(m, r, 0x00047E10u);
    if (Gl_04B65C(m, r) < 0) return -1;
    r->d[0] += rd32(m, a4 + 0x08u);
    r->d[1] += rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (q42_47e32(m, r) < 0) return -1;

L42AA2:
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x44u));
    r->d[2] = set_word(r->d[2], 0x0004u);
    if (Gl_03058A(m, r) < 0) return -1;
    return 0;
}

/* ROM 0x064AB0 as a tail-jump target. */
static int q42_64ab0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    w = (uint16_t)(rd16(m, a4 + 0x60u) + 1u);
    wr16(m, a4 + 0x60u, w);
    wr8(m, a4 + 0x3Bu, 0x00u);
    push_long(m, r, 0x00064ABEu);
    if (Gl_030798(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] != 0u) {
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {
            r->d[0] = 0x00000300u;
            push_long(m, r, 0x00064B6Au);
            return -1;                                       /* 0x0308B8 not translated */
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);
    }
    push_long(m, r, 0x00064AD2u);
    if (Gl_025632(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[1]);
    if ((uint16_t)r->d[1] != 0u) {
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x3FFFu));
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[0]);
        wr16(m, a4 + 0x36u, w);
        if ((w & 0x8000u) != 0u) {
            r->d[0] = 0x00000300u;
            push_long(m, r, 0x00064B82u);
            if (Gl_001F24(m, r) < 0) return -1;
            push_long(m, r, 0x00064B88u);
            return -1;                                       /* 0x030880 not translated */
        }
        wr8(m, a4 + 0x3Bu, 0xFFu);
    }
    if ((rd8(m, a4 + 0x3Au) == 0u) && (rd8(m, a4 + 0x3Bu) != 0u)) {
        wr8(m, a4 + 0x3Au, 0xFFu);
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a4 + 0x46u) & 0x00C0u));
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] + 2u));
    } else {
        wr8(m, a4 + 0x3Au, 0x00u);
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    }
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[5] = 0x00000000u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u);
    r->d[5] = set_word(r->d[5], (uint16_t)((((uint16_t)r->d[5]) + 8u) & 0x00FFu));
    r->d[5] = (r->d[5] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[5] & 0x00FFu) >> 4);
    r->a[0] = 0x000C2484u;
    push_long(m, r, 0x00064B26u);
    if (Gl_02DB44(m, r) < 0) return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    r->d[0] = rd32(m, a4 + 0x08u);
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x10u);
    push_long(m, r, 0x00064B38u);
    if (Gl_02C0DE(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x24u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x00C8u));
    if ((uint16_t)r->d[0] > 0x0190u) {
        push_long(m, r, 0x00064B9Au);
        return -1;                                           /* 0x030880 not translated */
    }
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x26u));
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0110u));
    if ((uint16_t)r->d[0] > 0x0220u) {
        push_long(m, r, 0x00064B9Au);
        return -1;                                           /* 0x030880 not translated */
    }
    if (Gl_030738(m, r) < 0) return -1;
    return 0;
}

/* ROM 0x0643A4 (called by this routine twice). */
static void q42_643a4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x64u);
    r->d[0] -= rd32(m, a4 + 0x08u);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);
    r->d[1] = r->d[0];
    if ((r->d[0] & 0x80000000u) != 0u) {
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);
    }
    if (!(r->d[1] > rd32(m, a4 + 0x6Cu))) {
        wr32(m, a4 + 0x18u, r->d[0]);
    }
    r->d[0] = rd32(m, a4 + 0x18u);
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x68u);
    r->d[0] -= rd32(m, a4 + 0x0Cu);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);
    r->d[1] = r->d[0];
    if ((r->d[0] & 0x80000000u) != 0u) {
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);
    }
    if (!(r->d[1] > rd32(m, a4 + 0x70u))) {
        wr32(m, a4 + 0x1Cu, r->d[0]);
    }
    r->d[0] = rd32(m, a4 + 0x1Cu);
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);
    r->a[7] += 4u;
}

int Gl_064292(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    r->d[0] = rd32(m, a5 - 0x2964u);                                 /* 0x064292 move.l -$2964(a5), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) - r->d[0]);              /* 0x064296 sub.l d0, $c(a4) */
    r->d[0] = 0x00000002u;                                           /* 0x06429A moveq #$2, d0 */
    r->d[1] = 0x00000007u;                                           /* 0x06429C moveq #$7, d1 */
    r->a[3] = a4 + 0xC0u;                                            /* 0x06429E lea.l $c0(a4), a3 */
    push_long(m, r, 0x000642A8u);                                    /* 0x0642A2 jsr $47dea.l */
    q42_47dea(m, r);
    wr8(m, a4 + 0x62u, 0x00u);                                       /* 0x0642A8 sf.b $62(a4) */
    wr16(m, a4 + 0x60u, 0x0000u);                                    /* 0x0642AC clr.w $60(a4) */
    r->d[0] = 0x00000026u;                                           /* 0x0642B0 moveq #$26, d0 */
    if (rd8(m, a4 + 0x40u) != 0u) {                                  /* 0x0642B2 tst.b $40(a4) ; beq */
        r->d[0] = 0x0000003Au;                                       /* 0x0642B8 moveq #$3a, d0 */
    }
    wr16(m, a4 + 0x46u, (uint16_t)r->d[0]);                          /* 0x0642BA move.w d0, $46(a4) */
    push_long(m, r, 0x000642C4u);                                    /* 0x0642BE jsr $28c52.l */
    if (Gl_028C52(m, r) < 0) return -1;
    wr16(m, a4 + 0x36u, 0x0037u);                                    /* 0x0642C4 move.w #$37, $36(a4) */
    wr32(m, a4 + 0x28u, 0x00000D00u);                                /* 0x0642CA move.l #$d00, $28(a4) */
    wr32(m, a4 + 0x2Cu, 0x00000D00u);                                /* 0x0642D2 move.l #$d00, $2c(a4) */
    wr32(m, a4 + 0x64u, rd32(m, a4 + 0x08u));                        /* 0x0642DA move.l $8(a4), $64(a4) */
    wr32(m, a4 + 0x68u, rd32(m, a4 + 0x0Cu));                        /* 0x0642E0 move.l $c(a4), $68(a4) */
    wr32(m, a4 + 0x74u, rd32(m, a5 - 0x294Cu));                      /* 0x0642E6 move.l -$294c(a5), $74(a4) */
    r->d[3] = set_word(r->d[3], 0x01A6u);                            /* 0x0642EC move.w #$1a6, d3 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x11u));                /* 0x0642F0 move.w $11(a4), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x100u)); /* 0x0642F4 addi.w #$100, d1 */
    r->d[3] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] *
                         (int32_t)(int16_t)(uint16_t)r->d[1]);       /* 0x0642F8 muls.w d1, d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 8);                     /* 0x0642FA asr.l #$8, d3 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x42u); /* 0x0642FC move.b $42(a4), d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[2];            /* 0x064300 move.b d2, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[0] & 0x00FFu) + 0x80u);      /* 0x064302 addi.b #$80, d0 */
    wr8(m, a4 + 0x38u, (uint8_t)r->d[0]);                            /* 0x064306 move.b d0, $38(a4) */
    wr8(m, a4 + 0x39u, 0x80u);                                       /* 0x06430A move.b #$80, $39(a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                  /* 0x064310 move.w d2, d0 */
    push_long(m, r, 0x00064318u);                                    /* 0x064312 jsr $9e5e.l */
    q42_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)r->d[3]);       /* 0x064318 muls.w d3, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                     /* 0x06431A asr.l #$6, d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);              /* 0x06431C add.l d0, $8(a4) */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                  /* 0x064320 move.w d2, d0 */
    push_long(m, r, 0x00064328u);                                    /* 0x064322 jsr $9e4e.l */
    q42_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] *
                         (int32_t)(int16_t)(uint16_t)r->d[3]);       /* 0x064328 muls.w d3, d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                     /* 0x06432A asr.l #$6, d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);              /* 0x06432C add.l d0, $c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u); /* 0x064330 move.b $38(a4), d0 */
    push_long(m, r, 0x0006433Au);                                    /* 0x064334 jsr $9e5e.l */
    q42_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x06433A asr.l #$4, d0 */
    r->d[1] = r->d[0];                                               /* 0x06433C move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 2);                     /* 0x06433E asr.l #$2, d1 */
    r->d[0] += r->d[1];                                              /* 0x064340 add.l d1, d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                                    /* 0x064342 move.l d0, $18(a4) */
    if ((r->d[0] & 0x80000000u) == 0u) goto L6434A;                  /* 0x064346 bpl.b */
    r->d[0] = (uint32_t)(-(int32_t)r->d[0]);                         /* 0x064348 neg.l d0 */
L6434A:
    wr32(m, a4 + 0x6Cu, r->d[0]);                                    /* 0x06434A move.l d0, $6c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x38u); /* 0x06434E move.b $38(a4), d0 */
    push_long(m, r, 0x00064358u);                                    /* 0x064352 jsr $9e4e.l */
    q42_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 4);                     /* 0x064358 asr.l #$4, d0 */
    r->d[1] = r->d[0];                                               /* 0x06435A move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 2);                     /* 0x06435C asr.l #$2, d1 */
    r->d[0] += r->d[1];                                              /* 0x06435E add.l d1, d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                                    /* 0x064360 move.l d0, $1c(a4) */
    if ((r->d[0] & 0x80000000u) == 0u) goto L64368;                  /* 0x064364 bpl.b */
    r->d[0] = (uint32_t)(-(int32_t)r->d[0]);                         /* 0x064366 neg.l d0 */
L64368:
    wr32(m, a4 + 0x70u, r->d[0]);                                    /* 0x064368 move.l d0, $70(a4) */
    wr32(m, a4 + 0x20u, 0u);                                         /* 0x06436C clr.l $20(a4) */
    wr32(m, a4 + 0x04u, 0x00064378u);                                /* 0x064370 move.l #$64378, $4(a4) */

L64378:
    r->d[0] = rd32(m, a4 + 0x08u);                                   /* 0x064378 movem.l $8(a4), d0-d1 */
    r->d[1] = rd32(m, a4 + 0x0Cu);
    r->d[2] = rd32(m, a4 + 0x64u);                                   /* 0x06437E movem.l $64(a4), d2-d3 */
    r->d[3] = rd32(m, a4 + 0x68u);
    push_long(m, r, 0x0006438Au);                                    /* 0x064384 jsr $b7b6.l */
    if (Gl_00B7B6(m, r) < 0) return -1;
    if ((uint16_t)r->d[1] > 0x0070u) {                               /* 0x06438A cmpi.w #$70,d1 ; 0x06438E bls */
        push_long(m, r, 0x00064394u);                                /* 0x064390 jsr $643a4(pc) */
        q42_643a4(m, r);
        r->d[0] = rd32(m, a4 + 0x74u);                               /* 0x064394 move.l $74(a4), d0 */
        wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);          /* 0x064398 add.l d0, $c(a4) */
        wr32(m, a4 + 0x68u, rd32(m, a4 + 0x68u) + r->d[0]);          /* 0x06439C add.l d0, $68(a4) */
        return q42_649fa(m, r);                                      /* 0x0643A0 bra.w $649fa */
    }
    wr8(m, a4 + 0x62u, 0xFFu);                                       /* 0x0643EA st.b $62(a4) */
    wr32(m, a4 + 0x04u, 0x000643F6u);                                /* 0x0643EE move.l #$643f6, $4(a4) */

L643F6:
    if ((int32_t)rd32(m, a4 + 0x10u) > 0x6000) {                     /* 0x0643F6 cmpi.l #$6000 ; 0x0643FE ble */
        goto L64400;
    }
    r->d[1] = rd32(m, a4 + 0x10u);                                   /* 0x06441A move.l $10(a4), d1 */
    r->d[1] = (uint32_t)(-(int32_t)r->d[1]);                         /* 0x06441E neg.l d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 4);                     /* 0x064420 asr.l #$4, d1 */
    r->d[0] = rd32(m, a4 + 0x20u);                                   /* 0x064422 move.l $20(a4), d0 */
    if ((int32_t)r->d[1] <= (int32_t)r->d[0]) {                      /* 0x064426 cmp.l d0,d1 ; 0x064428 ble */
        goto L64400;
    }
    r->d[0] = r->d[1];                                               /* 0x06442A move.l d1, d0 */
    if ((int32_t)r->d[0] <= (int32_t)0xFFFFFF00u) {                  /* 0x06442C cmpi.l #$ffffff00 ; 0x064432 ble */
        goto L6443A;
    }
    r->d[0] = 0xFFFFFF00u;                                           /* 0x064434 move.l #$ffffff00, d0 */
    goto L6443A;                                                     /* 0x064432 ble taken over */

L64400:
    r->d[0] = rd32(m, a4 + 0x20u);                                   /* 0x064400 move.l $20(a4), d0 */
    r->d[0] -= 0x20u;                                                /* 0x064404 subi.l #$20, d0 */
    if ((int32_t)r->d[0] < (int32_t)0xFFFFFA00u) {                   /* 0x06440A cmpi.l #$fffffa00 ; 0x064410 bge */
        r->d[0] = 0xFFFFFA00u;                                       /* 0x064412 move.l #$fffffa00, d0 */
    }

L6443A:
    wr32(m, a4 + 0x20u, r->d[0]);                                    /* 0x06443A move.l d0, $20(a4) */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);              /* 0x06443E add.l d0, $10(a4) */
    if ((int32_t)rd32(m, a4 + 0x10u) < 0x100) {                      /* 0x064442 cmpi.l #$100 ; 0x06444A blt */
        goto L6448E;
    }
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x43u); /* 0x06444C move.b $43(a4), d2 */
    r->d[1] = set_word(r->d[1], 0x0500u);                            /* 0x064450 move.w #$500, d1 */
    push_long(m, r, 0x0006445Au);                                    /* 0x064454 jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0) return -1;
    push_long(m, r, 0x0006445Eu);                                    /* 0x06445A jsr $643a4(pc) */
    q42_643a4(m, r);
    r->d[0] = rd32(m, a4 + 0x74u);                                   /* 0x06445E move.l $74(a4), d0 */
    r->d[1] = r->d[0];                                               /* 0x064462 move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 7);                     /* 0x064464 asr.l #$7, d1 */
    r->d[0] -= r->d[1];                                              /* 0x064466 sub.l d1, d0 */
    wr32(m, a4 + 0x74u, r->d[0]);                                    /* 0x064468 move.l d0, $74(a4) */
    r->d[0] += 0x20u;                                                /* 0x06446C addi.l #$20, d0 */
    if ((uint32_t)r->d[0] > 0x40u) {                                 /* 0x064472 cmpi.l #$40 ; 0x064478 bhi */
        goto L6447E;
    }
    wr32(m, a4 + 0x74u, 0u);                                         /* 0x06447A clr.l $74(a4) */
L6447E:
    r->d[0] = rd32(m, a4 + 0x74u);                                   /* 0x06447E move.l $74(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);              /* 0x064482 add.l d0, $c(a4) */
    wr32(m, a4 + 0x68u, rd32(m, a4 + 0x68u) + r->d[0]);              /* 0x064486 add.l d0, $68(a4) */
    return q42_649fa(m, r);                                          /* 0x06448A bra.w $649fa */

L6448E:
    wr8(m, a4 + 0x62u, 0x00u);                                       /* 0x06448E sf.b $62(a4) */
    r->d[0] = rd32(m, a4 + 0x74u);                                   /* 0x064492 move.l $74(a4), d0 */
    wr32(m, a4 + 0x1Cu, rd32(m, a4 + 0x1Cu) + r->d[0]);              /* 0x064496 add.l d0, $1c(a4) */
    wr32(m, a4 + 0x74u, 0u);                                         /* 0x06449A clr.l $74(a4) */
    r->d[0] = 0x00000024u;                                           /* 0x06449E moveq #$24, d0 */
    if (rd8(m, a4 + 0x40u) != 0u) {                                  /* 0x0644A0 tst.b $40(a4) ; 0x0644A4 beq */
        r->d[0] = 0x00000038u;                                       /* 0x0644A6 moveq #$38, d0 */
    }
    wr16(m, a4 + 0x46u, (uint16_t)r->d[0]);                          /* 0x0644A8 move.w d0, $46(a4) */
    push_long(m, r, 0x000644B2u);                                    /* 0x0644AC jsr $28c52.l */
    if (Gl_028C52(m, r) < 0) return -1;
    wr32(m, a4 + 0x10u, 0u);                                         /* 0x0644B2 clr.l $10(a4) */
    wr32(m, a4 + 0x20u, 0u);                                         /* 0x0644B6 clr.l $20(a4) */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x43u); /* 0x0644BA move.b $43(a4), d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) |
              (uint8_t)(((uint16_t)r->d[2] & 0x00FFu) + 0x80u);      /* 0x0644BE addi.b #$80, d2 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[2];            /* 0x0644C2 move.b d2, d0 */
    push_long(m, r, 0x000644CAu);                                    /* 0x0644C4 jsr $9e5e.l */
    q42_ang5e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);                     /* 0x0644CA asr.l #$7, d0 */
    wr32(m, a4 + 0x6Cu, r->d[0]);                                    /* 0x0644CC move.l d0, $6c(a4) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[2];            /* 0x0644D0 move.b d2, d0 */
    push_long(m, r, 0x000644D8u);                                    /* 0x0644D2 jsr $9e4e.l */
    q42_ang4e(m, r);
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 7);                     /* 0x0644D8 asr.l #$7, d0 */
    wr32(m, a4 + 0x70u, r->d[0]);                                    /* 0x0644DA move.l d0, $70(a4) */
    wr8(m, a4 + 0x82u, 0x00u);                                       /* 0x0644DE clr.b $82(a4) */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7F0Au));              /* 0x0644E2 move.w -$7f0a(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + rd16(m, a5 + 0x02u))); /* 0x0644E6 add.w $2(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 7u)); /* 0x0644EA andi.w #$7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x10u)); /* 0x0644EE addi.w #$10, d0 */
    wr8(m, a4 + 0x83u, (uint8_t)r->d[0]);                            /* 0x0644F2 move.b d0, $83(a4) */
    wr16(m, a4 + 0x80u, 0x0038u);                                    /* 0x0644F6 move.w #$38, $80(a4) */
    wr32(m, a4 + 0x04u, 0x00064504u);                                /* 0x0644FC move.l #$64504, $4(a4) */

L64504:
    w = (uint16_t)(rd16(m, a4 + 0x80u) - 1u);                        /* 0x064504 subq.w #$1, $80(a4) */
    wr16(m, a4 + 0x80u, w);
    if ((w & 0x8000u) != 0u) {                                       /* 0x064508 bmi.w $645f0 */
        return -1;                                                   /* 0x0645F0 block not translated */
    }
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)rd8(m, a4 + 0x43u); /* 0x06450C move.b $43(a4), d2 */
    r->d[1] = set_word(r->d[1], 0x0500u);                            /* 0x064510 move.w #$500, d1 */
    push_long(m, r, 0x0006451Au);                                    /* 0x064514 jsr $3a9ae.l */
    if (Gl_03A9AE(m, r) < 0) return -1;
    if ((uint16_t)rd16(m, a4 + 0x80u) <= 0x0010u) {                  /* 0x06451A cmpi.w #$10 ; 0x064520 bls */
        goto L64550;
    }
    r->d[0] = rd32(m, a4 + 0x18u);                                   /* 0x064522 move.l $18(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x6Cu);                                   /* 0x064526 move.l $6c(a4), d1 */
    r->d[1] -= r->d[0];                                              /* 0x06452A sub.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);                     /* 0x06452C asr.l #$5, d1 */
    r->d[0] += r->d[1];                                              /* 0x06452E add.l d1, d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                                    /* 0x064530 move.l d0, $18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);              /* 0x064534 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                   /* 0x064538 move.l $1c(a4), d0 */
    r->d[1] = rd32(m, a4 + 0x70u);                                   /* 0x06453C move.l $70(a4), d1 */
    r->d[1] -= r->d[0];                                              /* 0x064540 sub.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);                     /* 0x064542 asr.l #$5, d1 */
    r->d[0] += r->d[1];                                              /* 0x064544 add.l d1, d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                                    /* 0x064546 move.l d0, $1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);              /* 0x06454A add.l d0, $c(a4) */
    goto L64574;                                                     /* 0x06454E bra.b */

L64550:
    r->d[0] = rd32(m, a4 + 0x18u);                                   /* 0x064550 move.l $18(a4), d0 */
    r->d[1] = r->d[0];                                               /* 0x064554 move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);                     /* 0x064556 asr.l #$5, d1 */
    r->d[0] -= r->d[1];                                              /* 0x064558 sub.l d1, d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                                    /* 0x06455A move.l d0, $18(a4) */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);              /* 0x06455E add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x1Cu);                                   /* 0x064562 move.l $1c(a4), d0 */
    r->d[1] = r->d[0];                                               /* 0x064566 move.l d0, d1 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 5);                     /* 0x064568 asr.l #$5, d1 */
    r->d[0] -= r->d[1];                                              /* 0x06456A sub.l d1, d0 */
    wr32(m, a4 + 0x1Cu, r->d[0]);                                    /* 0x06456C move.l d0, $1c(a4) */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);              /* 0x064570 add.l d0, $c(a4) */

L64574:
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x80u));                /* 0x064574 move.w $80(a4), d0 */
    if ((uint16_t)r->d[0] > 0x0020u) {                               /* 0x064578 cmpi.w #$20 ; 0x06457C bhi */
        goto L6458E;
    }
    if ((uint16_t)r->d[0] <= 0x0018u) {                              /* 0x06457E cmpi.w #$18 ; 0x064582 bls */
        goto L6458E;
    }
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 3u)); /* 0x064584 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] != 0u) {                                   /* 0x064588 bne.b */
        goto L6458E;
    }
    push_long(m, r, 0x0006458Eu);                                    /* 0x06458A jsr $64592(pc) */
    q42_64592(m, r);

L6458E:
    return q42_64ab0(m, r);                                          /* 0x06458E bra.w $64ab0 */
}
