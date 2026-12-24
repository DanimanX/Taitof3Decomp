/* ROM 0x006A32: dispatch AI attack/guard decision handler via 12-entry jump table at 0x006A56. */
#include "kk_auto.h"

int Kk_006A32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    int16_t idx;
    uint16_t off;

    if (rd8(m, a5 + 0x139Au) != 0u ||              /* 0x006A32..0x006A36 */
        (int16_t)rd16(m, a2 + 0x64u) >= 12 ||      /* 0x006A38..0x006A3E */
        (rd8(m, a2) & 0x80u) != 0u) {              /* 0x006A40..0x006A46 */
        r->a[7] += 4u;                             /* 0x006A6E rts */
        return 0;
    }

    idx = (int16_t)rd16(m, a2 + 0x56u);            /* 0x006A48 move.w $56(a2), d0 */
    off = rd16(m, 0x006A56u + (uint32_t)((int32_t)(int16_t)(idx * 2))); /* 0x006A4C..0x006A4E */ /* DATA 0x006A56-0x006A6D: 12-word jump table of 0x006A52 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | off;

    switch (idx) {                                 /* 0x006A52 jmp $6a56(pc, d0.w) */
    case 0: return Kk_006BBC(m, r);
    case 1: return Kk_006CA2(m, r);
    case 2: return Kk_006DC0(m, r);
    case 3: return Kk_006E66(m, r);
    case 4: return Kk_006F4C(m, r);
    case 5: return Kk_00702E(m, r);
    case 6: return Kk_007150(m, r);
    case 7: return Kk_007260(m, r);
    case 8:
    case 9:
    case 11:
        r->a[7] += 4u;                             /* 0x006A6E rts */
        return 0;
    case 10: return Kk_007346(m, r);
    default:
        return -1;
    }
}
