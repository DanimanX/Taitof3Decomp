/* ROM 0x0AD208: item state 0x11: count down +0x26; on underflow play sound
 * 0x76 via 0x0F44B6 and clear (A4); above 0x258 adjust scroll/shake A5-0x7D60 by
 * +-8 according to +0x27 bit 0; at 0x258 restore A5-0x7D60 = A5+0x6CB0; below
 * 0x258 every 32 frames spawn effect 0x18 via 0x042694 (0x0B2506).
 * Fixed (stack check): each Line-A A014 frame takes its SR (0x2700 plus the CCR at that trap); the third trap follows move.l #$fff00000 and stores SR 0x2708 (N=1). */
#include "bb_auto.h"

static int line_a_a014(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t frame_sr)
{
    uint32_t frame_a6;
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6];

    r->a[7] -= 8u;                                       /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, frame_sr);  /* SR at the trap: S/I7 + the CCR the ROM has there */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                              /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                       /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000014u;                               /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                        /* 0x0EA2D4 jsr 0x0E9B1E */
    if (Bb_0E9B1E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame_a6 - 8u);                    /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[6] = rd32(m, frame_a6);                         /* 0x0EA2E0 unlk a6 */
    r->a[7] = frame_a6 + 12u;                            /* 0x0EA2E2 rte */
    return 0;
}

/* ROM 0x0B035C: allocate and clear an effect in A5-0x60B8 (returns slot in A3, carry on failure). */
static uint32_t h_0B035C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], slot;

    push_long(m, r, a5 - 0x60B8u);                       /* 0x0B035C */
    push_word(m, r, 0x0040u);                            /* 0x0B0360 */
    push_word(m, r, 0x002Bu);                            /* 0x0B0364 */
    push_long(m, r, 0u);                                 /* 0x0B0368 */
    push_long(m, r, 0x000B0374u);                        /* 0x0B036E jsr 0x0174FE */
    Bb_0174FE(m, r);
    slot = rd32(m, r->a[7]);                             /* 0x0B0374 */
    r->a[3] = slot;
    r->a[7] += 12u;                                      /* 0x0B0376 */
    if (slot == 0u) {                                    /* 0x0B037A */
        r->sr |= 1u;                                     /* 0x0B0382 */
    } else {
        wr32(m, slot, 0u);                               /* 0x0B0388 */
        wr8(m, slot, 0x8Cu);                             /* 0x0B038A */
        wr16(m, slot + 4u, 0u);                          /* 0x0B038E */
        wr32(m, slot + 6u, 0u);                          /* 0x0B0392 */
        wr32(m, slot + 0x0Au, 0u);                       /* 0x0B0396 */
        wr8(m, slot + 0x0Eu, 0u);                        /* 0x0B039A */
        wr16(m, slot + 0x10u, 0u);                       /* 0x0B039E */
        wr16(m, slot + 0x12u, 0xFE00u);                  /* 0x0B03A2 */
        wr8(m, slot + 0x26u, 0u);                        /* 0x0B03A8 */
        r->sr &= (uint16_t)~1u;                          /* 0x0B03AC */
    }
    r->a[7] += 4u;                                       /* 0x0B0386/0x0B03B0 rts */
    return slot;
}

/* ROM 0x0B2506: initialize effect group 0x18 with random sprite/X/speed via 0xA014. */
static int h_0B2506(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0], sv_a3 = r->a[3];
    uint32_t effect;

    r->a[7] = sp - 16u;                                  /* 0x0B2506 movem.l d0-d1/a0/a3,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_a0);
    wr32(m, r->a[7] + 12u, sv_a3);
    r->a[0] = rd32(m, r->a[7] + 0x22u);                  /* 0x0B250A */
    push_long(m, r, 0x000B2514u);                        /* 0x0B250E jsr 0x0B035C */
    effect = h_0B035C(m, r);
    if ((r->sr & 1u) == 0u) {                            /* 0x0B2514 bcs */
        uint32_t d0;

        wr8(m, effect + 2u, (uint8_t)(rd8(m, effect + 2u) | 0x40u)); /* 0x0B2518 */
        if (line_a_a014(m, r, 0x000B2522u, 0x2700u) < 0)          /* 0x0B251E dc.w $a014 */
            return -1;
        d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 3u)); /* 0x0B2522 */
        r->d[0] = d0;
        wr16(m, effect + 4u, rd16(m, 0x000B257Cu + (uint32_t)(d0 & 3u) * 2u)); /* 0x0B2526 */
        wr16(m, effect + 0x18u, 0u);                     /* 0x0B252E */
        wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0B2534 */
        wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0B253A */
        wr8(m, effect + 0x22u, 0u);                      /* 0x0B2540 */
        wr16(m, effect + 0x26u, 0u);                     /* 0x0B2546 */
        if (line_a_a014(m, r, 0x000B254Eu, 0x2700u) < 0)          /* 0x0B254A dc.w $a014 */
            return -1;
        d0 = r->d[0] & 0xFFu;                            /* 0x0B254E */
        d0 = set_word(d0, (uint16_t)(d0 + 0x20u));       /* 0x0B2554 */
        d0 = (d0 >> 16) | (d0 << 16);                    /* 0x0B2558 swap d0 */
        r->d[0] = d0;
        wr32(m, effect + 6u, d0);                        /* 0x0B255A */
        wr32(m, effect + 0x0Au, 0xFFF00000u);            /* 0x0B255E */
        if (line_a_a014(m, r, 0x000B256Au, 0x2708u) /* move.l #$fff00000 sets N */ < 0)          /* 0x0B2566 dc.w $a014 */
            return -1;
        d0 = set_word(r->d[0], (uint16_t)(r->d[0] & 3u)); /* 0x0B256A */
        r->d[0] = d0;
        wr32(m, effect + 0x2Cu, rd32(m, 0x000B2584u + (uint32_t)(d0 & 3u) * 4u)); /* 0x0B256E */
    }
    r->d[0] = sv_d0; r->d[1] = sv_d1;                    /* 0x0B2576 movem.l (a7)+ */
    r->a[0] = sv_a0; r->a[3] = sv_a3;
    r->a[7] = sp + 4u;                                   /* 0x0B257A rts */
    return 0;
}

