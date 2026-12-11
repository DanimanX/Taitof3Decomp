/* ROM 0x050000: thunk (bra.w 0x050120) to Stage 11 boss tick;
 * 0x050120: multi-part Stage 11 boss tick (4 front turrets, 6 body turrets, 2 wings, core) */
#include "gl_auto.h"

static uint32_t divu_w(uint32_t d0, uint16_t d2)
{
    uint32_t q, rem;

    if (d2 == 0u)
        return d0;
    q = d0 / d2;
    rem = d0 % d2;
    if (q > 0xFFFFu)
        return d0;
    return ((rem & 0xFFFFu) << 16) | (q & 0xFFFFu);
}

static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, rem;

    if (d2 == 0u)
        return d0;
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    rem = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767)
        return d0;
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

/* 0x03A3B8: allocate 0x180-byte effect slot from 0x414208/0x418A08 */
static int sub_03A3B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d7;
    uint8_t nb;

    push_long(m, r, r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x6209u);
    wr8(m, a5 + 0x6209u, nb);
    if ((nb & 0x80u) != 0u) {
        a1 = 0x00418A08u;
        d7 = 0x2Fu;
        for (;;) {
            a1 -= 0x180u;
            if (rd16(m, a1) == 0u)
                goto alloc;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    } else {
        a1 = 0x00414208u;
        d7 = 0x2Fu;
        for (;;) {
            if (rd16(m, a1) == 0u)
                goto alloc;
            a1 += 0x180u;
            d7 = (uint16_t)(d7 - 1u);
            if (d7 == 0xFFFFu)
                break;
        }
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = 0u;
    r->a[7] += 4u;
    return 0;

alloc:
    wr16(m, a1, (uint16_t)r->d[3]);
    wr32(m, a1 + 4u, rd32(m, 0x0003904Cu + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 4u));
    wr32(m, a1 + 8u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x07FFu);
    wr16(m, a1 + 0x26u, 0x07FFu);
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;
    return 0;
}

/* 0x04B69A: snap angle D0.b to multiple of 8 */
static int sub_04B69A(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0, d1, d2;
    int bit3;

    (void)m;
    d0 = (uint8_t)((uint8_t)r->d[0] + 0x04u);
    d0 = (uint8_t)(d0 & 0xF8u);
    bit3 = (d0 & 0x08u) != 0u;
    d0 = (uint8_t)(d0 & ~0x08u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    if (!bit3)
        goto move_d0_to_d1;
    d1 = (uint8_t)r->d[1];
    d2 = (uint8_t)(d0 - d1);
    if ((int8_t)d2 < 0)
        d2 = (uint8_t)(0u - d2);
    if (d2 > 0x10u)
        goto move_d0_to_d1;
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d1;
    r->a[7] += 4u;
    return 0;

move_d0_to_d1:
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (uint8_t)r->d[0];
    r->a[7] += 4u;
    return 0;
}

/* 0x048FA0: octant lookup into 0x49078 table */
static int sub_048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t d2;
    uint32_t a0;

    d2 = (uint16_t)d1;
    d1 = (uint16_t)((uint16_t)d1 << 2);
    d1 = (uint16_t)((uint16_t)d1 + d2);
    d1 = (uint16_t)((uint16_t)d1 << 3);
    d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x04u);
    d0 = set_word(d0, (uint16_t)d0 & 0x00F8u);
    d2 = (uint16_t)((uint16_t)d0 >> 5);
    switch (d2) {
    case 0:
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint16_t)d0;
        d0 = rd32(m, a0);
        d1 = rd32(m, a0 + 4u);
        break;
    case 1:
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x40u);
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = rd32(m, a0 + 4u);
        break;
    case 2:
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x40u);
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = 0u - rd32(m, a0 + 4u);
        break;
    case 3:
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0x80u);
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint16_t)d0;
        d0 = 0u - rd32(m, a0);
        d1 = rd32(m, a0 + 4u);
        break;
    case 4:
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0x80u);
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint16_t)d0;
        d0 = 0u - rd32(m, a0);
        d1 = 0u - rd32(m, a0 + 4u);
        break;
    case 5:
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 + 0xC0u);
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = 0u - rd32(m, a0 + 4u);
        d1 = 0u - d1;
        break;
    case 6:
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)((uint8_t)d0 - 0xC0u);
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint16_t)d0;
        d1 = rd32(m, a0);
        d0 = rd32(m, a0 + 4u);
        d1 = 0u - d1;
        break;
    default:
        d0 = (d0 & 0xFFFFFF00u) | (uint8_t)(0u - (uint8_t)d0);
        d0 = set_word(d0, (uint16_t)d0 + (uint16_t)d1);
        a0 = 0x00049078u + (uint16_t)d0;
        d0 = rd32(m, a0);
        d1 = 0u - rd32(m, a0 + 4u);
        break;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}

/* 0x04B624: speed/duration helper */
static int sub_04B624(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d3 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2]);
    uint32_t tmp;

    (void)m;
    r->d[3] = set_word(r->d[3], d3);
    r->d[0] = r->d[0] << 1;
    tmp = divu_w(r->d[0], d3);
    if ((uint16_t)tmp == 0u) {
        r->d[0] = set_word(r->d[0], (uint16_t)tmp);
        r->a[7] += 4u;
        return 0;
    }
    r->d[0] = tmp;
    {
        uint32_t t = r->d[1];
        r->d[1] = r->d[2];
        r->d[2] = t;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - (uint16_t)r->d[2]);
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];
    r->d[1] = divs_w(r->d[1], (uint16_t)r->d[0]);
    r->a[7] += 4u;
    return 0;
}

/* 0x03A51A: allocate 0x80-byte child slot */
static int sub_03A51A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d3 = (uint16_t)r->d[3];
    uint32_t a1 = 0u;
    uint16_t d7;
    uint8_t nb;
    int found = 0;

    push_long(m, r, r->d[7]);
    nb = (uint8_t)~rd8(m, a5 + 0x620Au);
    wr8(m, a5 + 0x620Au, nb);

    if ((nb & 0x80u) != 0u) {
        a1 = 0x00419A08u;
        d7 = 0x001Fu;
        do {
            a1 -= 0x80u;
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
        } while (--d7 != 0xFFFFu);
    } else {
        a1 = 0x00418A08u;
        d7 = 0x001Fu;
        do {
            if (rd16(m, a1) == 0u) {
                found = 1;
                break;
            }
            a1 += 0x80u;
        } while (--d7 != 0xFFFFu);
    }

    if (found) {
        wr16(m, a1, d3);
        wr32(m, a1 + 0x04u, rd32(m, 0x00039434u + (uint32_t)(int32_t)(int16_t)d3 * 4u));
        wr32(m, a1 + 0x08u, r->d[0]);
        wr32(m, a1 + 0x0Cu, r->d[1]);
        wr32(m, a1 + 0x10u, r->d[2]);
        wr32(m, a1 + 0x40u, r->d[4]);
        wr32(m, a1 + 0x3Cu, 0u);
        wr16(m, a1 + 0x34u, 0u);
        wr16(m, a1 + 0x3Au, 0u);
        wr16(m, a1 + 0x24u, 0x07FFu);
        wr16(m, a1 + 0x26u, 0x07FFu);
    } else {
        a1 = 0u;
    }

    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
    r->a[1] = a1;
    return 0;
}

