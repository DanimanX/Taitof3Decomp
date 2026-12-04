/* ROM 0x003AA6: NOT a real instruction boundary — it is the d16 field of
 * `move.l #$01000000,(a6)` at 0x003AA0 (a data/table alias some jump reached).
 * Executed from 0x003AA6 the CPU sees: ori.b #$7C,d0 ; btst d0,d0 ;
 * ori.b #$04,d0, then the palette/scroll block initialisation that starts at
 * 0x003AB0 (clear +0x8(A6), then the three-long records at A5-0xB44 and
 * A5-0xB24), and the rts at 0x003AF0. Translated exactly as the bytes decode.
 * A6 on entry must be a writable record (SP+8 is cleared). */
#include "bb_auto.h"

int Bb_003AA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t a6 = r->a[6];
    uint8_t d0 = (uint8_t)r->d[0];

    d0 = (uint8_t)(d0 | 0x7Cu);                 /* 0x003AA6 ori.b #$7c,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    (void)(d0 & 0u);                            /* 0x003AAA btst d0,d0 (flags only) */
    d0 = (uint8_t)(d0 | 0x04u);                 /* 0x003AAC ori.b #$4,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;

    wr32(m, a6 + 8u, 0u);                       /* 0x003AB0 move.l #0,$8(a6) */

    a6 = a5 - 0xB44u;                           /* 0x003AB8 lea -$b44(a5),a6 */
    wr32(m, a6 + 0u, 0u);                       /* 0x003ABC */
    wr32(m, a6 + 4u, 0xFF000000u);              /* 0x003AC4 */
    wr32(m, a6 + 8u, 0u);                       /* 0x003ACC */

    a6 = a5 - 0xB24u;                           /* 0x003AD4 lea -$b24(a5),a6 */
    wr32(m, a6 + 0u, 0xFF000000u);              /* 0x003AD8 */
    wr32(m, a6 + 4u, 0x00400000u);              /* 0x003AE0 */
    wr32(m, a6 + 8u, 0u);                       /* 0x003AE8 */

    r->a[6] = a6;
    r->a[7] = sp + 4u;                          /* 0x003AF0 rts */
    return 0;
}
