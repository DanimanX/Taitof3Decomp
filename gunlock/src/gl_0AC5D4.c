/* ROM 0x0AC5D4: Dispatch scene/stage state handler from jump table 0x0AC5E0 indexed by +0x8(A4). */
#include "gl_auto.h"

int Gl_0AC5D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd32(m, r->a[4] + 8u);            /* 0x0AC5D4 move.l $8(a4), d0 */
    uint32_t target = rd32(m, 0x000AC5E0u + d0 * 4u); /* 0x0AC5D8 movea.l $6(pc, d0.l*4), a0 */

    r->d[0] = d0;
    r->a[0] = target;

    switch (d0) {                                   /* 0x0AC5DE jmp (a0) */
    case 0u:
        return Gl_0AC63C(m, r);                     /* 0x0AC63C */
    case 1u:
        return Gl_0AC7DA(m, r);                     /* 0x0AC7DA (no capture reaches it yet, not counted) */
    case 2u:
        return Gl_0AC908(m, r);                     /* 0x0AC908 (no capture reaches it yet, not counted) */
    case 3u:
        return Gl_0ACB36(m, r);                     /* 0x0ACB36 (no capture reaches it yet, not counted) */
    case 4u:
        return Gl_0ACD8C(m, r);                     /* 0x0ACD8C (no capture reaches it yet, not counted) */
    case 5u:
        return Gl_0ACEC2(m, r);                     /* 0x0ACEC2 (no capture reaches it yet, not counted) */
    case 6u:
        return Gl_0AD0F0(m, r);                     /* 0x0AD0F0 (no capture reaches it yet, not counted) */
    case 7u:
        return Gl_0AD9C0(m, r);                     /* 0x0AD9C0 (no capture reaches it yet, not counted) */
    case 8u:
        return Gl_0ADDA2(m, r);                     /* 0x0ADDA2 (no capture reaches it yet, not counted) */
    case 9u:
        return Gl_0ADE18(m, r);                     /* 0x0ADE18 (no capture reaches it yet, not counted) */
    case 10u:
        return Gl_0ADF8A(m, r);                     /* 0x0ADF8A (no capture reaches it yet, not counted) */
    case 11u:
        return Gl_0AE0C6(m, r);                     /* 0x0AE0C6 (no capture reaches it yet, not counted) */
    case 12u:
        return Gl_0AE248(m, r);                     /* 0x0AE248 (no capture reaches it yet, not counted) */
    case 13u:
        return Gl_0AE5DA(m, r);                     /* 0x0AE5DA (no capture reaches it yet, not counted) */
    case 14u:
        return Gl_0AE67C(m, r);                     /* 0x0AE67C (no capture reaches it yet, not counted) */
    case 15u:
        return Gl_0AE7AE(m, r);                     /* 0x0AE7AE (no capture reaches it yet, not counted) */
    case 18u:
        return Gl_0AEB32(m, r);                     /* 0x0AEB32 (no capture reaches it yet, not counted) */
    case 19u:
        return -1;                                  /* 0x0AFE9C (no capture reaches it yet, not counted) */
    case 20u:
        return Gl_0B0130(m, r);                     /* 0x0B0130 (no capture reaches it yet, not counted) */
    case 21u:
        return Gl_0B0642(m, r);                     /* 0x0B0642 (no capture reaches it yet, not counted) */
    case 22u:
        return -1;                                  /* 0x0B02BA (no capture reaches it yet, not counted) */
    default:
        return -1;                                  /* 0x000000 (no capture reaches it yet, not counted) */
    }
}