/* 0x048B8A: spawn rotated child projectile */
static int sub_048B8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;
    uint16_t d2w, d3w;
    uint8_t d3;

    if (rd8(m, a5 - 0x34EFu) == 0u || rd8(m, a5 - 0x5CE4u) != 0u) {
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] << 8) + rd32(m, a5 - 0x2968u);
    r->d[1] = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[1] << 8);
    r->d[3] = 2u;
    push_long(m, r, 0x048BAEu);
    sub_03A51A(m, r);
    a1 = r->a[1];
    if (a1 == 0u) {
        r->d[0] = 0u;
        r->a[7] += 4u;
        return 0;
    }
    wr32(m, a1 + 0x70u, r->a[0]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)r->d[5];
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[6]);
    if ((r->d[1] & 0x8000u) != 0u) {
        r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x80u);
    }
    d3 = (uint8_t)r->d[0];
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3;
    push_long(m, r, 0x048BC8u);
    sub_048FA0(m, r);
    wr32(m, a1 + 0x08u, rd32(m, a1 + 0x08u) + r->d[0]);
    wr32(m, a1 + 0x0Cu, rd32(m, a1 + 0x0Cu) + r->d[1]);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d3;
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[7]);
    if ((r->d[1] & 0x8000u) != 0u) {
        r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] - 0x40u);
    } else {
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[0] + 0x40u);
    }
    push_long(m, r, 0x048BE6u);
    sub_048FA0(m, r);
    wr32(m, a1 + 0x08u, rd32(m, a1 + 0x08u) + r->d[0]);
    wr32(m, a1 + 0x0Cu, rd32(m, a1 + 0x0Cu) + r->d[1]);

    r->d[0] = 0x00003000u;
    r->d[4] = set_word(r->d[4], ((uint16_t)r->d[4] & 0x000Fu) << 4);
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] + rd16(m, a5 - 0x5CF0u));
    d2w = rd16(m, 0x00048AAAu + (uint32_t)(int16_t)(uint16_t)r->d[4] * 2u);
    r->d[2] = set_word(r->d[2], d2w);
    wr16(m, a1 + 0x64u, d2w);

    r->d[1] = (uint32_t)(int32_t)(int16_t)d2w << 8;
    d3w = (uint16_t)((rd32(m, a1 + 0x10u) >> 8) + 0x0100u);
    r->d[3] = set_word(r->d[3], d3w);
    r->d[1] = divu_w(r->d[1], d3w);
    wr16(m, a1 + 0x66u, (uint16_t)r->d[1]);

    push_long(m, r, 0x048C4Cu);
    sub_04B624(m, r);
    wr16(m, a1 + 0x60u, (uint16_t)r->d[0]);
    wr16(m, a1 + 0x68u, (uint16_t)r->d[1]);
    r->d[1] = rd32(m, a1 + 0x10u);
    r->d[1] = divu_w(r->d[1], (uint16_t)r->d[0]);
    r->d[1] = set_word(r->d[1], (uint16_t)(0u - (uint16_t)r->d[1]));
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];
    wr32(m, a1 + 0x20u, r->d[1]);
    wr8(m, a1 + 0x62u, (uint8_t)r->d[5]);
    r->d[0] = 0xFFFFFFFFu;
    r->a[7] += 4u;
    return 0;
}

/* 0x047E32: fetch packed sprite/vertex script row and tail-call 0x29BD8/0x2A04E */
static int sub_047E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t v, idx;
    uint32_t target;

    r->d[2] = r->d[2] + 0x00000100u;
    r->a[0] = rd32(m, a3 + 0x04u);
    wr16(m, a3, (uint16_t)(rd16(m, a3) + 1u));
    r->d[6] = set_word(r->d[6], rd16(m, a3));

    v = rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6] * 2u);
    r->d[6] = set_word(r->d[6], v);
    if ((int16_t)v < 0) {
        r->d[6] = 0u;
        wr16(m, a3, 0u);
    }

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    idx = rd16(m, a3 + 0x02u);
    r->d[3] = set_word(r->d[3], idx);

    switch ((int16_t)idx) {
    case 4: {
        uint32_t t = r->d[5];
        r->d[5] = r->d[6];
        r->d[6] = t;
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] * 2u));
        break;
    }
    default:
        return Gl_047E32(m, r);
    }

    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 2));
    r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] * 2u));
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + (uint16_t)r->d[3]));
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = set_word(r->d[3], ((uint16_t)r->d[3] & 0x00C0u) + 0x0012u);
    r->a[0] = rd32(m, a3 + 0x08u) + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6];
    target = rd32(m, a3 + 0x0Cu);
    r->a[3] = target;
    if (target == 0x00029BD8u)
        return Gl_029BD8(m, r);
    if (target == 0x0002A04Eu)
        return Gl_02A04E(m, r);
    return -1;
}

/* 0x051FBE: turret aim & fire sub-machine (A3 = turret state) */
static int sub_051FBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t fn = rd32(m, a3);
    uint16_t w;
    uint8_t b;

    if (fn == 0x000520E2u)
        goto l520E2;
    if (fn != 0x00051FEAu)
        return -1; /* 0x051FC2 (no capture reaches it yet, not counted) */

l51FEA:
    /* 0x051FEA  tst.b $63(a4) ; bne.w $522b4 */
    if (rd8(m, a4 + 0x63u) != 0u) {
        r->a[7] = sp + 4u;
        return 0;
    }
    /* 0x051FF2  tst.b $15(a3) ; bne.w $520ec */
    if (rd8(m, a3 + 0x15u) != 0u)
        goto l520EC;

    /* 0x051FFA  movem.w $8(a3), d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 0x08u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 0x0Au);
    /* 0x052000  jsr $4b4f6.l */
    push_long(m, r, 0x052006u);
    if (Gl_04B4F6(m, r) < 0)
        return -1;
    /* 0x052006  move.b d0, $12(a3) ; 0x05200A  move.w d1, $e(a3) */
    wr8(m, a3 + 0x12u, (uint8_t)r->d[0]);
    wr16(m, a3 + 0x0Eu, (uint16_t)r->d[1]);

    /* 0x05200E  move.w $10(a3), d0 ; move.w #$2c0, d1 ; move.b $12(a3), d2 */
    r->d[0] = set_word(r->d[0], rd16(m, a3 + 0x10u));
    r->d[1] = set_word(r->d[1], 0x02C0u);
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a3 + 0x12u);
    /* 0x05201A  jsr $3a982.l */
    push_long(m, r, 0x052020u);
    if (Gl_03A982(m, r) < 0)
        return -1;
    /* 0x052020  move.w d0, $10(a3) */
    wr16(m, a3 + 0x10u, (uint16_t)r->d[0]);

    /* 0x052024  move.b $10(a3), d0 ; move.b $14(a3), d1 ; jsr $4b69a.l */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a3 + 0x10u);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a3 + 0x14u);
    push_long(m, r, 0x052032u);
    sub_04B69A(m, r);
    /* 0x052032  move.b d0, $13(a3) ; 0x052036  move.b d1, $14(a3) */
    wr8(m, a3 + 0x13u, (uint8_t)r->d[0]);
    wr8(m, a3 + 0x14u, (uint8_t)r->d[1]);

    /* 0x05203A  tst.w $c(a3) ; bmi.b $52048 */
    w = rd16(m, a3 + 0x0Cu);
    if ((w & 0x8000u) == 0u) {
        /* 0x052040  subq.w #$1, $c(a3) ; bpl.w $520fc */
        w = (uint16_t)(w - 1u);
        wr16(m, a3 + 0x0Cu, w);
        if ((w & 0x8000u) == 0u) {
            r->a[7] = sp + 4u;
            return 0;
        }
    }

    /* 0x052048  move.b $12(a3), d0 ; sub.b $10(a3), d0 ; addi.b #$10, d0 ; cmpi.b #$20, d0 ; bhi.w $520fc */
    b = (uint8_t)(rd8(m, a3 + 0x12u) - rd8(m, a3 + 0x10u));
    b = (uint8_t)(b + 0x10u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b > 0x20u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x05205C  move.b $12(a3), d0 ; moveq #$48, d1 ; addi.b #$58, d0 ; cmpi.b #$30, d0 ; bhi.b $52070 */
    b = (uint8_t)(rd8(m, a3 + 0x12u) + 0x58u);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    r->d[1] = 0x00000048u;
    if (b <= 0x30u) {
        /* 0x05206C  addi.w #$38, d1 */
        r->d[1] = 0x00000080u;
    }
    /* 0x052070  cmp.w $e(a3), d1 ; bcc.b $520ec */
    if ((uint16_t)r->d[1] >= rd16(m, a3 + 0x0Eu))
        goto l520EC;

    /* 0x052076  move.w $a(a3), d0 ; move.w -$5cf0(a5), d1 ; add.w d1, d0 ; addi.w #$a0, d1 ; cmp.w d1, d0 ; bhi.b $520ec */
    {
        uint16_t d1w = rd16(m, a5 - 0x5CF0u);
        uint16_t d0w = (uint16_t)(rd16(m, a3 + 0x0Au) + d1w);
        d1w = (uint16_t)(d1w + 0x00A0u);
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        if (d0w > d1w)
            goto l520EC;
    }

    /* 0x052088..0520C6  fire two projectiles via 0x048B8A */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 0x08u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 0x0Au);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[4] = 0x00010000u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3 + 0x13u);
    r->d[6] = 0x0000000Du;
    r->d[7] = 0x00000007u;
    r->a[0] = a3 + 0x08u;
    push_long(m, r, 0x0520AAu);
    sub_048B8A(m, r);

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 0x08u);
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 0x0Au);
    r->d[2] = rd32(m, a4 + 0x10u);
    r->d[4] = 0x00010000u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | rd8(m, a3 + 0x13u);
    r->d[6] = 0x0000000Du;
    r->d[7] = 0xFFFFFFF9u;
    r->a[0] = a3 + 0x08u;
    push_long(m, r, 0x0520CCu);
    sub_048B8A(m, r);

    /* 0x0520CC  move.l #$520e2, (a3) */
    wr32(m, a3, 0x000520E2u);
    {
        uint16_t d0w = (uint16_t)(0u - (rd16(m, a5 - 0x5CF0u) >> 1) + 0x10u);
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a3 + 0x0Cu, d0w);
    }

