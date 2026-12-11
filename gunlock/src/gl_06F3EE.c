/* ROM 0x06F3EE: boss state 13 (arm attack init/tick): activates part $136 slot
 * via 0x073930 if >=0, sets state=0x06F412 and timer $60=0x3C, decrements $60,
 * and enters the shared boss tick 0x071E2A (including 0x072968 and slot 0x073B48). */
#include "gl_auto.h"

/* ROM 0x0307F4: accumulate player-shot/hitbox overlap flags into D1.w. */
static void s0307F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = a4 + 0x003Cu;
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0];
    uint16_t d1w = 0u;
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];

    r->a[0] = a0;
    d3 = (d3 & 0xFFFFFF00u) | rd8(m, a0);
    if ((d3 & 0xFFu) != 0u) {
        a1 = a5 + 0x4648u;
        d0 = 0u;
        d2 = 8u;
        do {
            if (((d3 >> (d0 & 31u)) & 1u) != 0u && rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                uint16_t tmp = (uint16_t)((d1w & 0x3FFFu) + 0x10u);
                if (tmp > 0x3FFFu) tmp = 0x3FFFu;
                d1w |= rd16(m, a1);
                d1w &= 0xC000u;
                d1w = (uint16_t)(d1w + tmp);
            }
            a1 += 0x01C0u;
            d0 = set_word(d0, (uint16_t)d0 + 1u);
        } while ((uint16_t)d0 < (uint16_t)d2);
    }

    d3 = (d3 & 0xFFFFFF00u) | rd8(m, a0 + 2u);
    if ((d3 & 0xFFu) != 0u) {
        a1 = a5 + 0x5448u;
        d0 = 0u;
        d2 = 8u;
        do {
            if (((d3 >> (d0 & 31u)) & 1u) != 0u && rd16(m, a1) != 0u && rd8(m, a5 - 0x34EEu) != 0u) {
                uint16_t tmp = (uint16_t)((d1w & 0x3FFFu) + 0x10u);
                if (tmp > 0x3FFFu) tmp = 0x3FFFu;
                d1w |= rd16(m, a1);
                d1w &= 0xC000u;
                d1w = (uint16_t)(d1w + tmp);
            }
            a1 += 0x01C0u;
            d0 = set_word(d0, (uint16_t)d0 + 1u);
        } while ((uint16_t)d0 < (uint16_t)d2);
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[7] += 4u;
}

/* ROM 0x03A8EA: pick nearest player pointer into A1. */
static int s03A8EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint8_t d4b;

    r->d[0] = rd32(m, a4 + 0x0008u);
    r->d[1] = rd32(m, a4 + 0x000Cu);
    d4b = rd8(m, a5 - 0x34EEu);
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4b;
    if (d4b == 0u || (d4b & 2u) == 0u) {
        r->a[1] = a5 - 0x34ECu;
        r->a[7] += 4u;
        return 0;
    }
    if ((d4b & 1u) == 0u) {
        r->a[1] = a5 - 0x33ECu;
        r->a[7] += 4u;
        return 0;
    }
    /* 0x03A902 (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x03A606: allocate a 0x80-byte projectile/effect slot in 0x41C608..0x41DE07. */
