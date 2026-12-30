/* ROM 0x000BA4: copy game header config bytes from ROM 0x31392/0x31394/0x313BF into 0x4079E8+0x12/0x13/0x17. */
#include "pb_auto.h"

int Pb_000BA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = 0x004079E8u;                      /* 0x000BA4 movea.l #$4079e8, a0 */
    uint16_t w;

    w = rd16(m, 0x00031392u);                       /* 0x000BAA move.w $31392.l, d0 */
    wr8(m, a0 + 0x12u, (uint8_t)w);                 /* 0x000BB0 move.b d0, $12(a0) */

    w = rd16(m, 0x00031394u);                       /* 0x000BB4 move.w $31394.l, d0 */
    wr8(m, a0 + 0x13u, (uint8_t)w);                 /* 0x000BBA move.b d0, $13(a0) */

    wr8(m, a0 + 0x17u, rd8(m, 0x000313BFu));        /* 0x000BBE move.b $313bf.l, $17(a0) */

    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->a[7] = sp + 4u;                              /* 0x000BC6 rts */
    return 0;
}
