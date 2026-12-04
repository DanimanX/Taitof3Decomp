/* ROM 0x0EE83C: load the tile coordinates (word +0xC = row, word +0xE =
 * column) from the record at A6 and set the text cursor A5-0x78A8 from them
 * with 0x0EE84E. D1 is saved on the stack and restored. */
#include "bb_auto.h"

int Bb_0EE83C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry_sp = r->a[7];

    push_long(m, r, r->d[1]);                   /* 0x0EE83C move.l d1,-(a7) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[6] + 0x0Cu); /* 0x0EE83E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[6] + 0x0Eu); /* 0x0EE842 */
    push_long(m, r, 0x000EE84Au);               /* 0x0EE846 bsr.w 0x0EE84E */
    Bb_0EE84E(m, r);
    r->d[1] = rd32(m, r->a[7]);                 /* 0x0EE84A move.l (a7)+,d1 */
    r->a[7] = entry_sp + 4u;                    /* 0x0EE84C rts */
    return 0;
}