static void s03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_d7 = r->d[7];
    uint32_t a1 = 0u;
    uint16_t d7w = 0x002Fu;
    int found = 0;

    push_long(m, r, saved_d7);                          /* 0x03A606 move.l d7,-(a7) */
    uint8_t tog = (uint8_t)~rd8(m, a5 + 0x620Du);       /* 0x03A608 not.b $620d(a5) */
    wr8(m, a5 + 0x620Du, tog);
    if ((int8_t)tog >= 0) {
        a1 = 0x0041C608u;
        do {
            if (rd16(m, a1) == 0u) { found = 1; break; }
            a1 += 0x0080u;
        } while (d7w-- != 0u);
    } else {
        a1 = 0x0041DE08u;
        do {
            a1 -= 0x0080u;
            if (rd16(m, a1) == 0u) { found = 1; break; }
        } while (d7w-- != 0u);
    }

    if (!found) {
        r->d[7] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[1] = 0u;
        r->a[7] += 4u;
        return;
    }

    uint16_t d3w = (uint16_t)r->d[3];
    wr16(m, a1, d3w);                                   /* 0x03A64A move.w d3,(a1) */
    wr32(m, a1 + 4u, rd32(m, 0x000394B4u + (uint32_t)(int16_t)d3w * 4u)); /* 0x03A64C */
    wr32(m, a1 + 8u, r->d[0]);                          /* 0x03A654 movem.l d0-d2,$8(a1) */
    wr32(m, a1 + 12u, r->d[1]);
    wr32(m, a1 + 16u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);                       /* 0x03A65A move.l d4,$40(a1) */
    wr32(m, a1 + 0x3Cu, 0u);                            /* 0x03A65E */
    wr16(m, a1 + 0x34u, 0u);                            /* 0x03A662 */
    wr16(m, a1 + 0x3Au, 0u);                            /* 0x03A666 */
    wr16(m, a1 + 0x24u, 0x07FFu);                       /* 0x03A66A */
    wr16(m, a1 + 0x26u, 0x07FFu);                       /* 0x03A670 */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[1] = a1;
    r->a[7] += 4u;                                      /* 0x03A67A rts */
}

/* ROM 0x0B55EA / 0x0B574E / 0x0B562A: conditional sound queue. */
static void s0B55EA(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                    uint16_t *idx, uint16_t hdr, const uint8_t *pay)
{
    uint32_t stg = r->a[5] + 0x7122u;
    unsigned cnt = hdr >> 8;

    wr16(m, stg, hdr);
    for (unsigned i = 0; i < cnt - 2u; ++i)
        wr8(m, stg + 2u + i, pay[i]);
    push_long(m, r, ret_pc);
    for (unsigned i = 0; i < cnt; ++i) {
        wr8(m, 0xC00000u + *idx, rd8(m, stg + i));
        *idx = (uint16_t)((*idx + 1u) & 0x3FFu);
    }
    r->a[7] += 4u;
}

static void s0B574E(const f3mem_t *m, f3regs_t *r, uint16_t *idx, uint32_t eff)
{
    uint8_t bank = rd8(m, eff);
    uint8_t chan = rd8(m, eff + 2u);
    uint16_t so = (uint16_t)((bank - 1u) * 8u);
    so = (so & 0xFF00u) | (uint8_t)(so + chan);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)so;
    push_long(m, r, slot);
    uint8_t cur = rd8(m, slot);
    uint8_t rep = rd8(m, eff + 5u);
    if (cur != 0u) {
        const uint8_t pay[] = {bank, chan, cur};
        s0B55EA(m, r, 0x0B577Eu, idx, 0x058Fu, pay);
    }
    {
        const uint8_t pay[] = {bank, chan, rd8(m, eff + 3u), rd8(m, eff + 4u)};
        s0B55EA(m, r, 0x0B5798u, idx, 0x068Du, pay);
    }
    {
        const uint8_t pay[] = {bank, chan, rep, rd8(m, eff + 1u)};
        s0B55EA(m, r, 0x0B57B2u, idx, 0x068Eu, pay);
    }
    wr8(m, rd32(m, r->a[7]), rep);
    r->a[7] += 8u;
}

