/* ROM 0x026DDE: player respawn descent phase; transitions to 0x026F28 when Z <= 0 */
#include "gl_auto.h"

/* ROM 0x0272C6: check P1/P2 score against 1UP threshold A4+0xD4 */
static int sGl_0272C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    if (rd16(m, r->a[4]) == 0u) {
        d0 = rd32(m, r->a[5] - 0x5D16u);
    } else {
        d0 = rd32(m, r->a[5] - 0x5D12u);
    }
    r->d[0] = d0;
    if (d0 < rd32(m, r->a[4] + 0xD4u)) {
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, r->a[5] - 0x5D1Cu) & 0x80u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }
    return -1;
}

/* ROM 0x03A606: allocate effect/shot object slot in 0x41C608/0x41DE08 pool */
static int sGl_03A606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    uint16_t d3w, d7w;
    uint8_t tog;

    push_long(m, r, r->d[7]);
    tog = (uint8_t)(~rd8(m, r->a[5] + 0x620Du));
    wr8(m, r->a[5] + 0x620Du, tog);
    d7w = 0x2Fu;
    if ((tog & 0x80u) == 0u) {
        a1 = 0x0041C608u;
        for (;;) {
            if (rd16(m, a1) == 0u) {
                break;
            }
            a1 += 0x80u;
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    } else {
        a1 = 0x0041DE08u;
        for (;;) {
            a1 -= 0x80u;
            if (rd16(m, a1) == 0u) {
                break;
            }
            d7w = (uint16_t)(d7w - 1u);
            if (d7w == 0xFFFFu) {
                r->d[7] = rd32(m, r->a[7]);
                r->a[1] = 0u;
                r->a[7] += 8u;
                return 0;
            }
        }
    }

    d3w = (uint16_t)r->d[3];
    wr16(m, a1, d3w);
    wr32(m, a1 + 4u, rd32(m, 0x000394B4u + (uint32_t)(int32_t)(int16_t)d3w * 4u));
    wr32(m, a1 + 0x08u, r->d[0]);
    wr32(m, a1 + 0x0Cu, r->d[1]);
    wr32(m, a1 + 0x10u, r->d[2]);
    wr32(m, a1 + 0x40u, r->d[4]);
    wr32(m, a1 + 0x3Cu, 0u);
    wr16(m, a1 + 0x34u, 0u);
    wr16(m, a1 + 0x3Au, 0u);
    wr16(m, a1 + 0x24u, 0x7FFu);
    wr16(m, a1 + 0x26u, 0x7FFu);
    r->d[7] = rd32(m, r->a[7]);
    r->a[1] = a1;
    r->a[7] += 8u;
    return 0;
}

int Gl_026DDE(const f3mem_t *m, f3regs_t *r)
{
    /* 0x026DDE tst.l $10(a4) ; bmi.w $26ee4 */
    if ((rd32(m, r->a[4] + 0x10u) & 0x80000000u) != 0u) {
        /* 0x026EE4..0x026F28 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x026DE6..0x026DF2 */
    {
        int32_t d0 = (int32_t)(0x8000u - rd32(m, r->a[4] + 0x88u));
        d0 >>= 4;
        r->d[0] = (uint32_t)d0;
        wr32(m, r->a[4] + 0x88u, rd32(m, r->a[4] + 0x88u) + (uint32_t)d0);
        d0 = (int32_t)rd32(m, r->a[4] + 0x18u);
        d0 >>= 5;
        r->d[0] = (uint32_t)d0;
        wr32(m, r->a[4] + 0x18u, rd32(m, r->a[4] + 0x18u) - (uint32_t)d0);
    }

    /* 0x026E00 cmpi.l #$2000,$10(a4) ; ble.b $26e14 */
    if ((int32_t)rd32(m, r->a[4] + 0x10u) > 0x2000) {
        wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) - 0x27u);
    } else {
        wr32(m, r->a[4] + 0x1Cu, rd32(m, r->a[4] + 0x1Cu) + 0x15u);
    }

    /* 0x026E1C..0x026E30 */
    {
        int32_t d1 = (int32_t)rd32(m, r->a[4] + 0x20u);
        int32_t d0 = (int32_t)(0xFFFFC800u - rd32(m, r->a[4] + 0x10u));
        d0 >>= 6;
        d0 -= d1;
        d0 >>= 3;
        r->d[1] = (uint32_t)d1;
        r->d[0] = (uint32_t)d0;
        wr32(m, r->a[4] + 0x20u, (uint32_t)(d1 + d0));
    }

    /* 0x026E34 cmpi.l #$140,$1c(a4) ; bge.b $26e80 ; tst.b $e0(a4) ; bne.b $26e80 */
    if ((int32_t)rd32(m, r->a[4] + 0x1Cu) < 0x140 && rd8(m, r->a[4] + 0xE0u) == 0u) {
        uint32_t a2, a3;
        wr8(m, r->a[4] + 0xE0u, 0xFFu);
        a2 = r->a[4] + 8u;
        a3 = (rd16(m, r->a[4]) == 0u) ? 0x00026E84u : 0x00026E9Cu;
        r->a[2] = a2;
        r->d[4] = rd32(m, a3); a3 += 4u;
        r->d[0] = rd32(m, a3); a3 += 4u;
        r->d[1] = rd32(m, a3); a3 += 4u;
        r->d[3] = 0x30u;
        r->a[3] = a3;
        push_long(m, r, 0x00026E66u);
        sGl_03A606(m, r);
        if (r->a[1] != 0u) {
            wr32(m, r->a[1] + 0x30u, a2);
            r->d[4] = rd32(m, a3); a3 += 4u;
            r->d[0] = rd32(m, a3); a3 += 4u;
            r->d[1] = rd32(m, a3); a3 += 4u;
            r->d[3] = 0x30u;
            r->a[3] = a3;
            push_long(m, r, 0x00026E7Au);
            sGl_03A606(m, r);
            if (r->a[1] != 0u) {
                wr32(m, r->a[1] + 0x30u, a2);
            }
        }
    }

    /* 0x026EB4 jsr $272c6(pc) */
    push_long(m, r, 0x00026EB8u);
    if (sGl_0272C6(m, r) < 0) {
        return -1;
    }

    /* 0x026EB8..0x026EE2 */
    {
        uint32_t d0 = rd32(m, r->a[4] + 0x18u);
        uint32_t d1 = rd32(m, r->a[4] + 0x1Cu);
        uint32_t d2 = rd32(m, r->a[4] + 0x20u);
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[2] = d2;
        if (rd16(m, r->a[4]) == 0u) {
            wr32(m, r->a[4] + 0x08u, rd32(m, r->a[4] + 0x08u) + d0);
        } else {
            wr32(m, r->a[4] + 0x08u, rd32(m, r->a[4] + 0x08u) - d0);
        }
        wr32(m, r->a[4] + 0x0Cu, rd32(m, r->a[4] + 0x0Cu) + d1);
        wr32(m, r->a[4] + 0x10u, rd32(m, r->a[4] + 0x10u) + d2);
    }

    r->a[7] += 4u;
    return 0;
}