l520E2:
    /* 0x0520E2  subq.w #$1, $c(a3) ; bmi.w $51fd4 */
    w = (uint16_t)(rd16(m, a3 + 0x0Cu) - 1u);
    wr16(m, a3 + 0x0Cu, w);
    if ((w & 0x8000u) != 0u) {
        /* 0x051FD4  move.l #$51fea, (a3) */
        wr32(m, a3, 0x00051FEAu);
        {
            uint16_t d0w = (uint16_t)(0u - (rd16(m, a5 - 0x5CF0u) >> 1) + 0x38u);
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a3 + 0x0Cu, d0w);
        }
        goto l51FEA;
    }
    r->a[7] = sp + 4u;
    return 0;

l520EC:
    /* 0x0520EC  reload cooldown */
    {
        uint16_t d0w = (uint16_t)(0u - (rd16(m, a5 - 0x5CF0u) >> 1) + 0x1Cu);
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a3 + 0x0Cu, d0w);
    }
    r->a[7] = sp + 4u;
    return 0;
}

typedef struct {
    uint16_t a3_off, hit_off, state_off, hp_off, flash_off, dead_off, frame_off;
    uint16_t y_off;
    uint32_t dy;
    uint32_t ret_fbe, ret_7f8, ret_2d4, ret_446, ret_1f24, ret_884, ret_3b8;
    uint32_t smoke_fn, next_pc;
} front_turret_t;

static int run_front_turret(const f3mem_t *m, f3regs_t *r, const front_turret_t *t)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* movem.w -$4504(a5), d0-d1 ; addi.w #0,d0 ; addi.w #y_off,d1 ; movem.w d0-d1, 8(a3) */
    {
        uint16_t d0w = rd16(m, a5 - 0x4504u);
        uint16_t d1w = (uint16_t)(rd16(m, a5 - 0x4502u) + t->y_off);
        r->d[0] = (uint32_t)(int32_t)(int16_t)d0w;
        r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;
        wr16(m, a4 + t->a3_off + 0x08u, d0w);
        wr16(m, a4 + t->a3_off + 0x0Au, d1w);
    }
    r->a[3] = a4 + t->a3_off;
    push_long(m, r, t->ret_fbe);
    if (sub_051FBE(m, r) < 0)
        return -1;

    r->a[0] = a4 + t->hit_off;
    push_long(m, r, t->ret_7f8);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    wr8(m, a4 + t->hit_off + 0x11u, ((uint16_t)r->d[1] != 0u) ? 0xFFu : 0x00u);
    if ((uint16_t)r->d[1] == 0u) {
        wr8(m, a4 + t->flash_off, 0u);
    } else {
        uint16_t d0w = (uint16_t)r->d[1] & 0x3FFFu;
        uint16_t hp = (uint16_t)(rd16(m, a4 + t->hp_off) - d0w);
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + t->hp_off, hp);
        if ((hp & 0x8000u) != 0u) {
            r->d[0] = 0x00000500u;
            push_long(m, r, t->ret_1f24);
            if (Gl_001F24(m, r) < 0)
                return -1;
            r->a[0] = a4 + t->hit_off;
            push_long(m, r, t->ret_884);
            if (Gl_030884(m, r) < 0)
                return -1;
            wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u));
            wr32(m, a4 + t->state_off, t->smoke_fn);
            wr8(m, a4 + t->dead_off, 0xFFu);
            wr8(m, a4 + t->flash_off, (uint8_t)((rd8(m, a5 - 0x7F0Au) & 3u) + 0x10u));
            r->d[0] = 0u;
            r->d[1] = t->dy;
            r->d[2] = 0xFFFFFF00u;
            r->d[3] = 0x0000001Bu;
            r->d[4] = 0x40000002u;
            push_long(m, r, t->ret_3b8);
            sub_03A3B8(m, r);
            if (r->a[1] != 0u) {
                uint32_t a1 = r->a[1];
                r->a[0] = a4 + 0x08u;
                wr32(m, a1 + 0x3Cu, r->a[0]);
                wr32(m, a1 + 0x60u, 0x00052548u);
                r->d[0] = rd32(m, a4 + 0x18u);
                r->d[1] = rd32(m, a4 + 0x1Cu);
                r->d[2] = rd32(m, a4 + 0x20u);
                wr32(m, a1 + 0x18u, r->d[0]);
                wr32(m, a1 + 0x1Cu, r->d[1]);
                wr32(m, a1 + 0x20u, r->d[2]);
                {
                    uint8_t b = rd8(m, a5 - 0x7F09u) & 3u;
                    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
                    wr8(m, a1 + 0x64u, b);
                }
            }
            {
                uint8_t b = (uint8_t)(rd8(m, a4 + t->flash_off) - 1u);
                wr8(m, a4 + t->flash_off, b);
                if ((b & 0x80u) != 0u) {
                    wr32(m, a4 + t->state_off, t->next_pc);
                    return 0;
                }
                r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
                r->d[0] = 0u;
                r->d[1] = set_word(r->d[1], t->y_off);
                r->d[5] = (uint32_t)(rd8(m, a4 + t->frame_off) >> 4);
                r->a[0] = 0x000C4904u;
                push_long(m, r, t->next_pc);
                if (Gl_02A2D4(m, r) < 0)
                    return -1;
            }
            return 0;
        }
        wr8(m, a4 + t->flash_off, (uint8_t)~rd8(m, a4 + t->flash_off));
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (rd8(m, a4 + t->flash_off) != 0u)
        r->d[3] = 0x00000042u;
    r->d[0] = 0u;
    r->d[1] = set_word(r->d[1], t->y_off);
    r->d[5] = (uint32_t)(rd8(m, a4 + t->frame_off) >> 4);
    r->a[0] = 0x000C4904u;
    push_long(m, r, t->ret_2d4);
    if (Gl_02A2D4(m, r) < 0)
        return -1;

    r->d[2] = rd32(m, a4 + t->hp_off);
    r->d[2] = set_word(r->d[2], 2u);
    r->d[3] = set_word(r->d[3], 2u);
    r->d[4] = 0u;
    r->d[5] = rd32(m, a4 + 0x08u);
    r->d[6] = rd32(m, a4 + 0x0Cu) + t->dy;
    r->d[7] = rd32(m, a4 + 0x10u);
    r->a[0] = a4 + t->hit_off;
    push_long(m, r, t->ret_446);
    if (Gl_030446(m, r) < 0)
        return -1;
    return 0;
}

