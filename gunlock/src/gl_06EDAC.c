/* ROM 0x06EDAC: initialize boss encounter object at A4 (hitboxes, part HPs/flags,
 * 3 animation descriptors via 0x047DEA, 8-slot subtable clear via 0x07391E, two
 * child spawns via 0x001638, initial part offsets via 0x07356C, state=0x06EEEE,
 * and sound effect 0x2C via 0x0B562A). */
#include "gl_auto.h"

/* ROM 0x047DEA: initialize an animation descriptor at A3 from ROM tables. */
static void s047DEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint32_t rec;

    wr16(m, a3, 0xFFFFu);                               /* 0x047DEA move.w #$ffff,(a3) */
    wr32(m, a3 + 0x0Cu, rd32(m, 0x047ECCu + (uint32_t)(int32_t)(int16_t)d1w * 4u)); /* 0x047DEE */
    rec = rd32(m, 0x047EECu + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x047DF6 */
    wr32(m, a3 + 0x08u, rd32(m, rec));                  /* 0x047DFC move.l (a0)+,$8(a3) */
    wr16(m, a3 + 0x02u, rd16(m, rec + 4u));             /* 0x047E00 move.w (a0)+,$2(a3) */
    r->a[0] = rec + 6u;
    wr32(m, a3 + 0x04u, r->a[0]);                       /* 0x047E04 move.l a0,$4(a3) */
    r->a[7] += 4u;                                      /* 0x047E08 rts */
}

/* ROM 0x07391E: clear the first word of all 8 32-byte slots at A4+0x1A0. */
static void s07391E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[4] + 0x01A0u;                    /* 0x07391E lea.l $1a0(a4),a3 */
    uint32_t d7 = 7u;                                   /* 0x073922 moveq #$7,d7 */

    do {
        wr16(m, a3, 0u);                                /* 0x073924 clr.w (a3) */
        a3 += 0x20u;                                    /* 0x073926 lea.l $20(a3),a3 */
        d7 = set_word(d7, (uint16_t)d7 - 1u);           /* 0x07392A dbra d7,$73924 */
    } while ((uint16_t)d7 != 0xFFFFu);
    r->a[3] = a3;
    r->d[7] = d7;
    r->a[7] += 4u;                                      /* 0x07392E rts */
}