static int s0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {
        r->a[7] += 4u;
        return 0;
    }

    for (int i = 2; i >= 0; --i) push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i) push_long(m, r, r->d[i]);

    int16_t cmd = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && cmd >= 0 && cmd <= (int16_t)rd16(m, 0x0B5EB4u)) {
        uint16_t idx = rd16(m, 0xC00480u) >> 1;
        uint32_t tbl = rd32(m, a5 + 0x709Cu);
        uint32_t desc = rd32(m, tbl + (uint32_t)cmd * 4u);
        if (rd8(m, desc) != 2u) return -1;
        push_long(m, r, 0x0B5682u);
        s0B574E(m, r, &idx, desc + 1u);
        wr16(m, 0xC00480u, (uint16_t)(idx * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

/* ROM 0x073B9E: boss arm slot sub-routine 2 step. */
static int s073B9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];

    {
        int32_t v = (int32_t)rd32(m, a3 + 0x18u) + 0x0E; /* 0x073B9E */
        if (v > 0x1A0) {
            v = 0x1A0;
            wr32(m, a3 + 0x04u, 0x00073BE0u);
        }
        wr32(m, a3 + 0x18u, (uint32_t)v);
    }
    {
        int32_t v = (int32_t)rd32(m, a3 + 0x14u) + 0x0A; /* 0x073BC0 */
        if (v > 0xC0)
            v = 0xC0;
        wr32(m, a3 + 0x14u, (uint32_t)v);
    }
    return Gl_073CBA(m, r);                             /* 0x073BDC bra.w $73cba */
}

/* ROM 0x073B48: boss arm slot sub-routine 2. */
static int s073B48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];

    wr32(m, a3 + 0x04u, 0x00073B9Eu);                  /* 0x073B48 */
    push_word(m, r, 0x0031u);                           /* 0x073B50 */
    push_long(m, r, 0x073B5Au);                         /* 0x073B54 */
    if (s0B562A(m, r) < 0) return -1;
    r->a[7] += 2u;                                      /* 0x073B5A */

    wr32(m, a3 + 0x14u, 0u);                            /* 0x073B5C */
    wr32(m, a3 + 0x18u, 0x00000080u);                   /* 0x073B60 */
    wr32(m, a3 + 0x1Cu, 0u);                            /* 0x073B68 */
    {
        uint16_t w = (uint16_t)(rd16(m, a4 + 0x013Cu) << 8); /* 0x073B6C..0x073B70 */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a3 + 0x02u, w);                         /* 0x073B72 */
    }
    r->d[0] = rd32(m, a4 + 0x0120u);                    /* 0x073B76 */
    r->d[1] = rd32(m, a4 + 0x0124u);
    r->d[2] = rd32(m, a4 + 0x0128u);
    wr32(m, a3 + 0x08u, r->d[0]);                       /* 0x073B7C */
    wr32(m, a3 + 0x0Cu, r->d[1]);
    wr32(m, a3 + 0x10u, r->d[2]);
    r->d[3] = 0x0000000Au;                              /* 0x073B82 */
    r->d[4] = 0xB0000000u;                              /* 0x073B84 */
    push_long(m, r, 0x073B90u);                         /* 0x073B8A */
    s03A606(m, r);
    if (r->a[1] != 0u) {                                /* 0x073B90 beq $73b9e */
        r->d[0] = rd32(m, a4 + 0x0018u);                /* 0x073B92 */
        r->d[1] = rd32(m, a4 + 0x001Cu);
        r->d[2] = rd32(m, a4 + 0x0020u);
        wr32(m, r->a[1] + 0x18u, r->d[0]);              /* 0x073B98 */
        wr32(m, r->a[1] + 0x1Cu, r->d[1]);
        wr32(m, r->a[1] + 0x20u, r->d[2]);
    }
    return s073B9E(m, r);
}

/* ROM 0x073968: walk 8 slots at A4+0x1A0 and invoke occupied ones. */
static int s073968(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x01A0u;
    uint32_t d7 = 7u;
    int any = 0;

    do {
        if (rd16(m, a3) != 0u) {
            any = 1;
            uint32_t target = rd32(m, a3 + 4u);
            r->a[3] = a3;
            r->d[7] = d7;
            if (target == 0x00073B48u) {
                push_long(m, r, 0x073988u);
                if (s073B48(m, r) < 0)
                    return -1;
                a3 = r->a[3];
                d7 = r->d[7];
            } else if (target == 0x00073B9Eu) {
                push_long(m, r, 0x073988u);
                if (s073B9E(m, r) < 0)
                    return -1;
                a3 = r->a[3];
                d7 = r->d[7];
            } else {
                return -1;                              /* (no capture reaches it yet, not counted) */
            }
        }
        a3 += 0x20u;
        d7 = set_word(d7, (uint16_t)d7 - 1u);
    } while ((uint16_t)d7 != 0xFFFFu);

    r->a[3] = a3;
    r->d[7] = d7;
    if (!any)
        r->d[0] = 0u;
    else
        r->d[0] = 0xFFFFFFFFu;
    r->a[7] += 4u;
    return 0;
}

