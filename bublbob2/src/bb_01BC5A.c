/* ROM 0x01BC5A: clear the 25-byte enemy palette cache A5+0x32B..0x343 and the
 * count byte A5+0x32A. a0 ends at A5+0x344; d0.w ends at 0xFFFF. */
#include "bb_auto.h"

int Bb_01BC5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x032Bu;                 /* 0x01BC5A lea $32b(a5),a0 */
    int i;

    for (i = 0x18; i >= 0; i--) {               /* 0x01BC5E moveq #$18,d0 ... dbra */
        wr8(m, a0++, 0u);                       /* 0x01BC60 move.b #0,(a0)+ */
    }
    r->d[0] = 0x0000FFFFu;                      /* moveq #$18 + dbra leaves d0 = 0x0000FFFF */
    r->a[0] = a0;
    wr8(m, a5 + 0x032Au, 0u);                   /* 0x01BC68 move.b #0,$32a(a5) */
    r->a[7] += 4u;                              /* 0x01BC6E rts */
    return 0;
}
