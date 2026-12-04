/* ROM 0x0F4E30: debug-console reset/flush: queue 0xE1 then 0xFF through the
 * 0x0F4F8A ring, then pump 0x0F4EF6 (send one queued byte) until the ring is
 * empty. */
#include "bb_auto.h"

int Bb_0F4E30(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                             /* 0x0F4E30 move.b #$e1,-(a7) */
    wr8(m, r->a[7], 0xE1u);
    push_long(m, r, 0x000F4E38u);              /* 0x0F4E34 bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E38 addq.l #2,a7 */
    r->a[7] -= 2u;                             /* 0x0F4E3A move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000F4E42u);              /* 0x0F4E3E bsr.w 0x0F4F8A */
    Bb_0F4F8A(m, r);
    r->a[7] += 2u;                             /* 0x0F4E42 addq.l #2,a7 */
    for (;;) {                                 /* 0x0F4E44 bsr.w 0x0F4EF6 */
        push_long(m, r, 0x000F4E48u);
        Bb_0F4EF6(m, r);
        if (r->d[0] != 0u)                     /* 0x0F4E48 tst.l d0 ; beq */
            break;
    }
    r->a[7] += 4u;                             /* 0x0F4E4C rts */
    return 0;
}