static int s_draw_part(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                       uint32_t a0_val, uint32_t state_off, uint32_t pos_off,
                       uint32_t flash_off, uint32_t xy_off, int has_flash, int z_bias,
                       int use_alt_draw)
{
    uint32_t a4 = r->a[4];
    uint16_t d3w = rd16(m, a4 + 0x0046u);

    if (has_flash) {
        if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
            d3w = 2u;
            wr8(m, a4 + flash_off, 0xFFu);
        } else {
            uint8_t fl = rd8(m, a4 + flash_off);
            if ((int8_t)fl >= 0) {
                fl = (uint8_t)(fl - 1u);
                wr8(m, a4 + flash_off, fl);
                if ((int8_t)fl >= 0) d3w = 2u;
            }
        }
    } else if ((int8_t)rd8(m, a4 + 0x003Au) >= 0) {
        d3w = 2u;
    }

    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a0_val;
    r->d[5] = set_word(r->d[5], rd16(m, a4 + state_off));
    r->d[0] = rd32(m, a4 + pos_off);
    r->d[1] = rd32(m, a4 + pos_off + 4u);
    r->d[2] = rd32(m, a4 + 0x0010u);

    int sub_call;
    if (z_bias < 0) {
        r->d[2] = (uint32_t)((int32_t)r->d[2] + z_bias);
        sub_call = ((int32_t)r->d[2] >= 0);
    } else if (z_bias > 0) {
        sub_call = (r->d[2] != 0u);
        if (sub_call) r->d[2] += (uint32_t)z_bias;
    } else {
        sub_call = (r->d[2] != 0u);
    }

    push_long(m, r, ret_pc);
    if (sub_call) {
        if ((use_alt_draw ? Gl_029AB2(m, r) : Gl_029BD8(m, r)) < 0) return -1;
    } else {
        if ((use_alt_draw ? Gl_02D904(m, r) : Gl_02DB44(m, r)) < 0) return -1;
    }

    if (xy_off != 0u) {
        wr16(m, a4 + xy_off, (uint16_t)r->d[0]);
        wr16(m, a4 + xy_off + 2u, (uint16_t)r->d[1]);
    }
    return 0;
}

static void s073656(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t d0 = (int32_t)rd32(m, a4 + 0x0018u);
    int32_t d1 = (int32_t)rd32(m, a4 + 0x001Cu);
    int32_t d2, d3, d4, d5;

    if (d0 < 0x80) {
        if (d0 > -0x80) d0 = 0;
        else { d0 = -d0; if (d0 >= 0x400) d0 = 0x400; }
    } else {
        d0 = -(d0) * 2;
        if (d0 <= -0x400) d0 = -0x400;
    }
    if (d1 < 0x80) {
        if (d1 > -0x80) d1 = 0;
        else { d1 = -(d1) * 2; if (d1 >= 0x400) d1 = 0x400; }
    } else {
        d1 = -(d1) * 2;
        if (d1 <= -0x400) d1 = -0x400;
    }
    wr32(m, a4 + 0x0090u, (uint32_t)d0);
    wr32(m, a4 + 0x0094u, (uint32_t)d1);

    d0 = (int32_t)rd32(m, a4 + 0x0008u);
    d1 = (int32_t)rd32(m, a4 + 0x000Cu);
    d4 = (int32_t)rd32(m, a4 + 0x0010u);

    const uint32_t src_off[5] = {0x00ACu, 0x00CCu, 0x00ECu, 0x010Cu, 0x012Cu};
    const uint32_t dst_off[5] = {0x00A0u, 0x00C0u, 0x00E0u, 0x0100u, 0x0120u};
    for (unsigned i = 0; i < 5u; ++i) {
        d2 = (int32_t)(int16_t)rd16(m, a4 + src_off[i]) + d0;
        d3 = (int32_t)(int16_t)rd16(m, a4 + src_off[i] + 2u) + d1;
        wr32(m, a4 + dst_off[i], (uint32_t)d2);
        wr32(m, a4 + dst_off[i] + 4u, (uint32_t)d3);
        wr32(m, a4 + dst_off[i] + 8u, (uint32_t)d4);
    }

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0148u) + d0;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x014Au) + d1;
    wr32(m, a4 + 0x0140u, (uint32_t)d2);
    wr32(m, a4 + 0x0144u, (uint32_t)d3);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0158u) + d0;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x015Au) + d1;
    wr32(m, a4 + 0x0150u, (uint32_t)d2);
    wr32(m, a4 + 0x0154u, (uint32_t)d3);

    d4 = (int32_t)rd32(m, a4 + 0x0090u) >> 1;
    d5 = (int32_t)rd32(m, a4 + 0x0094u) >> 1;
    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0178u) + d0 + d4;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x017Au) + d1 + d5;
    wr32(m, a4 + 0x0170u, (uint32_t)d2);
    wr32(m, a4 + 0x0174u, (uint32_t)d3);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0188u) + (int32_t)rd32(m, a4 + 0x0090u) + d0;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x018Au) + (int32_t)rd32(m, a4 + 0x0094u) + d1;
    wr32(m, a4 + 0x0180u, (uint32_t)d2);
    wr32(m, a4 + 0x0184u, (uint32_t)d3);

    d2 = (int32_t)(int16_t)rd16(m, a4 + 0x0198u) + (int32_t)rd32(m, a4 + 0x0090u) + d0;
    d3 = (int32_t)(int16_t)rd16(m, a4 + 0x019Au) + (int32_t)rd32(m, a4 + 0x0094u) + d1;
    wr32(m, a4 + 0x0190u, (uint32_t)d2);
    wr32(m, a4 + 0x0194u, (uint32_t)d3);

    r->d[0] = (uint32_t)d0;
    r->d[1] = (uint32_t)d1;
    r->d[2] = (uint32_t)d2;
    r->d[3] = (uint32_t)d3;
    r->d[4] = (uint32_t)d4;
    r->d[5] = (uint32_t)d5;
    r->a[7] += 4u;
}

