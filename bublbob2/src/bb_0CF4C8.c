/* ROM 0x0CF4C8: update boss right-side sub-part across phases 0..3 of A5+0x6EFD and sub-steps 0..3 of +0x6C(A0), sync script, and set facing/sprite +0x0E.
 * Fixed: the 0x0CF4CE dispatch and each phase-handler dispatch return address are now pushed/popped.
 */
#include "bb_auto.h"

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

int Bb_0CF4C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0 = r->a[0];
    uint8_t phase = rd8(m, a5 + 0x6EFDu);
    uint8_t sub = rd8(m, a0 + 0x6Cu);
    uint16_t d0;

    r->d[0] = (uint32_t)sub;
    push_long(m, r, 0x000CF4D4u);              /* 0x0CF4CE jsr ([$cf522,pc,d0.w*4]) resumes at the nop 0x0CF4D4 */
    switch (phase) {                           /* 0x0CF4C8-0x0CF4CE */
    case 0:                                    /* 0x0CF532 */
        push_long(m, r, 0x000CF53Eu);          /* 0x0CF538 jsr (table 0x0CF542) */
        switch (sub) {
        case 0:                                /* 0x0CF5AA */
            break;
        case 1:                                /* 0x0CF5AC */
            wr16(m, a6 + 6u, 0x00D4u);
            wr16(m, a6 + 0x0Au, 0xFFE0u);
            wr32(m, a6 + 0x26u, 0x000CDEA0u);
            wr32(m, a6 + 0x2Au, 0x000CDEA0u);
            wr16(m, a6 + 0x2Eu, 0u);
            wr32(m, a6 + 0x66u, 0x000CDEA0u);
            break;
        case 2:                                /* 0x0CF5D2 */
            wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u));
            push_long(m, r, 0x000CF5DAu);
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
                        wr8(m, a5 + 0x6F01u, (uint8_t)(rd8(m, a5 + 0x6F01u) | 2u));
                        wr16(m, a6 + 6u, tx);
                        wr16(m, a6 + 0x0Au, ty);
                        wr32(m, a6 + 0x26u, 0x000CDE28u);
                        wr32(m, a6 + 0x2Au, 0x000CDE28u);
                        wr16(m, a6 + 0x2Eu, 0u);
                        wr32(m, a6 + 0x66u, 0x000CDE28u);
                    }
                }
            }
            break;
        default:
            return -1;
        }
        r->a[7] += 8u;                         /* sub-handler rts + 0x0CF540 rts */
        break;
    case 1:                                    /* 0x0CF54E */
        push_long(m, r, 0x000CF55Au);          /* 0x0CF554 jsr (table 0x0CF55E) */
        switch (sub) {
        case 0:                                /* 0x0CF634 */
            snap_to_parent(m, r);
            if (rd32(m, a6 + 0x26u) != 0x000CDE28u) {
                wr32(m, a6 + 0x26u, 0x000CDE28u);
                wr32(m, a6 + 0x2Au, 0x000CDE28u);
                wr16(m, a6 + 0x2Eu, 0u);
                wr32(m, a6 + 0x66u, 0x000CDE28u);
            }
            break;
        case 1:                                /* 0x0CF670 */
        case 2:                                /* 0x0CF68A */
        case 3:                                /* 0x0CF6A4 */
            snap_to_parent(m, r);
            break;
        default:
            return -1;
        }
        r->a[7] += 8u;                         /* sub-handler rts + 0x0CF55C rts */
        break;
    case 2:                                    /* 0x0CF56E */
        push_long(m, r, 0x000CF57Au);          /* 0x0CF574 jsr (table 0x0CF57E) */
        switch (sub) {
        case 0:                                /* 0x0CF6BE */
            push_long(m, r, 0x000CF6C2u);
            if (h_0D15D2(m, r) < 0)
                return -1;
            if (within_10_of_parent(m, r))
                snap_to_parent(m, r);
            break;
        case 1:                                /* 0x0CF708 */
            push_long(m, r, 0x000CF70Cu);
            if (h_0D15D2(m, r) < 0)
                return -1;
            if (within_10_of_parent(m, r)) {
                snap_to_parent(m, r);
                r->d[0] = (uint32_t)rd8(m, a6 + 0x71u);
                wr8(m, a5 + 0x6F01u, (uint8_t)(rd8(m, a5 + 0x6F01u) | (1u << (r->d[0] & 7u))));
            }
            break;
        case 2:                                /* 0x0CF75C */
            snap_to_parent(m, r);
            break;
        default:
            return -1;
        }
        r->a[7] += 8u;                         /* sub-handler rts + 0x0CF57C rts */
        break;
    case 3:                                    /* 0x0CF58A */
        push_long(m, r, 0x000CF596u);          /* 0x0CF590 jsr (table 0x0CF59A) */
        switch (sub) {
        case 0:                                /* 0x0CF75C */
        case 1:
        case 2:
            snap_to_parent(m, r);
            break;
        case 3:                                /* 0x0CF776 */
            break;
        default:
            return -1;
        }
        r->a[7] += 8u;                         /* sub-handler rts + 0x0CF598 rts */
        break;
    default:
        return -1;
    }

    {
        uint32_t cur = rd32(m, a6 + 0x26u);    /* 0x0CF4D6 */
        if (cur != rd32(m, a6 + 0x66u)) {      /* 0x0CF4DA-0x0CF4DE */
            uint32_t next = rd32(m, a6 + 0x66u);
            wr32(m, a6 + 0x26u, next);         /* 0x0CF4E0 */
            wr32(m, a6 + 0x2Au, next);         /* 0x0CF4E6 */
            wr16(m, a6 + 0x2Eu, 0u);           /* 0x0CF4EC */
        }
        d0 = rd16(m, a5 + 0x6EF0u);            /* 0x0CF4F0 */
        r->d[0] = (cur & 0xFFFF0000u) | d0;
        if ((int16_t)d0 <= (int16_t)rd16(m, a0 + 0x60u)) /* 0x0CF4F4-0x0CF4F8 */
            wr8(m, a6 + 0x0Eu, 0xAAu);         /* 0x0CF502 */
        else
            wr8(m, a6 + 0x0Eu, 0xAEu);         /* 0x0CF4FA */

        if ((int8_t)rd8(m, a0 + 0x6Fu) > 0) {  /* 0x0CF508-0x0CF50E */
            wr8(m, a6, (uint8_t)(rd8(m, a6) ^ 4u)); /* 0x0CF510 */
            wr8(m, a6 + 0x0Eu, 0x78u);         /* 0x0CF514 */
        } else {
            wr8(m, a6, (uint8_t)(rd8(m, a6) | 4u)); /* 0x0CF51C */
        }
    }
    r->a[7] += 4u;                             /* 0x0CF520 rts */
    return 0;
}