typedef struct {
    uint16_t state_off, hp_off, flash_off, hit_off;
    uint32_t d0_x;
    uint16_t d1_y, d2_w, d3_w;
    uint32_t tbl, dx, dy, score;
    uint16_t score_add;
    uint32_t smoke_d4, smoke_fn;
    uint8_t smoke_and, flash_col;
    uint16_t dead_flag_off; /* 0 if none */
    uint32_t ret_7f8, ret_254, ret_446, ret_1f24, ret_884, ret_3b8;
    uint32_t smoke_pc, next_pc;
} body_turret_t;

static int run_body_turret(const f3mem_t *m, f3regs_t *r, const body_turret_t *t, int check_only_guard)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (!check_only_guard) {
        r->a[0] = a4 + t->hit_off;
        push_long(m, r, t->ret_7f8);
        if (Gl_0307F8(m, r) < 0)
            return -1;
        if ((uint16_t)r->d[1] == 0u) {
            wr8(m, a4 + t->flash_off, 0u);
        } else {
            uint16_t d0w = (uint16_t)r->d[1] & 0x3FFFu;
            uint16_t hp = (uint16_t)(rd16(m, a4 + t->hp_off) - d0w);
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a4 + t->hp_off, hp);
            if ((hp & 0x8000u) != 0u) {
                r->d[0] = t->score;
                push_long(m, r, t->ret_1f24);
                if (Gl_001F24(m, r) < 0)
                    return -1;
                r->a[0] = a4 + t->hit_off;
                push_long(m, r, t->ret_884);
                if (Gl_030884(m, r) < 0)
                    return -1;
                wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + t->score_add));
                if (t->dead_flag_off != 0u)
                    wr8(m, a4 + t->dead_flag_off, 0xFFu);
                wr32(m, a4 + t->state_off, t->smoke_pc);
                wr8(m, a4 + t->flash_off, (uint8_t)((rd8(m, a5 - 0x7F0Au) & 3u) + 0x10u));
                r->d[0] = t->dx;
                r->d[1] = t->dy;
                r->d[2] = 0xFFFFFF00u;
                r->d[3] = 0x0000001Bu;
                r->d[4] = t->smoke_d4;
                push_long(m, r, t->ret_3b8);
                sub_03A3B8(m, r);
                if (r->a[1] != 0u) {
                    uint32_t a1 = r->a[1];
                    r->a[0] = a4 + 0x08u;
                    wr32(m, a1 + 0x3Cu, r->a[0]);
                    wr32(m, a1 + 0x60u, t->smoke_fn);
                    r->d[0] = rd32(m, a4 + 0x18u);
                    r->d[1] = rd32(m, a4 + 0x1Cu);
                    r->d[2] = rd32(m, a4 + 0x20u);
                    wr32(m, a1 + 0x18u, r->d[0]);
                    wr32(m, a1 + 0x1Cu, r->d[1]);
                    wr32(m, a1 + 0x20u, r->d[2]);
                    {
                        uint8_t b = rd8(m, a5 - 0x7F09u) & t->smoke_and;
                        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
                        wr8(m, a1 + 0x64u, b);
                    }
                }
                {
                    uint8_t b = (uint8_t)(rd8(m, a4 + t->flash_off) - 1u);
                    wr8(m, a4 + t->flash_off, b);
                    if ((b & 0x80u) != 0u) {
                        wr32(m, a4 + t->state_off, t->next_pc);
                        return 0;
                    }
                    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
                    r->d[0] = t->d0_x;
                    r->d[1] = set_word(r->d[1], t->d1_y);
                    r->a[0] = t->tbl;
                    push_long(m, r, t->next_pc);
                    if (Gl_02A254(m, r) < 0)
                        return -1;
                }
                return 0;
            }
            wr8(m, a4 + t->flash_off, (uint8_t)~rd8(m, a4 + t->flash_off));
        }
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (rd8(m, a4 + t->flash_off) != 0u)
        r->d[3] = t->flash_col;
    r->d[0] = t->d0_x;
    r->d[1] = set_word(r->d[1], t->d1_y);
    r->a[0] = t->tbl;
    push_long(m, r, t->ret_254);
    if (Gl_02A254(m, r) < 0)
        return -1;

    if (check_only_guard)
        return 0;

    r->d[2] = rd32(m, a4 + t->hp_off);
    r->d[2] = set_word(r->d[2], t->d2_w);
    r->d[3] = set_word(r->d[3], t->d3_w);
    r->d[4] = 0u;
    r->d[5] = rd32(m, a4 + 0x08u) + t->dx;
    r->d[6] = rd32(m, a4 + 0x0Cu) + t->dy;
    r->d[7] = rd32(m, a4 + 0x10u);
    r->a[0] = a4 + t->hit_off;
    push_long(m, r, t->ret_446);
    if (Gl_030446(m, r) < 0)
        return -1;
    return 0;
}

typedef struct {
    uint16_t flags_off, bit, hp_off, hit_off, flash_off, frame_off;
    uint32_t d0_x;
    uint16_t d1_y, d5_add;
    uint32_t dx, dy;
    uint32_t ret_7f8, ret_2d4, ret_446, ret_1f24, ret_3b8;
} wing_part_t;

static int run_wing_part(const f3mem_t *m, f3regs_t *r, const wing_part_t *p)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if ((rd8(m, a4 + p->flags_off) & (1u << p->bit)) != 0u)
        return 0;
    if ((rd16(m, a4 + p->hp_off) & 0x8000u) != 0u)
        goto dead;

    r->a[0] = a4 + p->hit_off;
    push_long(m, r, p->ret_7f8);
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] == 0u) {
        wr8(m, a4 + p->flash_off, 0u);
    } else {
        uint16_t d0w = (uint16_t)r->d[1] & 0x3FFFu;
        uint16_t hp = (uint16_t)(rd16(m, a4 + p->hp_off) - d0w);
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a4 + p->hp_off, hp);
        if ((hp & 0x8000u) != 0u)
            goto dead;
        wr8(m, a4 + p->flash_off, (uint8_t)~rd8(m, a4 + p->flash_off));
    }

    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    if (rd8(m, a4 + p->flash_off) != 0u)
        r->d[3] = 0x0000005Au;
    r->d[0] = p->d0_x;
    r->d[1] = set_word(r->d[1], p->d1_y);
    r->d[5] = set_word(r->d[5], (uint16_t)((rd16(m, a4 + p->frame_off) >> 2) + p->d5_add));
    r->a[0] = 0x000C4992u;
    push_long(m, r, p->ret_2d4);
    if (Gl_02A2D4(m, r) < 0)
        return -1;

    r->d[2] = rd32(m, a4 + p->hp_off);
    r->d[2] = set_word(r->d[2], 1u);
    r->d[3] = set_word(r->d[3], 1u);
    r->d[4] = 3u;
    r->d[5] = rd32(m, a4 + 0x08u) + p->dx;
    r->d[6] = rd32(m, a4 + 0x0Cu) + p->dy;
    r->d[7] = rd32(m, a4 + 0x10u);
    r->a[0] = a4 + p->hit_off;
    push_long(m, r, p->ret_446);
    if (Gl_030446(m, r) < 0)
        return -1;
    return 0;