/* ROM 0x047E32: animation draw helper supporting both 0x029BD8 and 0x02A04E. */
static int s047E32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t v, idx;

    r->d[2] += 0x00000100u;
    r->a[0] = rd32(m, a3 + 0x04u);
    wr16(m, a3, (uint16_t)(rd16(m, a3) + 1u));
    r->d[6] = set_word(r->d[6], rd16(m, a3));
    v = rd16(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[6] * 2));
    r->d[6] = set_word(r->d[6], v);
    if ((int16_t)v < 0) {
        r->d[6] = 0u;
        wr16(m, a3, 0u);
    }
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    idx = rd16(m, a3 + 0x02u);
    r->d[3] = set_word(r->d[3], idx);
    switch ((int16_t)idx) {
    case 0:
        r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] << 5);
        r->d[5] = set_word(r->d[5], (uint16_t)(((uint16_t)r->d[5] + 4u) & 0xFFu) >> 3);
        break;
    case 1:
        r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] << 4);
        r->d[5] = set_word(r->d[5], (uint16_t)(((uint16_t)r->d[5] + 8u) & 0xFFu) >> 4);
        break;
    case 2:
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 3) - (uint16_t)r->d[3]);
        break;
    case 3:
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
        r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] << 3) - (uint16_t)r->d[3]);
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[5] >> 8) & 0xF0u);
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] & 0x0Fu);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[3] - ((uint16_t)r->d[3] >> 3));
        r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] + (uint16_t)r->d[5]);
        r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);
        break;
    case 4:
        { uint32_t t = r->d[5]; r->d[5] = r->d[6]; r->d[6] = t; }
        r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] * 2u);
        break;
    default:
        return -1;
    }

    r->d[3] = set_word(r->d[3], (uint16_t)r->d[6]);
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] << 2);
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] * 2u);
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] + (uint16_t)r->d[3]);
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);
    r->d[3] = set_word(r->d[3], ((uint16_t)r->d[3] & 0x00C0u) + 0x0012u);
    r->a[0] = rd32(m, a3 + 0x08u) + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[6];
    uint32_t target = rd32(m, a3 + 0x0Cu);
    r->a[3] = target;
    if (target == 0x00029BD8u) return Gl_029BD8(m, r);
    if (target == 0x0002A04Eu) return Gl_02A04E(m, r);
    return -1;
}

