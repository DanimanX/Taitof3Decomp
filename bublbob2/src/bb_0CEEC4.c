/* ROM 0x0CEEC4: update boss left-side sub-part across phases 0..3 of A5+0x6EFD and sub-steps 0..3 of +0x6C(A0), sync script, and set facing/sprite +0x0E.
 * Fixed: the 0x0CEECA dispatch and each phase-handler dispatch return address are now pushed/popped.
 */
#include "bb_auto.h"

/* ROM 0x042694: dispatch effect spawner by ROM descriptor table 0x0426DE[d0]. */
static int h_042694(const f3mem_t *m, f3regs_t *r)
{
    f3regs_t saved = *r;
    uint32_t sp = r->a[7];
    uint16_t command = rd16(m, sp + 4u);
    uint32_t descriptor = 0x000426DEu + (uint32_t)((int32_t)(int16_t)command * 8);
    uint32_t extra = sp + 20u;
    uint16_t count = rd16(m, sp + 18u);
    uint32_t fn;

    push_movem(m, r, 0x471Fu);                 /* 0x042694 */
    r->a[6] = rd32(m, sp + 6u);                /* 0x042698 */
    r->d[0] = set_word(r->d[0], command);      /* 0x04269C */
    r->a[1] = rd32(m, descriptor);             /* 0x0426A4 */
    r->a[0] = descriptor + 4u;
    r->d[1] = rd32(m, sp + 14u);               /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u);               /* 0x0426AA */
    r->a[2] = extra;                           /* 0x0426AE */
    for (unsigned i = count; i != 0u; --i)     /* 0x0426B8-0x0426C4 */
        push_word(m, r, rd16(m, extra + (i - 1u) * 2u));
    r->d[3] = set_word(r->d[3], 0xFFFFu);
    r->d[4] = set_word(r->d[4], (uint16_t)(18u + 2u * count));
    push_long(m, r, r->a[6]);                  /* 0x0426C8 */
    push_long(m, r, r->a[1]);                  /* 0x0426CA */
    push_long(m, r, r->d[1]);                  /* 0x0426CC */
    push_long(m, r, r->d[2]);                  /* 0x0426CE */
    push_word(m, r, command);                  /* 0x0426D0 */
    push_long(m, r, 0x000426D6u);              /* 0x0426D2 */
    fn = rd32(m, r->a[0]);
    if (fn == 0x000C5C2Au) {
        if (Bb_0C5C2A(m, r) < 0)
            return -1;
    } else {
        return -1;
    }
    for (unsigned i = 0; i < 5; ++i)           /* 0x0426D8 movem.l (a7)+ */
        r->d[i] = saved.d[i];
    for (unsigned i = 0; i < 3; ++i)
        r->a[i] = saved.a[i];
    r->a[6] = saved.a[6];
    r->a[7] = sp + 4u;                         /* 0x0426DC rts */
    return 0;
}

/* ROM 0x0D15D2: step sub-part toward (A0)+(+0x62,+0x64) at speed 0x60 via 0x0BDC16/0x0BDD3E. */
static int h_0D15D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d1w = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));
    uint16_t d2w = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u));
    uint16_t ang;
    uint32_t vx, vy;

    r->d[1] = (uint32_t)d1w << 16;             /* 0x0D15D2-0x0D15E4 */
    r->d[2] = (uint32_t)d2w << 16;             /* 0x0D15DA-0x0D15E8 */
    push_long(m, r, r->d[1]);                  /* 0x0D15EA */
    push_long(m, r, r->d[2]);                  /* 0x0D15EC */
    push_long(m, r, rd32(m, a6 + 6u));         /* 0x0D15EE */
    push_long(m, r, rd32(m, a6 + 0x0Au));      /* 0x0D15F2 */
    push_word(m, r, 0u);                       /* 0x0D15F6 */
    push_long(m, r, 0u);                       /* 0x0D15FA */
    push_long(m, r, 0x000D1606u);              /* 0x0D1600 jsr 0x0BDC16 */
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    ang = rd16(m, r->a[7] + 4u);               /* 0x0D1606 */
    r->d[1] = rd32(m, r->a[7]);                /* 0x0D160A */
    r->a[7] += 0x16u;                          /* 0x0D160C */
    ang = (uint16_t)((ang >> 8) & 0xFFu);      /* 0x0D1610-0x0D1612 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ang;

    push_word(m, r, ang);                      /* 0x0D1616 */
    push_word(m, r, 0x0060u);                  /* 0x0D1618 */
    push_long(m, r, 0u);                       /* 0x0D161C */
    push_long(m, r, 0u);                       /* 0x0D1622 */
    push_long(m, r, 0x000D162Eu);              /* 0x0D1628 jsr 0x0BDD3E */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    vx = rd32(m, r->a[7] + 4u);                /* 0x0D162E */
    vy = rd32(m, r->a[7]);                     /* 0x0D1632 */
    r->a[7] += 0x0Cu;                          /* 0x0D1634 */
    r->d[0] = vx;
    r->d[1] = vy;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);   /* 0x0D1638 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy); /* 0x0D163C */
    r->a[7] += 4u;                             /* 0x0D1640 rts */
    return 0;
}