dead:
    wr8(m, a4 + p->flags_off, (uint8_t)(rd8(m, a4 + p->flags_off) | (1u << p->bit)));
    r->d[0] = 0x00000500u;
    push_long(m, r, p->ret_1f24);
    if (Gl_001F24(m, r) < 0)
        return -1;
    wr16(m, a5 - 0x4732u, (uint16_t)(rd16(m, a5 - 0x4732u) + 1u));
    r->d[0] = p->dx;
    r->d[1] = p->dy;
    r->d[2] = 0xFFFFFF00u;
    r->d[3] = 0x0000001Bu;
    r->d[4] = 0x40000002u;
    push_long(m, r, p->ret_3b8);
    sub_03A3B8(m, r);
    if (r->a[1] != 0u) {
        uint32_t a1 = r->a[1];
        r->a[0] = a4 + 0x08u;
        wr32(m, a1 + 0x3Cu, r->a[0]);
        wr32(m, a1 + 0x60u, 0x00052548u);
        r->d[0] = rd32(m, a4 + 0x18u);
        r->d[1] = rd32(m, a4 + 0x1Cu);
        r->d[2] = rd32(m, a4 + 0x20u);
        wr32(m, a1 + 0x18u, r->d[0]);
        wr32(m, a1 + 0x1Cu, r->d[1]);
        wr32(m, a1 + 0x20u, r->d[2]);
        {
            uint8_t b = rd8(m, a5 - 0x7F09u) & 1u;
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
            wr8(m, a1 + 0x64u, b);
        }
    }
    return 0;
}