/* ROM 0x07356C: run the packed part-offset command stream at A0. */
static void s07356C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];

    for (;;) {
        uint16_t cmd = rd16(m, a0);                     /* 0x07356C move.w (a0)+,d0 */
        a0 += 2u;
        r->d[0] = set_word(r->d[0], cmd);
        if ((int16_t)cmd < 0) {                         /* 0x07356E bpl.b $73574 */
            r->d[0] = 0u;                               /* 0x073570 moveq #$0,d0 */
            r->a[0] = a0;
            r->a[7] += 4u;                              /* 0x073572 rts */
            return;
        }
        uint16_t d1 = rd16(m, a0);                      /* 0x073574 move.w (a0)+,d1 */
        uint16_t d2 = rd16(m, a0 + 2u);                 /* 0x073576 move.w (a0)+,d2 */
        uint16_t d3 = rd16(m, a0 + 4u);                 /* 0x073578 move.w (a0)+,d3 */
        a0 += 6u;
        r->d[1] = set_word(r->d[1], d1);
        r->d[2] = set_word(r->d[2], d2);
        r->d[3] = set_word(r->d[3], d3);

        switch ((int16_t)cmd) {                         /* 0x07357A jmp ([$7362a,pc,d0.w*4]) */
        case 0:
            if ((int16_t)rd16(m, a4 + 0x00B6u) >= 0)
                wr16(m, a4 + 0x00BCu, d1);
            wr16(m, a4 + 0x00ACu, d2);
            wr16(m, a4 + 0x00AEu, d3);
            break;
        case 1:
            if ((int16_t)rd16(m, a4 + 0x00D6u) < 0)
                d1 = (uint16_t)(d1 + 7u);
            wr16(m, a4 + 0x00DCu, d1);
            wr16(m, a4 + 0x00CCu, d2);
            wr16(m, a4 + 0x00CEu, d3);
            break;
        case 2:
            if ((int16_t)rd16(m, a4 + 0x00F6u) < 0)
                d1 = (uint16_t)(d1 + 7u);
            wr16(m, a4 + 0x00FCu, d1);
            wr16(m, a4 + 0x00ECu, d2);
            wr16(m, a4 + 0x00EEu, d3);
            break;
        case 3:
            if ((int16_t)rd16(m, a4 + 0x0116u) >= 0) {
                wr16(m, a4 + 0x011Cu, d1);
                wr16(m, a4 + 0x010Cu, d2);
                wr16(m, a4 + 0x010Eu, d3);
            }
            break;
        case 4:
            if ((int16_t)rd16(m, a4 + 0x0136u) >= 0) {
                wr16(m, a4 + 0x013Cu, d1);
                wr16(m, a4 + 0x012Cu, d2);
                wr16(m, a4 + 0x012Eu, d3);
            }
            break;
        case 5:
            wr16(m, a4 + 0x014Eu, d1);
            wr16(m, a4 + 0x0148u, d2);
            wr16(m, a4 + 0x014Au, d3);
            break;
        case 6:
            wr16(m, a4 + 0x015Eu, d1);
            wr16(m, a4 + 0x0158u, d2);
            wr16(m, a4 + 0x015Au, d3);
            break;
        case 7:
            wr16(m, a4 + 0x016Eu, d1);
            break;
        case 8:
            wr16(m, a4 + 0x017Eu, d1);
            wr16(m, a4 + 0x0178u, d2);
            wr16(m, a4 + 0x017Au, d3);
            break;
        case 9:
            wr16(m, a4 + 0x018Eu, d1);
            wr16(m, a4 + 0x0188u, d2);
            wr16(m, a4 + 0x018Au, d3);
            break;
        case 10:
            wr16(m, a4 + 0x019Eu, d1);
            wr16(m, a4 + 0x0198u, d2);
            wr16(m, a4 + 0x019Au, d3);
            break;
        default:
            break;
        }
    }
}

/* ROM 0x0B55EA: copy sound packet from A5+0x7122 to DPRAM 0xC00000 ring. */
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

/* ROM 0x0B574E: queue replacement and setup/start packets for sound effect. */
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

/* ROM 0x0B562A: conditional sound command queue. */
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

    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    int16_t cmd = (int16_t)rd16(m, entry_sp + 4u);
    if (rd8(m, a5 + 0x70A0u) == 0u && cmd >= 0 && cmd <= (int16_t)rd16(m, 0x0B5EB4u)) {
        uint16_t idx = rd16(m, 0xC00480u) >> 1;
        uint32_t tbl = rd32(m, a5 + 0x709Cu);
        uint32_t desc = rd32(m, tbl + (uint32_t)cmd * 4u);
        if (rd8(m, desc) != 2u)
            return -1;
        push_long(m, r, 0x0B5682u);
        s0B574E(m, r, &idx, desc + 1u);
        wr16(m, 0xC00480u, (uint16_t)(idx * 2u));
    }

    r->a[7] = entry_sp + 4u;
    return 0;
}