/* ROM 0x0D1748: apply pending sub-part hit (+3 bit 4) to parent +0x6F/+0x60 and A5+0x6F0C. */
static void h_0D1748(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0 = r->a[0];

    r->d[0] = 0u;                              /* 0x0D1748 moveq #0,d0 */
    if (rd8(m, a6 + 3u) & 0x10u) {             /* 0x0D174A-0x0D1750 */
        wr8(m, a0 + 0x6Fu, 4u);                /* 0x0D1752 */
        wr16(m, a5 + 0x6F0Cu, (uint16_t)(rd16(m, a5 + 0x6F0Cu) - 1u)); /* 0x0D1758 */
        wr16(m, a0 + 0x60u, (uint16_t)(rd16(m, a0 + 0x60u) - 1u)); /* 0x0D175C */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u)); /* 0x0D1760 */
    }
    r->a[7] += 4u;                             /* 0x0D1766 rts */
}

/* ROM 0x0CF0CE: start sub-part attack script 0x0CDE78, aim toward *(A0+0x7C), play sound 0x4E. */
static int h_0CF0CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0 = r->a[0], a1;
    uint16_t d0;

    if (rd32(m, a6 + 0x66u) != 0x000CDE78u) {
        wr32(m, a6 + 0x26u, 0x000CDE78u);
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));
        wr16(m, a6 + 0x2Eu, 0u);
        wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));
    }
    a1 = rd32(m, a0 + 0x7Cu);
    r->a[1] = a1;
    push_long(m, r, rd32(m, a1 + 6u));
    push_long(m, r, rd32(m, a1 + 0x0Au));
    push_long(m, r, rd32(m, a6 + 6u));
    push_long(m, r, rd32(m, a6 + 0x0Au));
    push_word(m, r, 0u);
    push_long(m, r, 0u);
    push_long(m, r, 0x000CF114u);
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    d0 = rd16(m, r->a[7] + 4u);
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 0x16u;
    d0 >>= 8;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a5 + 0x6F08u, (uint8_t)d0);
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x021Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        wr16(m, a5 - 0x32B4u, 0x004Eu);
        push_word(m, r, 0x004Eu);
        push_long(m, r, 0x000CF156u);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x0CF15A: fly sub-part at speed 0x40 toward parent + offset and lock on arrival. */
