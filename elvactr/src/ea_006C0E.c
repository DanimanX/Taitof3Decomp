/* ROM 0x006C0E: clear the 8 KiB text layer at 0x61C000 (0x800 longs) and the
 * four A5 text-cursor fields that go with it:
 *
 *   006C0E  movem.l d0-d1/a0,-(a7)
 *   006C12  lea.l $61c000.l,a0
 *   006C18  move.w #$7ff,d0 ; moveq #0,d1
 *   006C1E  move.l d1,(a0)+ ; dbra d0,$6c1e   (0x800 iterations)
 *   006C24  move.w d1,-$7ef2(a5)  (0x40010E)
 *   006C28  move.w d1,-$7eee(a5)  (0x400112)
 *   006C2C  move.l d1,-$7eca(a5)  (0x400136)
 *   006C30  move.w d1,-$7ec6(a5)  (0x40013A)
 *   006C34  movem.l (a7)+,d0-d1/a0 ; rts
 *
 * The movem restores D0/D1/A0 to their entry values; only the text RAM and the
 * four A5 cursors change. */
#include "ea_auto.h"

int Ea_006C0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t i;

    /* 0x006C0E movem.l d0-d1/a0,-(a7) */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, a0);

    /* 0x006C12..0x006C20: 0x800 long clears of the text layer */
    a0 = 0x0061C000u;
    d0 = set_word(d0, 0x07FFu);
    d1 = 0u;
    for (i = 0; i < 0x800u; i++) {
        wr32(m, a0, d1);
        a0 += 4u;
    }

    /* 0x006C24..0x006C30: the cursors that point into that layer */
    wr16(m, a5 - 0x7EF2u, (uint16_t)d1);           /* 0x40010E */
    wr16(m, a5 - 0x7EEEu, (uint16_t)d1);           /* 0x400112 */
    wr32(m, a5 - 0x7ECAu, d1);                     /* 0x400136 */
    wr16(m, a5 - 0x7EC6u, (uint16_t)d1);           /* 0x40013A */

    /* 0x006C34 movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                             /* rts pops the return address */
    return 0;
}
