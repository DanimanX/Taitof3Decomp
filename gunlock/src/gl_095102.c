/* ROM 0x095102: allocate one of 12 projectile slots at A4+0xA0, copy position from A4+8, look up angle/velocity via 0x009E5E/0x009E4E, trigger sound 0x1F via 0x0B562A, and clear A4+0x3A. */
#include "gl_auto.h"

/* ROM 0x009E4E: sine/cosine table lookup at 0x009EF6 indexed by low byte of D0, sign-extended to long. */
static int sGl_009E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009EF6u;                          /* 0x009E4E lea.l $9ef6(pc), a0 */
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);       /* 0x009E52 andi.w #$ff, d0 */
    int16_t val = (int16_t)rd16(m, a0 + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0, d0.w * 2), d0 */

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)val;                   /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                      /* 0x009E5C rts */
    return 0;
}

/* ROM 0x009E5E: sine/cosine table lookup at 0x009F76 indexed by low byte of D0, sign-extended to long. */
static int sGl_009E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00009F76u;                          /* 0x009E5E lea.l $9f76(pc), a0 */
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);       /* 0x009E62 andi.w #$ff, d0 */
    int16_t val = (int16_t)rd16(m, a0 + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0, d0.w * 2), d0 */

    r->a[0] = a0;
    r->d[0] = (uint32_t)(int32_t)val;                   /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                      /* 0x009E6C rts */
    return 0;
}

/* ROM 0x0B55EA: copy the staging packet into the sound ring and advance its index. */
static void sGl_0B55EA(const f3mem_t *m, f3regs_t *r, uint32_t return_pc,
                       uint16_t *index, uint16_t header, const uint8_t *payload)
{
    uint32_t staging = r->a[5] + 0x7122u;
    unsigned count = header >> 8;

    wr16(m, staging, header);
    for (unsigned i = 0; i < count - 2u; ++i)
        wr8(m, staging + 2u + i, payload[i]);
    push_long(m, r, return_pc);

    for (unsigned i = 0; i < count; ++i) {              /* 0x0B55EA..0x0B5608 */
        wr8(m, 0x00C00000u + *index, rd8(m, staging + i));
        *index = (uint16_t)((*index + 1u) & 0x03FFu);
    }
    r->a[7] += 4u;                                      /* 0x0B560A rts */
}

/* ROM 0x0B574E: queue a replacement and two setup packets for a sound effect. */
static void sGl_0B574E(const f3mem_t *m, f3regs_t *r, uint16_t *index, uint32_t effect)
{
    uint8_t bank = rd8(m, effect);                      /* 0x0B574E..0x0B5768 */
    uint8_t channel = rd8(m, effect + 2u);
    uint16_t slot_offset = (uint16_t)((bank - 1u) * 8u);
    slot_offset = (slot_offset & 0xFF00u) | (uint8_t)(slot_offset + channel);
    uint32_t slot = r->a[5] + 0x7075u + (uint32_t)(int16_t)slot_offset;
    push_long(m, r, slot);
    uint8_t current = rd8(m, slot);
    uint8_t replacement = rd8(m, effect + 5u);

    if (current != 0u) {                                /* 0x0B576A..0x0B577A */
        const uint8_t payload[] = {bank, channel, current};
        sGl_0B55EA(m, r, 0x000B577Eu, index, 0x058Fu, payload);
    }

    const uint8_t setup[] = {bank, channel, rd8(m, effect + 3u), rd8(m, effect + 4u)};
    sGl_0B55EA(m, r, 0x000B5798u, index, 0x068Du, setup); /* 0x0B577E..0x0B5794 */

    const uint8_t start[] = {bank, channel, replacement, rd8(m, effect + 1u)};
    sGl_0B55EA(m, r, 0x000B57B2u, index, 0x068Eu, start); /* 0x0B5798..0x0B57AE */

    wr8(m, rd32(m, r->a[7]), replacement);              /* 0x0B57B2..0x0B57B8 */
    r->a[7] += 8u;                                      /* pop slot + rts */
}