static int h_0CF15A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0 = r->a[0];
    uint16_t d0, t;
    uint32_t d1, vx, vy;

    if (rd8(m, a6 + 0x6Au) & 8u) {
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a6 + 1u) & 3u) {
        wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));
        d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));
        d1 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u));
        push_long(m, r, (uint32_t)d0 << 16);
        push_long(m, r, d1 << 16);
        push_long(m, r, rd32(m, a6 + 6u));
        push_long(m, r, rd32(m, a6 + 0x0Au));
        push_word(m, r, 0u);
        push_long(m, r, 0u);
        push_long(m, r, 0x000CF1AEu);
        if (Bb_0BDC16(m, r) < 0)
            return -1;
        d0 = rd16(m, r->a[7] + 4u);
        r->d[1] = rd32(m, r->a[7]);
        r->a[7] += 0x16u;
        d0 >>= 8;
        wr8(m, a5 + 0x6F08u, (uint8_t)d0);
        wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) | 0x20u));
    }
    d0 = rd8(m, a5 + 0x6F08u);
    r->d[0] = (uint32_t)d0;
    push_word(m, r, d0);
    push_word(m, r, 0x0040u);
    push_long(m, r, 0u);
    push_long(m, r, 0u);
    push_long(m, r, 0x000CF1E2u);
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    vx = rd32(m, r->a[7] + 4u);
    vy = rd32(m, r->a[7]);
    r->a[7] += 0x0Cu;
    r->d[0] = vx;
    r->d[1] = vy;
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy);
    t = (uint16_t)(rd16(m, a6 + 0x6Cu) - 1u);
    wr16(m, a6 + 0x6Cu, t);
    if (t & 0x8000u) {
        wr16(m, a6 + 0x6Cu, 8u);
        push_word(m, r, 0u);
        push_long(m, r, rd32(m, a6 + 6u));
        push_long(m, r, rd32(m, a6 + 0x0Au));
        push_long(m, r, a6);
        push_word(m, r, 0x0037u);
        push_long(m, r, 0x000CF218u);
        if (h_042694(m, r) < 0)
            return -1;
        r->a[7] += 0x10u;
    }
    if (!(rd8(m, a6 + 0x6Au) & 0x20u)) {
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u) - rd16(m, a6 + 6u));
    if (d0 & 0x8000u)
        d0 = (uint16_t)(-(int16_t)d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 8) {
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u) - rd16(m, a6 + 0x0Au));
    if (d0 & 0x8000u)
        d0 = (uint16_t)(-(int16_t)d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 8) {
        r->a[7] += 4u;
        return 0;
    }
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));
    wr16(m, a6 + 6u, d0);
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u));
    wr16(m, a6 + 0x0Au, d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) | 8u));
    wr8(m, a5 + 0x6F00u, (uint8_t)(rd8(m, a5 + 0x6F00u) | 4u));
    wr32(m, a6 + 0x26u, 0x000CDE20u);
    wr32(m, a6 + 0x2Au, 0x000CDE20u);
    wr16(m, a6 + 0x2Eu, 0u);
    wr32(m, a6 + 0x66u, 0x000CDE20u);
    r->a[7] += 4u;
    return 0;
}

static void snap_to_parent(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));

    wr16(m, a6 + 6u, d0);
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u));
    wr16(m, a6 + 0x0Au, d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
}

static int within_10_of_parent(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u) - rd16(m, a6 + 6u));
    if (d0 & 0x8000u)
        d0 = (uint16_t)(-(int16_t)d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10)
        return 0;

    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u) - rd16(m, a6 + 0x0Au));
    if (d0 & 0x8000u)
        d0 = (uint16_t)(-(int16_t)d0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    return (int16_t)d0 <= 10;
}