int Gl_06EDAC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x06EDAC..0x06EDD6: part HPs and flag */
    wr16(m, a4 + 0x0046u, 0x0018u);
    wr16(m, a4 + 0x0036u, 0x09F5u);
    wr16(m, a4 + 0x00B6u, 0x04EBu);
    wr16(m, a4 + 0x00D6u, 0x04EBu);
    wr16(m, a4 + 0x00F6u, 0x04EBu);
    wr16(m, a4 + 0x0116u, 0x023Fu);
    wr16(m, a4 + 0x0136u, 0x023Fu);
    wr8(m, a4 + 0x0076u, 0u);

    /* 0x06EDDA..0x06EE1C: fill part timers/flags with 0xFF */
    r->d[0] = 0xFFFFFFFFu;
    wr8(m, a4 + 0x003Au, 0xFFu);
    wr8(m, a4 + 0x00B4u, 0xFFu);
    wr8(m, a4 + 0x00D4u, 0xFFu);
    wr8(m, a4 + 0x00F4u, 0xFFu);
    wr8(m, a4 + 0x0114u, 0xFFu);
    wr8(m, a4 + 0x0134u, 0xFFu);
    wr8(m, a4 + 0x00B5u, 0xFFu);
    wr8(m, a4 + 0x00D5u, 0xFFu);
    wr8(m, a4 + 0x00F5u, 0xFFu);
    wr8(m, a4 + 0x0115u, 0xFFu);
    wr8(m, a4 + 0x0135u, 0xFFu);
    wr8(m, a4 + 0x014Cu, 0xFFu);
    wr8(m, a4 + 0x015Cu, 0xFFu);
    wr8(m, a4 + 0x016Cu, 0xFFu);
    wr8(m, a4 + 0x017Cu, 0xFFu);
    wr8(m, a4 + 0x018Cu, 0xFFu);
    wr8(m, a4 + 0x019Cu, 0xFFu);

    /* 0x06EE20..0x06EE54: clear counters/velocities and set bounding box */
    r->d[0] = 0u;
    wr16(m, a4 + 0x006Au, 0u);
    wr16(m, a4 + 0x0074u, 0u);
    wr16(m, a4 + 0x0072u, 0u);
    wr32(m, a4 + 0x00D8u, 0u);
    wr32(m, a4 + 0x00F8u, 0u);
    wr32(m, a4 + 0x0118u, 0u);
    wr32(m, a4 + 0x0138u, 0u);
    wr32(m, a4 + 0x0090u, 0u);
    wr32(m, a4 + 0x0094u, 0u);
    wr32(m, a4 + 0x0028u, 0x00000E00u);
    wr32(m, a4 + 0x002Cu, 0x00000800u);

    /* 0x06EE56..0x06EE7A: initialize three animation descriptors */
    const uint32_t ret_pcs[3] = {0x06EE64u, 0x06EE72u, 0x06EE80u};
    const uint32_t d1_vals[3] = {6u, 7u, 7u};
    for (unsigned i = 0; i < 3u; ++i) {
        r->d[0] = 2u;
        r->d[1] = d1_vals[i];
        r->a[3] = a4 + 0x02D0u + 0x10u * i;
        push_long(m, r, ret_pcs[i]);
        s047DEA(m, r);
    }

    /* 0x06EE80 jsr $7391e(pc) */
    push_long(m, r, 0x06EE84u);
    s07391E(m, r);

    /* 0x06EE84..0x06EEA6: two calls to 0x001638 */
    push_long(m, r, 0x00074230u);
    push_word(m, r, 1u);
    push_long(m, r, 0x06EE94u);
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;

    push_long(m, r, 0x000742A2u);
    push_word(m, r, 1u);
    push_long(m, r, 0x06EEA6u);
    if (Gl_001638(m, r) < 0)
        return -1;
    r->a[7] += 6u;

    /* 0x06EEA8..0x06EEBC: initial position */
    wr32(m, a4 + 0x0008u, 0u);
    wr32(m, a4 + 0x000Cu, 0x00003000u);
    wr32(m, a4 + 0x0010u, 0x00040000u);

    /* 0x06EEC0..0x06EEC4: initial part offsets via 0x07356C */
    r->a[0] = 0x0006F038u;
    push_long(m, r, 0x06EEC8u);
    s07356C(m, r);

    /* 0x06EEC8..0x06EEEA: set state and queue sound 0x2C */
    wr32(m, a4 + 0x0004u, 0x0006EEEEu);
    wr16(m, a4 + 0x0064u, 0u);
    wr16(m, a4 + 0x0066u, 0u);
    wr8(m, a4 + 0x0070u, 0xFFu);

    push_word(m, r, 0x002Cu);
    push_long(m, r, 0x06EEEAu);
    if (s0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;

    r->a[7] += 4u;                                      /* 0x06EEEC rts */
    return 0;
}