static int sub_050120(const f3mem_t *m, f3regs_t *r)
{
    static const front_turret_t ft[4] = {
        { 0x80u, 0x84u, 0x98u, 0x9Cu, 0x9Eu, 0x9Fu, 0x93u, 0x0170u, 0x22800u,
          0x05014Eu, 0x050158u, 0x05019Au, 0x0501C2u, 0x0501D2u, 0x0501DCu, 0x050218u, 0x050242u, 0x050270u },
        { 0xA0u, 0xA4u, 0xB8u, 0xBCu, 0xBEu, 0xBFu, 0xB3u, 0x0150u, 0x1F800u,
          0x050292u, 0x05029Cu, 0x0502DEu, 0x050306u, 0x050316u, 0x050320u, 0x05035Cu, 0x050386u, 0x0503B4u },
        { 0xC0u, 0xC4u, 0xD8u, 0xDCu, 0xDEu, 0xDFu, 0xD3u, 0x0090u, 0x0D800u,
          0x0503D6u, 0x0503E0u, 0x050422u, 0x05044Au, 0x05045Au, 0x050464u, 0x0504A0u, 0x0504CAu, 0x0504F8u },
        { 0xE0u, 0xE4u, 0xF8u, 0xFCu, 0xFEu, 0xFFu, 0xF3u, 0x0070u, 0x0A800u,
          0x05051Au, 0x050524u, 0x050566u, 0x05058Eu, 0x05059Eu, 0x0505A8u, 0x0505E4u, 0x05060Eu, 0x05063Cu }
    };
    static const body_turret_t bt_100 = {
        0x100u, 0x104u, 0x106u, 0x108u, 0xFFFFFFC8u, 0x0048u, 5u, 5u, 0x000C494Cu,
        0xFFFFAC00u, 0x00006C00u, 0x1000u, 2u, 0x40020002u, 0x00052478u, 1u, 0x42u, 0u,
        0x05064Cu, 0x050680u, 0x0506A8u, 0x0506B8u, 0x0506C2u, 0x0506FEu, 0x050728u, 0x05074Cu
    };
    static const body_turret_t bt_110 = {
        0x110u, 0x114u, 0x116u, 0x118u, 0x00000038u, 0x0048u, 5u, 5u, 0x000C494Cu,
        0x00005400u, 0x00006C00u, 0x1000u, 2u, 0x40020002u, 0x00052478u, 1u, 0x42u, 0u,
        0x05075Cu, 0x050790u, 0x0507B8u, 0x0507C8u, 0x0507D2u, 0x05080Eu, 0x050838u, 0x05085Cu
    };
    static const body_turret_t bt_120 = {
        0x120u, 0x124u, 0x126u, 0x128u, 0xFFFFFFE8u, 0x0190u, 2u, 8u, 0x000C4952u,
        0xFFFFDC00u, 0x00025800u, 0x1000u, 2u, 0x40010002u, 0x000524BAu, 1u, 0x42u, 0u,
        0x05086Cu, 0x0508A2u, 0x0508CCu, 0x0508DCu, 0x0508E6u, 0x050922u, 0x05094Cu, 0x050972u
    };
    static const body_turret_t bt_130 = {
        0x130u, 0x134u, 0x136u, 0x138u, 0x00000018u, 0x0190u, 2u, 8u, 0x000C4958u,
        0x00002A00u, 0x00025800u, 0x1000u, 2u, 0x40010002u, 0x000524BAu, 1u, 0x42u, 0u,
        0x050982u, 0x0509B8u, 0x0509E2u, 0x0509F2u, 0x0509FCu, 0x050A38u, 0x050A62u, 0x050A88u
    };
    static const body_turret_t bt_158 = {
        0x158u, 0x15Cu, 0x15Eu, 0x144u, 0xFFFFFFE8u, 0x0150u, 2u, 2u, 0x000C495Eu,
        0xFFFFDC00u, 0x0001F800u, 0x0800u, 1u, 0x40000002u, 0x00052548u, 3u, 0x42u, 0u,
        0x050A98u, 0x050ACEu, 0x050AF8u, 0x050B08u, 0x050B12u, 0x050B4Eu, 0x050B78u, 0x050B9Eu
    };
    static const body_turret_t bt_178 = {
        0x178u, 0x17Cu, 0x17Eu, 0x164u, 0x00000018u, 0x0150u, 2u, 2u, 0x000C4964u,
        0x00002400u, 0x0001F800u, 0x0800u, 1u, 0x40000002u, 0x00052548u, 3u, 0x42u, 0u,
        0x050BAEu, 0x050BE4u, 0x050C0Eu, 0x050C1Eu, 0x050C28u, 0x050C64u, 0x050C8Eu, 0x050CB4u
    };
    static const body_turret_t bt_180 = {
        0x180u, 0x184u, 0x186u, 0x188u, 0x00000000u, 0x0150u, 2u, 8u, 0x000C496Au,
        0x00000000u, 0x0001F800u, 0x2000u, 2u, 0x40010002u, 0x0005258Au, 1u, 0x5Au, 0u,
        0x050CD0u, 0x050D06u, 0x050D40u, 0x050D50u, 0x050D5Au, 0x050D92u, 0x050DBCu, 0x050DE2u
    };
    static const body_turret_t bt_190 = {
        0x190u, 0x194u, 0x196u, 0x198u, 0x00000000u, 0x00E8u, 5u, 5u, 0x000C4970u,
        0x00000000u, 0x00015C00u, 0x1000u, 2u, 0x40020002u, 0x00052478u, 1u, 0x5Au, 0x197u,
        0x050DF2u, 0x050E28u, 0x050E50u, 0x050E60u, 0x050E6Au, 0x050EA6u, 0x050ED0u, 0x050EF6u
    };
    static const body_turret_t bt_1B0 = {
        0x1B0u, 0x1B4u, 0x1B6u, 0x1B8u, 0x00000000u, 0x0090u, 2u, 8u, 0x000C4982u,
        0x00000000u, 0x0000D800u, 0x2000u, 2u, 0x40010002u, 0x0005258Au, 1u, 0x5Au, 0u,
        0x050FAEu, 0x0510E4u, 0x05111Eu, 0x05112Eu, 0x051138u, 0x051170u, 0x05119Au, 0x0511C0u
    };
    static const wing_part_t wp_l[4] = {
        { 0x1D5u, 0u, 0x214u, 0x210u, 0x216u, 0x1D6u, 0xFFFFFFD8u, 0x0088u, 0u, 0xFFFFBE00u, 0x0000CC00u,
          0x0511FAu, 0x051236u, 0x05125Eu, 0x051272u, 0x051296u },
        { 0x1D5u, 1u, 0x224u, 0x220u, 0x226u, 0x1D6u, 0xFFFFFFD8u, 0x0098u, 0u, 0xFFFFBE00u, 0x0000E400u,
          0x0512DAu, 0x051316u, 0x05133Eu, 0x051352u, 0x051376u },
        { 0x1D5u, 2u, 0x234u, 0x230u, 0x236u, 0x1D6u, 0xFFFFFFD8u, 0x00A8u, 0u, 0xFFFFBE00u, 0x0000FC00u,
          0x0513BCu, 0x0513F8u, 0x051420u, 0x051434u, 0x051458u },
        { 0x1D5u, 3u, 0x244u, 0x240u, 0x246u, 0x1D6u, 0xFFFFFFD8u, 0x00B8u, 0u, 0xFFFFBE00u, 0x00011400u,
          0x05149Eu, 0x0514DAu, 0x051502u, 0x051516u, 0x05153Au }
    };
    static const wing_part_t wp_r[4] = {
        { 0x1F5u, 0u, 0x254u, 0x250u, 0x256u, 0x1F6u, 0x00000028u, 0x0088u, 3u, 0x00004200u, 0x0000CC00u,
          0x0516C4u, 0x051702u, 0x05172Au, 0x05173Eu, 0x051762u },
        { 0x1F5u, 1u, 0x264u, 0x260u, 0x266u, 0x1F6u, 0x00000028u, 0x0098u, 3u, 0x00004200u, 0x0000E400u,
          0x0517A6u, 0x0517E4u, 0x05180Cu, 0x051820u, 0x051844u },
        { 0x1F5u, 2u, 0x274u, 0x270u, 0x276u, 0x1F6u, 0x00000028u, 0x00A8u, 3u, 0x00004200u, 0x0000FC00u,
          0x05188Au, 0x0518C8u, 0x0518F0u, 0x051904u, 0x051928u },
        { 0x1F5u, 3u, 0x284u, 0x280u, 0x286u, 0x1F6u, 0x00000028u, 0x00B8u, 3u, 0x00004200u, 0x00011400u,
          0x05196Eu, 0x0519ACu, 0x0519D4u, 0x0519E8u, 0x051A0Cu }
    };
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t fn;

    /* 0x050120  move.l $8(a4), -$451c(a5) ; 0x050126  move.l $c(a4), -$4518(a5) */
    wr32(m, a5 - 0x451Cu, rd32(m, a4 + 0x08u));
    wr32(m, a5 - 0x4518u, rd32(m, a4 + 0x0Cu));

    /* 0x05012C  jmp ([$98, a4]) */
    for (int i = 0; i < 4; i++) {
        fn = rd32(m, a4 + ft[i].state_off);
        if (fn == ft[i].next_pc) {
            continue;
        } else if (fn == ft[i].smoke_fn) {
            return -1; /* (no capture reaches it yet, not counted) */
        } else {
            if (run_front_turret(m, r, &ft[i]) < 0)
                return -1;
        }
    }

    /* 0x05063C  jmp ([$100, a4]) -> 0x05074C */
    fn = rd32(m, a4 + 0x100u);
    if (fn == 0x00050642u) {
        if (run_body_turret(m, r, &bt_100, 0) < 0) return -1;
    } else if (fn != 0x0005074Cu) {
        return -1;
    }

    /* 0x05074C  jmp ([$110, a4]) -> 0x050752 */
    fn = rd32(m, a4 + 0x110u);
    if (fn == 0x00050752u) {
        if (run_body_turret(m, r, &bt_110, 0) < 0) return -1;
    } else if (fn != 0x0005085Cu) {
        return -1;
    }

    /* 0x05085C  jmp ([$120, a4]) -> 0x050862 */
    fn = rd32(m, a4 + 0x120u);
    if (fn == 0x00050862u) {
        if (run_body_turret(m, r, &bt_120, 0) < 0) return -1;
    } else if (fn != 0x00050972u) {
        return -1;
    }

    /* 0x050972  jmp ([$130, a4]) -> 0x050978 */
    fn = rd32(m, a4 + 0x130u);
    if (fn == 0x00050978u) {
        if (run_body_turret(m, r, &bt_130, 0) < 0) return -1;
    } else if (fn != 0x00050A88u) {
        return -1;
    }

    /* 0x050A88  jmp ([$158, a4]) -> 0x050A8E */
    fn = rd32(m, a4 + 0x158u);
    if (fn == 0x00050A8Eu) {
        /* 0x050A8E..050B9E */
        if (run_body_turret(m, r, &bt_158, 0) < 0) return -1;
    } else if (fn != 0x00050B9Eu) {
        return -1;
    }

    /* 0x050B9E  jmp ([$178, a4]) -> 0x050BA4 */
    fn = rd32(m, a4 + 0x178u);
    if (fn == 0x00050BA4u) {
        /* 0x050BA4..050CB4 */
        if (run_body_turret(m, r, &bt_178, 0) < 0) return -1;
    } else if (fn != 0x00050CB4u) {
        return -1;
    }

    /* 0x050CB4  jmp ([$180, a4]) -> 0x050CBA */
    fn = rd32(m, a4 + 0x180u);
    if (fn == 0x00050CBAu) {
        int active = (rd8(m, a4 + 0x9Fu) != 0u && rd8(m, a4 + 0xBFu) != 0u);
        if (run_body_turret(m, r, &bt_180, !active) < 0) return -1;
    } else if (fn != 0x00050DE2u) {
        return -1;
    }

    /* 0x050DE2  jmp ([$190, a4]) -> 0x050DE8 */
    fn = rd32(m, a4 + 0x190u);
    if (fn == 0x00050DE8u) {
        if (run_body_turret(m, r, &bt_190, 0) < 0) return -1;
    } else if (fn != 0x00050EF6u) {
        return -1;
    }

    /* 0x050EF6  jmp ([$1a0, a4]) -> 0x050EFC */
    fn = rd32(m, a4 + 0x1A0u);
    if (fn == 0x00050EFCu) {
        int active = (rd8(m, a4 + 0x197u) != 0u);
        if (active) {
            r->a[0] = a4 + 0x1A8u;
            push_long(m, r, 0x050F0Cu);
            if (Gl_0307F8(m, r) < 0) return -1;
            if ((uint16_t)r->d[1] == 0u) {
                wr8(m, a4 + 0x1A6u, 0u);
            } else {
                uint16_t d0w = (uint16_t)r->d[1] & 0x3FFFu;
                uint16_t hp = (uint16_t)(rd16(m, a4 + 0x1A4u) - d0w);
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a4 + 0x1A4u, hp);
                if ((hp & 0x8000u) != 0u)
                    return -1;
                wr8(m, a4 + 0x1A6u, (uint8_t)~rd8(m, a4 + 0x1A6u));
            }
        }
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        if (rd8(m, a4 + 0x1A6u) != 0u) r->d[3] = 0x5Au;
        r->d[0] = 0u; r->d[1] = 0xE8u; r->a[0] = 0x000C497Cu;
        push_long(m, r, 0x050F42u);
        if (Gl_02A254(m, r) < 0) return -1;

        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        r->d[0] = 0u; r->d[1] = 0xE8u; r->a[0] = 0x000C4976u;
        push_long(m, r, 0x050F58u);
        if (Gl_02A254(m, r) < 0) return -1;

        if (rd8(m, a4 + 0x197u) != 0u) {
            r->d[2] = rd32(m, a4 + 0x1A4u);
            r->d[2] = set_word(r->d[2], 5u);
            r->d[3] = set_word(r->d[3], 5u);
            r->d[4] = 0u;
            r->d[5] = rd32(m, a4 + 0x08u);
            r->d[6] = rd32(m, a4 + 0x0Cu) + 0x15C00u;
            r->d[7] = rd32(m, a4 + 0x10u);
            r->a[0] = a4 + 0x1A8u;
            push_long(m, r, 0x050F88u);
            if (Gl_030446(m, r) < 0) return -1;
        }
    } else if (fn != 0x00051092u) {
        return -1;
    }

    /* 0x051092  jmp ([$1b0, a4]) -> 0x051098 */
    fn = rd32(m, a4 + 0x1B0u);
    if (fn == 0x00051098u) {
        int active = (rd8(m, a4 + 0xDFu) != 0u && rd8(m, a4 + 0xFFu) != 0u);
        if (run_body_turret(m, r, &bt_1B0, !active) < 0) return -1;
    } else if (fn != 0x000511C0u) {
        return -1;
    }

    /* 0x0511C0  jmp ([$1d8, a4]) -> 0x0511C6 */
    fn = rd32(m, a4 + 0x1D8u);
    if (fn == 0x000511C6u) {
        if ((rd8(m, a4 + 0x62u) & 1u) != 0u)
            return -1; /* 0x0511CE (no capture reaches it yet, not counted) */
        for (int i = 0; i < 4; i++) {
            if (run_wing_part(m, r, &wp_l[i]) < 0)
                return -1;
        }
        /* 0x051564..05168A */
        if (rd8(m, a4 + 0x1D5u) == 0x0Fu)
            return -1;
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        if (rd8(m, a4 + 0x1DEu) != 0u)
            r->d[3] = 0x5Au;
        r->d[0] = 0xFFFFFFD0u;
        r->d[1] = 0x00A0u;
        r->d[5] = 0u;
        r->a[0] = 0x000C4988u;
        push_long(m, r, 0x0515AEu);
        if (Gl_02A2D4(m, r) < 0) return -1;
        if (rd8(m, a4 + 0x1D5u) == 0x0Fu)
            return -1;
    } else if (fn != 0x0005168Au) {
        return -1;
    }

    /* 0x05168A  jmp ([$1f8, a4]) -> 0x051690 */
    fn = rd32(m, a4 + 0x1F8u);
    if (fn == 0x00051690u) {
        if ((rd8(m, a4 + 0x62u) & 2u) != 0u)
            return -1; /* 0x051698 (no capture reaches it yet, not counted) */
        for (int i = 0; i < 4; i++) {
            if (run_wing_part(m, r, &wp_r[i]) < 0)
                return -1;
        }
        /* 0x051A36..051B5C */
        if (rd8(m, a4 + 0x1F5u) == 0x0Fu)
            return -1;
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        if (rd8(m, a4 + 0x1FEu) != 0u)
            r->d[3] = 0x5Au;
        r->d[0] = 0x00000030u;
        r->d[1] = 0x00A0u;
        r->d[5] = 1u;
        r->a[0] = 0x000C4988u;
        push_long(m, r, 0x051A80u);
        if (Gl_02A2D4(m, r) < 0) return -1;
        if (rd8(m, a4 + 0x1F5u) == 0x0Fu)
            return -1;
    } else if (fn != 0x00051B5Cu) {
        return -1;
    }

    /* 0x051B5C  jmp ([$200, a4]) -> 0x051B62 */
    fn = rd32(m, a4 + 0x200u);
    if (fn == 0x00051B62u) {
        r->a[0] = a4 + 0x208u;
        push_long(m, r, 0x051B6Cu);
        if (Gl_0307F8(m, r) < 0) return -1;
        if ((uint16_t)r->d[1] == 0u) {
            wr8(m, a4 + 0x206u, 0u);
        } else {
            uint16_t d0w = (uint16_t)r->d[1] & 0x3FFFu;
            uint16_t hp = (uint16_t)(rd16(m, a4 + 0x204u) - d0w);
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a4 + 0x204u, hp);
            if ((hp & 0x8000u) != 0u)
                return -1;
            wr8(m, a4 + 0x206u, (uint8_t)~rd8(m, a4 + 0x206u));
        }
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
        if (rd8(m, a4 + 0x206u) != 0u) r->d[3] = 0x42u;
        r->d[0] = 0u; r->d[1] = 0x20u; r->a[0] = 0x000C49ACu;
        push_long(m, r, 0x051BA0u);
        if (Gl_02A254(m, r) < 0) return -1;

        r->d[2] = rd32(m, a4 + 0x204u);
        r->d[2] = set_word(r->d[2], 5u);
        r->d[3] = set_word(r->d[3], 5u);
        r->d[4] = 0u;
        r->d[5] = rd32(m, a4 + 0x08u);
        r->d[6] = rd32(m, a4 + 0x0Cu) + 0x3000u;
        r->d[7] = rd32(m, a4 + 0x10u);
        r->a[0] = a4 + 0x208u;
        push_long(m, r, 0x051BC8u);
        if (Gl_030446(m, r) < 0) return -1;

        if (rd8(m, a4 + 0x64u) == 0u) {
            r->d[5] = ((int32_t)rd32(m, a4 + 0x1Cu) < 0) ? 1u : 0u;
            r->d[0] = rd32(m, a4 + 0x08u);
            r->d[1] = rd32(m, a4 + 0x0Cu) - 0x0800u;
            r->d[2] = rd32(m, a4 + 0x10u);
            r->d[3] = set_word(r->d[3], 0x0080u);
            r->d[4] = 0u;
            r->a[3] = a4 + 0x2D0u;
            push_long(m, r, 0x051BF6u);
            if (sub_047E32(m, r) < 0) return -1;

            r->d[5] = ((int32_t)rd32(m, a4 + 0x1Cu) < 0) ? 1u : 0u;
            push_word(m, r, (uint16_t)r->d[5]);
            r->d[0] = rd32(m, a4 + 0x08u) - 0x4000u;
            r->d[1] = rd32(m, a4 + 0x0Cu) + 0x2600u;
            r->d[2] = rd32(m, a4 + 0x10u);
            r->d[3] = set_word(r->d[3], 0x0080u);
            r->d[4] = 0x40u;
            r->a[3] = a4 + 0x2E0u;
            push_long(m, r, 0x051CCCu);
            if (sub_047E32(m, r) < 0) return -1;
            r->d[5] = set_word(r->d[5], rd16(m, r->a[7]));
            r->a[7] += 2u;

            r->d[0] = rd32(m, a4 + 0x08u) + 0x4000u;
            r->d[1] = rd32(m, a4 + 0x0Cu) + 0x2600u;
            r->d[2] = rd32(m, a4 + 0x10u);
            r->d[3] = set_word(r->d[3], 0x0080u);
            r->d[4] = 0x40u;
            r->a[3] = a4 + 0x2F0u;
            push_long(m, r, 0x051CF0u);
            if (sub_047E32(m, r) < 0) return -1;
        }
    } else if (fn != 0x00051CF0u) {
        return -1;
    }

    /* 0x051CF0  jmp ([$290, a4]) */
    fn = rd32(m, a4 + 0x290u);
    if (fn == 0x00051CF6u) {
        uint32_t d0;
        if (rd8(m, a4 + 0x63u) != 0u || (int16_t)rd16(m, a4 + 0x6Cu) <= 0x5A) {
            r->a[7] = sp + 4u;
            return 0;
        }
        d0 = ((rd16(m, a4 + 0x1Cu) & 0x8000u) != 0u) ? 0xFFFEC000u : 0xFFFE4000u;
        r->d[0] = d0;
        if ((int32_t)d0 < (int32_t)rd32(m, a4 + 0x0Cu)) {
            r->a[7] = sp + 4u;
            return 0;
        }
        wr32(m, a4 + 0x290u, 0x00051D32u);
        wr32(m, a4 + 0x294u, 0u);
        wr8(m, a4 + 0x299u, 0u);
        goto l51D32;
    } else if (fn == 0x00051D32u) {
l51D32:
        {
            int32_t d0s = (int32_t)(0x00420000u - rd32(m, a4 + 0x294u)) >> 5;
            uint32_t d0 = (uint32_t)d0s;
            if (d0 < 0x0000B000u)
                d0 = 0x0000B000u;
            r->d[0] = d0;
            wr32(m, a4 + 0x294u, rd32(m, a4 + 0x294u) + d0);
            if (rd32(m, a4 + 0x294u) <= 0x00420000u)
                goto l51E9A;
            wr32(m, a4 + 0x290u, 0x00051D72u);
            wr32(m, a4 + 0x294u, 0x00420000u);
            r->d[0] = 0x1Eu;
            wr16(m, a4 + 0x29Au, 0x1Eu);
        }
        goto l51D72;
    } else if (fn == 0x00051D72u) {
l51D72:
        {
            uint16_t w = (uint16_t)(rd16(m, a4 + 0x29Au) - 1u);
            wr16(m, a4 + 0x29Au, w);
            if ((w & 0x8000u) == 0u)
                goto l51E9A;
            wr32(m, a4 + 0x290u, 0x00051D88u);
            wr16(m, a4 + 0x29Au, 0x10u);
        }
        goto l51D88;
    } else if (fn == 0x00051D88u) {
l51D88:
        if ((rd8(m, a4 + 0x299u) & 1u) == 0u) {
            uint16_t w = (uint16_t)(rd16(m, a4 + 0x29Au) - 1u);
            wr16(m, a4 + 0x29Au, w);
            if ((w & 0x8000u) != 0u || ((uint16_t)(r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F0Au), (uint16_t)r->d[0] & 0x0Fu) == 0u)) {
                int32_t dx;
                wr8(m, a4 + 0x299u, rd8(m, a4 + 0x299u) | 1u);
                dx = (int32_t)(int16_t)(0x0026u + rd16(m, a4 + 0x294u)) << 8;
                dx = (dx + dx * 2) >> 1;
                r->d[0] = (uint32_t)dx + rd32(m, a4 + 0x08u);
                r->d[1] = 0x00010200u + rd32(m, a4 + 0x0Cu);
                r->d[2] = rd32(m, a4 + 0x10u) + 0x0100u;
                r->d[3] = 0x29u;
                r->d[4] = 0u;
                push_long(m, r, 0x051DDAu);
                sub_03A3B8(m, r);
            }
        }
        if ((rd8(m, a4 + 0x299u) & 2u) == 0u) {
            if ((rd16(m, a4 + 0x29Au) & 0x8000u) != 0u || ((uint16_t)(r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7F09u), (uint16_t)r->d[0] & 0x0Fu) == 0u)) {
                int32_t dx;
                wr8(m, a4 + 0x299u, rd8(m, a4 + 0x299u) | 2u);
                dx = (int32_t)(int16_t)(0xFFDAu - rd16(m, a4 + 0x294u)) << 8;
                dx = (dx + dx * 2) >> 1;
                r->d[0] = (uint32_t)dx + rd32(m, a4 + 0x08u);
                r->d[1] = 0x00010200u + rd32(m, a4 + 0x0Cu);
                r->d[2] = rd32(m, a4 + 0x10u);
                r->d[3] = 0x29u;
                r->d[4] = 0u;
                push_long(m, r, 0x051E26u);
                sub_03A3B8(m, r);
            }
        }
        if (rd8(m, a4 + 0x299u) == 3u) {
            wr32(m, a4 + 0x290u, 0x00051E38u);
        }
        goto l51E9A;
    } else if (fn == 0x00051E38u) {
        wr32(m, a4 + 0x290u, 0x00051E46u);
        wr16(m, a4 + 0x60u, 0x38u);
        goto l51E46;
    } else if (fn == 0x00051E46u) {
l51E46:
        {
            uint16_t w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);
            wr16(m, a4 + 0x60u, w);
            if ((w & 0x8000u) == 0u)
                goto l51E9A;
            wr32(m, a4 + 0x290u, 0x00051E54u);
        }
        goto l51E54;
    } else if (fn == 0x00051E54u) {
l51E54:
        {
            int32_t d0s = (int32_t)rd32(m, a4 + 0x294u) >> 5;
            uint32_t d0 = (uint32_t)d0s;
            uint32_t rem;
            if (d0 < 0x0000B000u)
                d0 = 0x0000B000u;
            r->d[0] = d0;
            rem = rd32(m, a4 + 0x294u) - d0;
            wr32(m, a4 + 0x294u, rem);
            if ((int32_t)rem >= 0)
                goto l51E9A;
            wr32(m, a4 + 0x290u, 0x00051E86u);
            {
                uint16_t d0w = (uint16_t)(0u - (rd16(m, a5 - 0x5CF0u) * 2u) + 0x64u);
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a4 + 0x60u, d0w);
            }
        }
        goto l51E86;
    } else if (fn == 0x00051E86u) {
l51E86:
        {
            uint16_t w = (uint16_t)(rd16(m, a4 + 0x60u) - 1u);
            wr16(m, a4 + 0x60u, w);
            if ((w & 0x8000u) == 0u) {
                r->a[7] = sp + 4u;
                return 0;
            }
            wr32(m, a4 + 0x290u, 0x00051CF6u);
            r->a[7] = sp + 4u;
            return 0;
        }
    } else {
        return -1;
    }

