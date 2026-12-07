/* ROM 0x025DF0: clamp P1/P2 X position, update hitbox bounds, and trigger shot if fire pressed */
#include "gl_auto.h"

int Gl_025DF0(const f3mem_t *m, f3regs_t *r)
{
    int32_t d0s, d1s;
    uint32_t d2, d3, base_x;

    /* 0x025DF0 tst.b $29(a4) ; beq.b $25df8 ; rts */
    if (rd8(m, r->a[4] + 0x29u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x025DF8..0x025E18 */
    d0s = (int32_t)rd32(m, r->a[4] + 8u);
    base_x = rd32(m, r->a[5] - 0x2968u);
    d1s = (int32_t)base_x - 0x6600;
    if (d0s <= d1s) {
        wr32(m, r->a[4] + 8u, (uint32_t)d1s);
    } else {
        d1s = (int32_t)base_x + 0x6600;
        if (d0s >= d1s) {
            wr32(m, r->a[4] + 8u, (uint32_t)d1s);
        }
    }
    r->d[1] = (uint32_t)d1s;

    /* 0x025E1C..0x025E36 */
    d0s = (int32_t)rd32(m, r->a[4] + 8u);
    if (d0s > (int32_t)rd32(m, r->a[5] - 0x3D0Cu)) {
        d0s = (int32_t)rd32(m, r->a[5] - 0x3D0Cu);
    } else if (d0s < (int32_t)rd32(m, r->a[5] - 0x3D10u)) {
        d0s = (int32_t)rd32(m, r->a[5] - 0x3D10u);
    }
    wr32(m, r->a[4] + 8u, (uint32_t)d0s);

    /* 0x025E3A bclr.b #$7,$28(a4) */
    wr8(m, r->a[4] + 0x28u, rd8(m, r->a[4] + 0x28u) & 0x7Fu);

    /* 0x025E40..0x025EC4 */
    d2 = (uint32_t)d0s;
    wr32(m, r->a[4] + 0x40u, d2 - 0x200u);
    wr32(m, r->a[4] + 0x44u, d2 + 0x200u);
    d3 = rd32(m, r->a[4] + 0x0Cu);
    wr32(m, r->a[4] + 0x48u, d3 - 0x400u);
    wr32(m, r->a[4] + 0x4Cu, d3);
    wr32(m, r->a[4] + 0x70u, d2 - 0x1000u);
    wr32(m, r->a[4] + 0x74u, d2 + 0x1000u);
    wr32(m, r->a[4] + 0x78u, d3 - 0x1200u);
    r->d[0] = d3 + 0xE00u;
    wr32(m, r->a[4] + 0x7Cu, r->d[0]);
    d2 -= 0x700u;
    wr32(m, r->a[4] + 0x50u, d2);
    d2 += 0xE00u;
    wr32(m, r->a[4] + 0x54u, d2);
    r->d[2] = d2;
    d3 -= 0x900u;
    wr32(m, r->a[4] + 0x58u, d3);
    d3 += 0xE00u;
    wr32(m, r->a[4] + 0x5Cu, d3);
    r->d[3] = d3;

    /* 0x025EC8..0x025EDC */
    if (rd16(m, r->a[4]) == 0u) {
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x7F67u);
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x7F64u);
    } else {
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x7F65u);
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | rd8(m, r->a[5] - 0x7F63u);
    }

    /* 0x025EDE tst.w -$5cfa(a5) ; bpl.b $25ee8 */
    if (rd16(m, r->a[5] - 0x5CFAu) & 0x8000u) {
        r->d[6] = 0xFFFFFFFFu;
        r->d[7] = 0xFFFFFFFFu;
    }

    /* 0x025EE8 tst.b -$5d1c(a5) ; bpl.b $25ef4 ; tst.b -$5d4b(a5) ; beq.b $25f22 */
    if ((rd8(m, r->a[5] - 0x5D1Cu) & 0x80u) != 0u && rd8(m, r->a[5] - 0x5D4Bu) == 0u) {
        /* 0x025F22 btst.b #$4,d7 ; bne.b $25f20 */
        if ((r->d[7] & 0x10u) != 0u) {
            r->a[7] += 4u;
            return 0;
        }
        /* 0x026BD6 (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x025EF4 btst.b #$4,d7 ; bne.b $25f00 */
    if ((r->d[7] & 0x10u) == 0u) {
        wr8(m, r->a[4] + 0x85u, 3u);
    }
    /* 0x025F00 tst.b $84(a4) ; bne.b $25f20 */
    if (rd8(m, r->a[4] + 0x84u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    /* 0x025F06 tst.b $85(a4) ; bne.b $25f12 ; btst.b #$4,d6 ; bne.b $25f20 */
    if (rd8(m, r->a[4] + 0x85u) == 0u && (r->d[6] & 0x10u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x026BD6 (no capture reaches it yet, not counted) */
    return -1;
}