/* ROM 0x042694: dispatch effect descriptor 0x18 with 0 extra words. */
static int h_042694_18(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t cmd = rd16(m, sp + 4u);
    uint32_t desc = 0x000426DEu + (uint32_t)((int32_t)(int16_t)cmd * 8);

    push_movem(m, r, 0x471Fu);                           /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                          /* 0x042698 */
    r->d[0] = set_word(r->d[0], cmd);                    /* 0x04269C */
    r->a[1] = rd32(m, desc);                             /* 0x0426A4 */
    r->a[0] = desc + 4u;
    r->d[1] = rd32(m, sp + 14u);                         /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);                         /* 0x0426AA */
    r->a[2] = sp + 20u;                                  /* 0x0426AE */
    r->d[4] = set_word(r->d[4], 18u);                    /* 0x0426B2 */
    r->d[3] = set_word(r->d[3], 0xFFFFu);                /* 0x0426B8 */
    push_long(m, r, r->a[6]);                            /* 0x0426C8 */
    push_long(m, r, r->a[1]);                            /* 0x0426CA */
    push_long(m, r, r->d[1]);                            /* 0x0426CC */
    push_long(m, r, r->d[2]);                            /* 0x0426CE */
    push_word(m, r, cmd);                                /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);                        /* 0x0426D2 */
    if (rd32(m, r->a[0]) != 0x000B2506u || h_0B2506(m, r) < 0)
        return -1;
    for (int i = 0; i < 5; i++)
        r->d[i] = saved.d[i];
    for (int i = 0; i < 3; i++)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                                   /* 0x0426DC rts */
    return 0;
}

int Bb_0AD208(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t t = rd16(m, a4 + 0x26u);

    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));             /* 0x0AD208 subq.w #1,$26(a4) */
    if (t == 0u) {                                       /* 0x0AD20C bcc */
        push_word(m, r, 0x0076u);                        /* 0x0AD20E */
        push_long(m, r, 0x000AD218u);                    /* 0x0AD212 jsr 0x0F44B6 */
        if (Bb_0F44B6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                   /* 0x0AD218 */
        wr32(m, a4, 0u);                                 /* 0x0AD21A */
        r->a[7] += 4u;                                   /* 0x0AD21C rts */
        return 0;
    }
    t = (uint16_t)(t - 1u);
    if ((int16_t)t > 0x0258) {                           /* 0x0AD21E cmpi.w #$258 ; ble */
        if (rd8(m, a4 + 0x27u) & 1u)                     /* 0x0AD226 */
            wr16(m, a5 - 0x7D60u, (uint16_t)(rd16(m, a5 - 0x7D60u) + 8u)); /* 0x0AD22E */
        else
            wr16(m, a5 - 0x7D60u, (uint16_t)(rd16(m, a5 - 0x7D60u) - 8u)); /* 0x0AD234 */
    } else if (t == 0x0258u) {                           /* 0x0AD23A beq */
        wr16(m, a5 - 0x7D60u, rd16(m, a5 + 0x6CB0u));    /* 0x0AD264 */
    } else {
        uint16_t d0 = (uint16_t)(t & 0x1Fu);             /* 0x0AD23C..0x0AD240 */

        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0u) {                                  /* 0x0AD244 bne */
            push_word(m, r, 0u);                         /* 0x0AD246 */
            push_long(m, r, rd32(m, a4 + 6u));           /* 0x0AD24A */
            push_long(m, r, rd32(m, a4 + 0x0Au));        /* 0x0AD24E */
            push_long(m, r, a4);                         /* 0x0AD252 */
            push_word(m, r, 0x0018u);                    /* 0x0AD254 */
            push_long(m, r, 0x000AD25Eu);                /* 0x0AD258 jsr 0x042694 */
            if (h_042694_18(m, r) < 0)
                return -1;
            r->a[7] += 0x10u;                            /* 0x0AD25E */
        }
    }
    r->a[7] += 4u;                                       /* 0x0AD232/0x0AD238/0x0AD262/0x0AD26A rts */
    return 0;
}
