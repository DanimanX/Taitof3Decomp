/* ROM 0x002488: append byte arg (SP+4) to 128-byte ring buffer at A5-0x24B0
 * using head index A5-0x2430 and tail index A5-0x242E; returns D0=1 on success,
 * D0=0 if full. */
#include "pb_auto.h"

int Pb_002488(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = a5 - 0x24B0u;
    uint16_t d0 = rd16(m, a5 - 0x2430u);

    r->a[0] = a0;                                               /* 0x002488 lea -$24b0(a5),a0 */
    wr8(m, a0 + (uint32_t)(int32_t)(int16_t)d0, rd8(m, sp + 4u)); /* 0x002490 move.b 4(a7),(a0,d0.w) */
    d0 = (uint16_t)(d0 + 1u);                                   /* 0x002496 addq.w #1,d0 */
    if (d0 == 0x0080u) {                                        /* 0x002498 cmpi.w #$80,d0 */
        d0 = 0u;                                                /* 0x00249E moveq #0,d0 */
        r->d[0] = 0u;
    } else {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    }
    if (d0 == rd16(m, a5 - 0x242Eu)) {                          /* 0x0024A0 cmp.w -$242e(a5),d0 */
        r->d[0] = 0u;                                           /* 0x0024A6 moveq #0,d0 */
    } else {
        wr16(m, a5 - 0x2430u, d0);                              /* 0x0024AA move.w d0,-$2430(a5) */
        r->d[0] = 1u;                                           /* 0x0024AE moveq #1,d0 */
    }
    r->a[7] = sp + 4u;                                          /* 0x0024B0 rts */
    return 0;
}
