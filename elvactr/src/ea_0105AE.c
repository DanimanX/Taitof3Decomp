/* ROM 0x0105AE: per-frame boot gate + status text refresh. Calls 0x010684
 * (fatal-error gate, normally falls straight through) and then 0x0105B8,
 * which rewrites the text cell at 0x61CE3C/0x61CE4A ("FREE PLAY" / blanks +
 * "ENJOY    " / "CREDIT"+hex field). Both callees return normally on the
 * non-fatal path; the rts pops the caller's return address.
 *
 *   0105AE  bsr.w 0x10684
 *   0105B2  bsr.w 0x105B8
 *   0105B6  rts
 *
 * Both callees are already translated (elvactr/src/ea_010684.c and
 * elvactr/src/ea_0105B8.c) and each pops its own return address. */
#include "ea_auto.h"

int Ea_0105AE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0105B2u);                     /* 0x0105AE bsr.w $10684 */
    Ea_010684(m, r);

    push_long(m, r, 0x0105B6u);                     /* 0x0105B2 bsr.w $105B8 */
    Ea_0105B8(m, r);

    r->a[7] += 4u;                                  /* 0x0105B6 rts pops the PC */
    return 0;
}