int Bb_0CEEC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0 = r->a[0];
    uint8_t phase = rd8(m, a5 + 0x6EFDu);
    uint8_t sub = rd8(m, a0 + 0x6Cu);
    uint16_t d0;

    r->d[0] = (uint32_t)sub;
    push_long(m, r, 0x000CEED0u);              /* 0x0CEECA jsr ([$cef1e,pc,d0.w*4]) resumes at the nop 0x0CEED0 */
    switch (phase) {                           /* 0x0CEEC4-0x0CEECA */
    case 0:                                    /* 0x0CEF2E */
        push_long(m, r, 0x000CEF3Au);          /* 0x0CEF34 jsr (table 0x0CEF3E) */
        switch (sub) {
        case 0:                                /* 0x0CEFA6 */
            break;
        case 1:                                /* 0x0CEFA8 */
            wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u));
            wr16(m, a6 + 6u, 0x006Au);
            wr16(m, a6 + 0x0Au, 0xFFE0u);
            wr32(m, a6 + 0x26u, 0x000CDF04u);
            wr32(m, a6 + 0x2Au, 0x000CDF04u);
            wr16(m, a6 + 0x2Eu, 0u);
            wr32(m, a6 + 0x66u, 0x000CDF04u);
            break;
        case 2:                                /* 0x0CEFD2 */
            wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u));
            push_long(m, r, 0x000CEFDAu);
            if (h_0D15D2(m, r) < 0)
                return -1;
            {
                uint16_t tx = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));
                uint16_t ty = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u));
                r->d[1] = (r->d[1] & 0xFFFF0000u) | tx;
                r->d[2] = (r->d[2] & 0xFFFF0000u) | ty;
                d0 = (uint16_t)(rd16(m, a6 + 6u) - tx);
                if (d0 & 0x8000u)
                    d0 = (uint16_t)(-(int16_t)d0);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                if ((int16_t)d0 <= 10) {
                    d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - ty);
                    if (d0 & 0x8000u)
                        d0 = (uint16_t)(-(int16_t)d0);
                    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
                    if ((int16_t)d0 <= 10) {
                        wr8(m, a5 + 0x6F01u, (uint8_t)(rd8(m, a5 + 0x6F01u) | 1u));
                        wr16(m, a6 + 6u, tx);
                        wr16(m, a6 + 0x0Au, ty);
                        wr32(m, a6 + 0x26u, 0x000CDE20u);
                        wr32(m, a6 + 0x2Au, 0x000CDE20u);
                        wr16(m, a6 + 0x2Eu, 0u);
                        wr32(m, a6 + 0x66u, 0x000CDE20u);
                    }
                }
            }
            break;
        default:
            return -1;
        }
        r->a[7] += 8u;                         /* sub-handler rts (ret 0x0CEF3A) + 0x0CEF3C rts */
        break;
    case 1:                                    /* 0x0CEF4A */
        push_long(m, r, 0x000CEF56u);          /* 0x0CEF50 jsr (table 0x0CEF5A) */
        switch (sub) {
        case 0:                                /* 0x0CF034 */
            snap_to_parent(m, r);
            if (rd32(m, a6 + 0x26u) != 0x000CDE20u) {
                wr32(m, a6 + 0x26u, 0x000CDE20u);
                wr32(m, a6 + 0x2Au, 0x000CDE20u);
                wr16(m, a6 + 0x2Eu, 0u);
                wr32(m, a6 + 0x66u, 0x000CDE20u);
            }
            break;
        case 1:                                /* 0x0CF070 */
        case 3:                                /* 0x0CF2B0 */
            snap_to_parent(m, r);
            break;
        case 2: {                              /* 0x0CF08A */
            uint8_t s = rd8(m, a0 + 0x74u);
            wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~0x40u));
            wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) & ~0x80u));
            wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 4u));
            r->d[0] = (uint32_t)s;
            push_long(m, r, 0x000CF0AAu);      /* 0x0CF0A2 jsr ([$cf0b0,pc,d0.w*4]) */
            switch (s) {
            case 0:                            /* 0x0CF0CC */
                r->a[7] += 4u;
                break;
            case 1:                            /* 0x0CF0CE */
                if (h_0CF0CE(m, r) < 0)
                    return -1;
                break;
            case 2:                            /* 0x0CF15A */
            case 3:
            case 4:
                if (h_0CF15A(m, r) < 0)
                    return -1;
                break;
            case 5:                            /* 0x0CF28E */
                wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) & ~0x28u));
                r->a[7] += 4u;
                break;
            case 6:                            /* 0x0CF29C */
                wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));
                wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u));
                wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) & ~4u));
                r->a[7] += 4u;
                break;
            default:
                return -1;
            }
            push_long(m, r, 0x000CF0AEu);      /* 0x0CF0AA bsr.w 0x0D1748 */
            h_0D1748(m, r);
            break;
        }
        default:
            return -1;
        }
        r->a[7] += 8u;                         /* sub-handler rts (ret 0x0CEF56) + 0x0CEF58 rts */
        break;
    case 2:                                    /* 0x0CEF6A */
        push_long(m, r, 0x000CEF76u);          /* 0x0CEF70 jsr (table 0x0CEF7A) */
        switch (sub) {
        case 0:                                /* 0x0CF2CA */
            push_long(m, r, 0x000CF2CEu);
            if (h_0D15D2(m, r) < 0)
                return -1;
            if (within_10_of_parent(m, r))
                snap_to_parent(m, r);
            break;
        case 1:                                /* 0x0CF314 */
            push_long(m, r, 0x000CF318u);
            if (h_0D15D2(m, r) < 0)
                return -1;
            if (within_10_of_parent(m, r)) {
                snap_to_parent(m, r);
                r->d[0] = (uint32_t)rd8(m, a6 + 0x71u);
                wr8(m, a5 + 0x6F01u, (uint8_t)(rd8(m, a5 + 0x6F01u) | (1u << (r->d[0] & 7u))));
                wr32(m, a6 + 0x26u, 0x000CDE20u);
                wr32(m, a6 + 0x2Au, 0x000CDE20u);
                wr16(m, a6 + 0x2Eu, 0u);
                wr32(m, a6 + 0x66u, 0x000CDE20u);
            }
            break;
        case 2:                                /* 0x0CF380 */
            if (rd32(m, a6 + 0x26u) != 0x000CDF04u) {
                wr32(m, a6 + 0x26u, 0x000CDF04u);
                wr32(m, a6 + 0x2Au, 0x000CDF04u);
                wr16(m, a6 + 0x2Eu, 0u);
                wr32(m, a6 + 0x66u, 0x000CDF04u);
            }
            snap_to_parent(m, r);
            break;
        default:
            return -1;
        }
        r->a[7] += 8u;                         /* sub-handler rts (ret 0x0CEF76) + 0x0CEF78 rts */
        break;
    case 3:                                    /* 0x0CEF86 */
        push_long(m, r, 0x000CEF92u);          /* 0x0CEF8C jsr (table 0x0CEF96) */
        switch (sub) {
        case 0:                                /* 0x0CF380 */
        case 1:
            if (rd32(m, a6 + 0x26u) != 0x000CDF04u) {
                wr32(m, a6 + 0x26u, 0x000CDF04u);
                wr32(m, a6 + 0x2Au, 0x000CDF04u);
                wr16(m, a6 + 0x2Eu, 0u);
                wr32(m, a6 + 0x66u, 0x000CDF04u);
            }
            snap_to_parent(m, r);
            break;
        case 2:                                /* 0x0CF3A2 */
            snap_to_parent(m, r);
            break;
        case 3:                                /* 0x0CF3BC */
            break;
        default:
            return -1;
        }
        r->a[7] += 8u;                         /* sub-handler rts (ret 0x0CEF92) + 0x0CEF94 rts */
        break;
    default:
        return -1;
    }

    {
        uint32_t cur = rd32(m, a6 + 0x26u);    /* 0x0CEED2 */
        if (cur != rd32(m, a6 + 0x66u)) {      /* 0x0CEED6-0x0CEEDA */
            uint32_t next = rd32(m, a6 + 0x66u);
            wr32(m, a6 + 0x26u, next);         /* 0x0CEEDC */
            wr32(m, a6 + 0x2Au, next);         /* 0x0CEEE2 */
            wr16(m, a6 + 0x2Eu, 0u);           /* 0x0CEEE8 */
        }
        d0 = rd16(m, a5 + 0x6EF0u);            /* 0x0CEEEC */
        r->d[0] = (cur & 0xFFFF0000u) | d0;
        if ((int16_t)d0 <= (int16_t)rd16(m, a0 + 0x60u)) /* 0x0CEEF0-0x0CEEF4 */
            wr8(m, a6 + 0x0Eu, 0xAAu);         /* 0x0CEEFE */
        else
            wr8(m, a6 + 0x0Eu, 0xAEu);         /* 0x0CEEF6 */

        if ((int8_t)rd8(m, a0 + 0x6Fu) > 0) {  /* 0x0CEF04-0x0CEF0A */
            wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 4u)); /* 0x0CEF0C */
            wr8(m, a6 + 0x0Eu, 0x78u);         /* 0x0CEF10 */
        } else {
            wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u)); /* 0x0CEF18 */
        }
    }
    r->a[7] += 4u;                             /* 0x0CEF1C rts */
    return 0;
}
