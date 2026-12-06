/* ROM 0x0D1108: dispatch +0x74(A0) through 0x0D1130 (no-op rts stubs for 0..6) and position child A6 at A0 + (+0x62, +0x64).
 * Fixed: the table jsr also pushes its 0x000D1114 return address for the bare-rts stubs. */
#include "bb_auto.h"

int Bb_0D1108(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint32_t idx = (uint32_t)rd8(m, a0 + 0x74u);                 /* 0x0D1108-0x0D110A */
    uint16_t d0;

    /* 0x0D110E jsr ([$d1130,pc,d0.w*4]): entries 0..6 are bare rts stubs;
     * the jsr still pushes its 0x000D1114 return address. */
    switch (idx) {
    case 0u: push_long(m, r, 0x000D1114u); if (Bb_0D114C(m, r) < 0) return -1; break;
    case 1u: push_long(m, r, 0x000D1114u); if (Bb_0D114E(m, r) < 0) return -1; break;
    case 2u: push_long(m, r, 0x000D1114u); if (Bb_0D1150(m, r) < 0) return -1; break;
    case 3u: push_long(m, r, 0x000D1114u); if (Bb_0D1152(m, r) < 0) return -1; break;
    case 4u: push_long(m, r, 0x000D1114u); if (Bb_0D1154(m, r) < 0) return -1; break;
    case 5u: push_long(m, r, 0x000D1114u); if (Bb_0D1156(m, r) < 0) return -1; break;
    case 6u: push_long(m, r, 0x000D1114u); if (Bb_0D1158(m, r) < 0) return -1; break;
    default:
        return -1;
    }

    d0 = (uint16_t)(rd16(m, a0 + 0x06u) + rd16(m, a6 + 0x62u)); /* 0x0D1116-0x0D111A */
    wr16(m, a6 + 0x06u, d0);                                     /* 0x0D111E */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D1122-0x0D1126 */
    wr16(m, a6 + 0x0Au, d0);                                     /* 0x0D112A */
    r->d[0] = (uint32_t)d0;
    r->a[7] += 4u;                                               /* 0x0D112E rts */
    return 0;
}