/* ROM 0x0B562A: conditional sound command dispatch. */
static int sGl_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t entry_sp = r->a[7];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) >= 0 &&
        (rd8(m, a5 - 0x5D50u) == 0u || rd8(m, a5 - 0x5CF7u) == 0u)) { /* 0x0B562A..0x0B563C */
        r->a[7] += 4u;
        return 0;
    }
    if ((int8_t)rd8(m, a5 - 0x7F5Cu) < 0) {             /* 0x0B563E..0x0B5642 */
        r->a[7] += 4u;
        return 0;
    }

    for (int i = 2; i >= 0; --i)                        /* 0x0B5644 movem.l d0-d2/a0-a2, -(a7) */
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);

    int16_t command = (int16_t)rd16(m, entry_sp + 4u);  /* 0x0B564E move.w $1c(a7), d0 */
    if (rd8(m, a5 + 0x70A0u) == 0u && command >= 0 &&
        command <= (int16_t)rd16(m, 0x000B5EB4u)) {     /* 0x0B5648..0x0B565C */
        uint16_t index = rd16(m, 0x00C00480u) >> 1;     /* 0x0B565E..0x0B5668 */
        uint32_t table = rd32(m, a5 + 0x709Cu);         /* 0x0B566A */
        uint32_t descriptor = rd32(m, table + (uint32_t)command * 4u); /* 0x0B566E */
        uint8_t kind = rd8(m, descriptor);              /* 0x0B5674 */
        if (kind != 2u)
            return -1;
        push_long(m, r, 0x000B5682u);                   /* 0x0B567E */
        sGl_0B574E(m, r, &index, descriptor + 1u);
        wr16(m, 0x00C00480u, (uint16_t)(index * 2u));   /* 0x0B5682..0x0B5684 */
    }

    r->a[7] = entry_sp + 4u;                            /* 0x0B5688..0x0B568C */
    return 0;
}

int Gl_095102(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = a4 + 0xA0u;                           /* 0x095102 lea.l $a0(a4), a1 */
    uint16_t cnt = 0x0Bu;                               /* 0x095106 move.w #$b, d0 */
    uint32_t d0, d1, d2;
    uint8_t ang;
    int32_t vel;

    for (;;) {
        if (rd16(m, a1) == 0u) {                        /* 0x09510A tst.w (a1) ; 0x09510C beq.b $95118 */
            break;
        }
        a1 += 0x1Eu;                                    /* 0x09510E lea.l $1e(a1), a1 */
        cnt = (uint16_t)(cnt - 1u);                     /* 0x095112 dbra d0, $9510a */
        if (cnt == 0xFFFFu) {                           /* 0x095116 (no capture reaches it yet, not counted) */
            r->a[1] = a1;
            r->d[0] = set_word(r->d[0], cnt);
            r->a[7] += 4u;
            return 0;
        }
    }

    wr16(m, a1, 1u);                                    /* 0x095118 move.w #$1, (a1) */
    d0 = rd32(m, a4 + 0x08u);                           /* 0x09511C movem.l $8(a4), d0-d2 */
    d1 = rd32(m, a4 + 0x0Cu);
    d2 = rd32(m, a4 + 0x10u);
    wr32(m, a1 + 0x04u, d0);                            /* 0x095122 movem.l d0-d2, $4(a1) */
    wr32(m, a1 + 0x08u, d1);
    wr32(m, a1 + 0x0Cu, d2);
    r->d[2] = d2;

    d0 = (uint32_t)rd8(m, a4 + 0x41u);                  /* 0x095128..0x09512A */
    ang = rd8(m, 0x00095174u + (uint32_t)(int16_t)d0);  /* 0x09512E move.b $95174(pc, d0.w), d0 */
    d0 = (d0 & 0xFFFFFF00u) | ang;
    wr8(m, a1 + 2u, ang);                               /* 0x095132 move.b d0, $2(a1) */
    wr8(m, a1 + 3u, ang);                               /* 0x095136 move.b d0, $3(a1) */
    d1 = (d1 & 0xFFFFFF00u) | ang;                      /* 0x09513A move.b d0, d1 */

    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x00095142u);                       /* 0x09513C jsr $9e5e.l */
    sGl_009E5E(m, r);
    vel = (int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)rd16(m, a4 + 0x80u); /* 0x095142 muls.w $80(a4), d0 */
    vel >>= 8;                                          /* 0x095146 asr.l #$8, d0 */
    vel >>= 6;                                          /* 0x095148 asr.l #$6, d0 */
    wr32(m, a1 + 0x10u, (uint32_t)vel);                 /* 0x09514A move.l d0, $10(a1) */

    r->d[0] = ((uint32_t)vel & 0xFFFFFF00u) | (uint8_t)r->d[1]; /* 0x09514E move.b d1, d0 */
    push_long(m, r, 0x00095156u);                       /* 0x095150 jsr $9e4e.l */
    sGl_009E4E(m, r);
    vel = (int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)rd16(m, a4 + 0x80u); /* 0x095156 muls.w $80(a4), d0 */
    vel >>= 8;                                          /* 0x09515A asr.l #$8, d0 */
    vel >>= 6;                                          /* 0x09515C asr.l #$6, d0 */
    r->d[0] = (uint32_t)vel;
    wr32(m, a1 + 0x14u, (uint32_t)vel);                 /* 0x09515E move.l d0, $14(a1) */

    push_word(m, r, 0x001Fu);                           /* 0x095162 move.w #$1f, -(a7) */
    push_long(m, r, 0x0009516Cu);                       /* 0x095166 jsr $b562a.l */
    if (sGl_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                      /* 0x09516C addq.l #$2, a7 */

    wr16(m, a4 + 0x3Au, 0u);                            /* 0x09516E clr.w $3a(a4) */
    r->a[7] += 4u;                                      /* 0x095172 rts */
    return 0;
}