/* ROM 0x048FA0: 8-way sine/cosine lookup. */
static void s048FA0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = d1w;
    uint32_t ea, v0, v1;
    uint8_t b;
    int h;

    d1w = (uint16_t)(((d1w << 2) + d2w) << 3);
    d0w = (uint16_t)((uint8_t)((uint8_t)d0w + 4u) & 0x00F8u);
    h = (int)((d0w >> 5) & 7u);
    b = (uint8_t)d0w;
    switch (h) {
    case 0: break;
    case 1: b = (uint8_t)(0x40u - b); break;
    case 2: b = (uint8_t)(b - 0x40u); break;
    case 3: b = (uint8_t)(0x80u - b); break;
    case 4: b = (uint8_t)(b - 0x80u); break;
    case 5: b = (uint8_t)(0xC0u - b); break;
    case 6: b = (uint8_t)(b - 0xC0u); break;
    default: b = (uint8_t)(0u - b); break;
    }
    d0w = (uint16_t)((d0w & 0xFF00u) | b) + d1w;
    ea = 0x049078u + (uint32_t)(int32_t)(int16_t)d0w;
    v0 = rd32(m, ea);
    v1 = rd32(m, ea + 4u);
    switch (h) {
    case 0: r->d[0] = v0; r->d[1] = v1; break;
    case 1: r->d[1] = v0; r->d[0] = v1; break;
    case 2: r->d[1] = v0; r->d[0] = (uint32_t)(-(int32_t)v1); break;
    case 3: r->d[0] = (uint32_t)(-(int32_t)v0); r->d[1] = v1; break;
    case 4: r->d[0] = (uint32_t)(-(int32_t)v0); r->d[1] = (uint32_t)(-(int32_t)v1); break;
    case 5: r->d[1] = (uint32_t)(-(int32_t)v0); r->d[0] = (uint32_t)(-(int32_t)v1); break;
    case 6: r->d[1] = (uint32_t)(-(int32_t)v0); r->d[0] = v1; break;
    default: r->d[0] = v0; r->d[1] = (uint32_t)(-(int32_t)v1); break;
    }
    r->a[0] = ea + 4u;
    r->a[7] += 4u;
}

/* ROM 0x0737D0: draw main sprite and two side copies via s047E32. */
static int s0737D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    if ((rd16(m, a4 + 0x0036u) & 0x8000u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    w = rd16(m, a4 + 0x016Eu);
    r->d[0] = set_word(r->d[0], w);
    r->d[0] = rd8(m, 0x0737C6u + (uint32_t)(int32_t)(int16_t)w);
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (r->d[0] & 0xFFu);
    r->d[1] = set_word(r->d[1], 0x0022u);
    push_long(m, r, 0x0737ECu);
    s048FA0(m, r);

    r->d[0] += rd32(m, a4 + 0x0008u);
    r->d[1] += rd32(m, a4 + 0x000Cu);
    r->d[2] = rd32(m, a4 + 0x0010u);
    if (r->d[2] != 0u) r->d[2] += 0x00000200u;
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->a[3] = a4 + 0x02D0u;
    push_long(m, r, 0x07380Eu);
    if (s047E32(m, r) < 0) return -1;
    if (rd8(m, a4 + 0x0070u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    r->d[4] = (uint16_t)(rd8(m, a4 + 0x0044u) + 0x0060u);
    if ((r->d[4] & 0xFFFFu) > 0x00FFu) r->d[4] = 0x00FFu;
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[4]);
    r->d[2] = rd32(m, a4 + 0x0010u);
    if (r->d[2] != 0u) r->d[2] += 0x00000400u;
    r->d[0] = rd32(m, a4 + 0x0180u) - 0x00000E00u;
    r->d[1] = rd32(m, a4 + 0x0184u) - 0x00002000u;
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[5] = 0x00000070u;
    r->a[3] = a4 + 0x02E0u;
    push_long(m, r, 0x073858u);
    if (s047E32(m, r) < 0) return -1;

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[7]);
    r->d[2] = rd32(m, a4 + 0x0010u);
    if (r->d[2] != 0u) r->d[2] += 0x00000400u;
    r->d[0] = rd32(m, a4 + 0x0190u) + 0x00000E00u;
    r->d[1] = rd32(m, a4 + 0x0194u) - 0x00002000u;
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));
    r->d[5] = 0x00000010u;
    r->a[3] = a4 + 0x02F0u;
    return s047E32(m, r);
}