l51E9A:
    if (rd8(m, a4 + 0x64u) != 0u)
        return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(0x10u - rd16(m, a4 + 0x294u)));
    r->d[1] = set_word(r->d[1], 0x00ACu);
    r->d[3] = set_word(r->d[3], 0x009Cu);
    r->a[0] = 0x000C49B2u;
    push_long(m, r, 0x051EBCu);
    if (Gl_02A254(m, r) < 0) return -1;

    r->d[0] = (uint32_t)(int32_t)(int8_t)0xF0;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, a4 + 0x294u)));
    r->d[1] = set_word(r->d[1], 0x00ACu);
    r->d[3] = set_word(r->d[3], 0x009Cu);
    r->a[0] = 0x000C49B8u;
    push_long(m, r, 0x051ED6u);
    if (Gl_02A254(m, r) < 0) return -1;

    if ((rd8(m, a4 + 0x299u) & 1u) == 0u) {
        r->d[0] = 0x26u;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, a4 + 0x294u)));
        r->d[1] = set_word(r->d[1], 0x00ACu);
        r->d[3] = set_word(r->d[3], 0x00A6u);
        r->d[4] = 0x56u;
        r->a[0] = 0x000C1BFAu;
        push_long(m, r, 0x051EFAu);
        if (Gl_02A794(m, r) < 0) return -1;
    }

    if ((rd8(m, a4 + 0x299u) & 2u) == 0u) {
        r->d[0] = (uint32_t)(int32_t)(int8_t)0xDA;
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, a4 + 0x294u)));
        r->d[1] = set_word(r->d[1], 0x00ACu);
        r->d[3] = set_word(r->d[3], 0x00A6u);
        r->d[4] = 0x56u;
        r->a[0] = 0x000C1BFAu;
        return Gl_02A794(m, r);
    }

    r->a[7] = sp + 4u;
    return 0;
}

int Gl_050000(const f3mem_t *m, f3regs_t *r)
{
    /* 0x050000  bra.w $50120 */
    return sub_050120(m, r);
}
