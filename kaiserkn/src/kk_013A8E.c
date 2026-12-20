/* ROM 0x013A8E: fighter state dispatcher: clear A2+0x1A and bit 2 of A2+1, then dispatch A2+0x58 via PC-relative jump table 0x013AA6. */
#include "kk_auto.h"

int Kk_013A8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, disp;
    uint32_t target;

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x013A8E clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x013A92 bclr.b #$2,$1(a2) */
    st = rd16(m, a2 + 0x58u);                                      /* 0x013A98 move.w $58(a2),d0 */
    st = (uint16_t)(st + st);                                      /* 0x013A9C add.w d0,d0 */
    disp = rd16(m, 0x00013AA6u + (uint32_t)(int32_t)(int16_t)st);  /* 0x013A9E move.w $13aa6(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = (uint32_t)(0x00013AA6 + (int32_t)(int16_t)disp);      /* 0x013AA2 jmp $13aa6(pc,d0.w) */

    switch (target) {
    case 0x00013B34u:
        return Kk_013B34(m, r);
    case 0x00013B38u:
        /* 0x013B38 (no capture reaches it yet, not counted) */
        return Kk_013B38(m, r);
    case 0x00013B3Cu:
        /* 0x013B3C (no capture reaches it yet, not counted) */
        return Kk_013B3C(m, r);
    case 0x00013BB0u:
        /* 0x013BB0 (no capture reaches it yet, not counted) */
        return Kk_013BB0(m, r);
    case 0x00013BC6u:
        /* 0x013BC6 (no capture reaches it yet, not counted) */
        return Kk_013BC6(m, r);
    case 0x00013BDCu:
        /* 0x013BDC (no capture reaches it yet, not counted) */
        return Kk_013BDC(m, r);
    default:
        /* remaining 0x013AA6 table entries (no capture reaches it yet, not counted) */
        return -1;
    }
}