static int s071E2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x071E2Eu);
    s073656(m, r);

    if (rd32(m, a4 + 0x0010u) == 0u)                    /* 0x071E2E tst.l $10(a4) ; bne $72968 */
        return -1;                                      /* (no capture reaches it yet, not counted) */

    /* 0x072968: Z != 0 hit check via 0x0307F4 */
    push_long(m, r, 0x07296Eu);
    s0307F4(m, r);
    if ((uint16_t)r->d[1] != 0u) {
        uint16_t d0w = (uint16_t)(((uint16_t)r->d[1] & 0x3FFFu) >> 4);
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)rd16(m, a4 + 0x00B6u) >= 0) {
            if ((int16_t)rd16(m, a4 + 0x00B6u) > 0x003C) {
                uint16_t hp = (uint16_t)(rd16(m, a4 + 0x00B6u) - d0w);
                if ((int16_t)hp < 0x003C) hp = 0x003Cu;
                wr16(m, a4 + 0x00B6u, hp);
            }
            if ((int8_t)rd8(m, a4 + 0x00B4u) < 0)
                wr8(m, a4 + 0x00B4u, 1u);
        } else {
            if ((int16_t)rd16(m, a4 + 0x0036u) > 0x003C) {
                uint16_t hp = (uint16_t)(rd16(m, a4 + 0x0036u) - d0w);
                if ((int16_t)hp < 0x003C) hp = 0x003Cu;
                wr16(m, a4 + 0x0036u, hp);
            }
            if ((int8_t)rd8(m, a4 + 0x003Au) < 0)
                wr8(m, a4 + 0x003Au, 1u);
        }
    }

    /* 0x0729CE..0729F6 */
    {
        uint16_t t = (uint16_t)(rd16(m, a4 + 0x006Au) + 1u);
        if (t > 0x7FFFu) t = 0x7FFFu;
        wr16(m, a4 + 0x006Au, t);
    }
    wr16(m, a4 + 0x0072u, (uint16_t)(rd16(m, a4 + 0x0072u) + 1u));
    push_long(m, r, 0x0729EAu);
    if (s03A8EA(m, r) < 0) return -1;
    wr32(m, a4 + 0x006Cu, r->a[1]);
    if ((int8_t)rd8(m, a4 + 0x003Au) >= 0)
        wr8(m, a4 + 0x003Au, (uint8_t)(rd8(m, a4 + 0x003Au) - 1u));

    if (rd16(m, a4 + 0x011Cu) == 0x000Eu) {
        if ((int16_t)rd16(m, a4 + 0x0116u) >= 0 &&
            s_draw_part(m, r, 0x072A5Au, 0x000C3804u, 0x011Cu, 0x0100u, 0x0114u, 0x0110u, 1, -0x100, 0) < 0) return -1;
        if ((int16_t)rd16(m, a4 + 0x0136u) >= 0 &&
            s_draw_part(m, r, 0x072AB8u, 0x000C37AAu, 0x013Cu, 0x0120u, 0x0134u, 0x0130u, 1, -0x100, 0) < 0) return -1;
    }
    if (rd8(m, a4 + 0x00B5u) != 0u &&
        s_draw_part(m, r, 0x072B0Au, 0x000C385Eu, 0x00BCu, 0x00A0u, 0x00B4u, 0u, 1, 0, 0) < 0) return -1;
    if (rd8(m, a4 + 0x00D5u) != 0u &&
        s_draw_part(m, r, 0x072B5Cu, 0x000C390Cu, 0x00DCu, 0x00C0u, 0x00D4u, 0x00D0u, 1, 0, 0) < 0) return -1;
    if (rd8(m, a4 + 0x00F5u) != 0u &&
        s_draw_part(m, r, 0x072BB4u, 0x000C38A6u, 0x00FCu, 0x00E0u, 0x00F4u, 0x00F0u, 1, 0, 0) < 0) return -1;
    if (rd16(m, a4 + 0x011Cu) != 0x000Eu) {
        if ((int16_t)rd16(m, a4 + 0x0116u) >= 0 &&
            s_draw_part(m, r, 0x072C1Cu, 0x000C3804u, 0x011Cu, 0x0100u, 0x0114u, 0x0110u, 1, -0x100, 0) < 0) return -1;
        if ((int16_t)rd16(m, a4 + 0x0136u) >= 0 &&
            s_draw_part(m, r, 0x072C7Au, 0x000C37AAu, 0x013Cu, 0x0120u, 0x0134u, 0x0130u, 1, -0x100, 0) < 0) return -1;
    }
    if (rd8(m, a4 + 0x014Cu) != 0u &&
        s_draw_part(m, r, 0x072CBCu, 0x000C39DEu, 0x014Eu, 0x0140u, 0u, 0u, 0, 0x100, 0) < 0) return -1;
    if (rd8(m, a4 + 0x015Cu) != 0u &&
        s_draw_part(m, r, 0x072CF8u, 0x000C3972u, 0x015Eu, 0x0150u, 0u, 0u, 0, 0x100, 0) < 0) return -1;
    if (rd8(m, a4 + 0x016Cu) != 0u) {
        if (s_draw_part(m, r, 0x072D4Au, 0x000C3A4Au, 0x016Eu, 0x0008u, 0u, 0x0024u, 0, 0x200, 0) < 0) return -1;
        wr8(m, a4 + 0x0044u, rd32(m, a4 + 0x0010u) == 0u ? 0u : (uint8_t)r->d[4]);
    }
    if (rd8(m, a4 + 0x017Cu) != 0u &&
        s_draw_part(m, r, 0x072D86u, 0x000C3A80u, 0x017Eu, 0x0170u, 0u, 0u, 0, 0x300, 0) < 0) return -1;
    if (rd8(m, a4 + 0x018Cu) != 0u &&
        s_draw_part(m, r, 0x072DC2u, 0x000C3A86u, 0x018Eu, 0x0180u, 0u, 0u, 0, 0x400, 1) < 0) return -1;
    if (rd8(m, a4 + 0x019Cu) != 0u &&
        s_draw_part(m, r, 0x072DFEu, 0x000C3A8Cu, 0x019Eu, 0x0190u, 0u, 0u, 0, 0x400, 1) < 0) return -1;

    push_long(m, r, 0x072E02u);
    if (s0737D0(m, r) < 0) return -1;
    push_long(m, r, 0x072E06u);
    if (s073968(m, r) < 0) return -1;
    if (rd16(m, a4 + 0x0064u) != 0u && (int16_t)rd16(m, a4 + 0x0036u) >= 0) {
        if (rd32(m, a4 + 0x0010u) == 0u) {
            push_long(m, r, 0x072E20u);
            if (Gl_030738(m, r) < 0) return -1;
        } else {
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x0044u);
            r->d[2] = 5u;
            push_long(m, r, 0x072E2Eu);
            if (Gl_03058A(m, r) < 0) return -1;
        }
    }
    r->a[7] += 4u;
    return 0;
}

int Gl_06F3EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x0136u) >= 0) {          /* 0x06F3EE tst.w $136(a4) ; bmi $6f400 */
        wr16(m, a4 + 0x0136u, 0xFFFFu);                 /* 0x06F3F4 */
        r->d[0] = 2u;                                   /* 0x06F3FA moveq #$2,d0 */
        push_long(m, r, 0x06F400u);                     /* 0x06F3FC jsr $73930(pc) */
        if (Gl_073930(m, r) < 0)
            return -1;
    }

    wr32(m, a4 + 0x0004u, 0x0006F412u);                /* 0x06F400 */
    wr16(m, a4 + 0x006Au, 0u);                          /* 0x06F408 */
    wr16(m, a4 + 0x0060u, 0x003Cu);                     /* 0x06F40C */

    {
        uint16_t t = (uint16_t)(rd16(m, a4 + 0x0060u) - 1u); /* 0x06F412 subq.w #1,$60(a4) */
        wr16(m, a4 + 0x0060u, t);
        if ((int16_t)t < 0)                             /* 0x06F416 bmi $6f5ea */
            return -1;                                  /* (no capture reaches it yet, not counted) */
    }
    return s071E2A(m, r);                               /* 0x06F41A bra.w $71e2a */
}
