/* ROM 0x15A260: two 0x1338 random draws combined into one 32-bit value,
 * (first << 16) | second, returned in D0; D1 is saved and restored.
 *
 *   15A260  movem.l d1,-(a7)
 *   15A264  jsr $1338.l ; move.w d0,d1 ; swap d1 ; clr.w d1
 *   15A270  jsr $1338.l ; andi.l #$ffff,d0 ; or.l d1,d0
 *   15A27E  movem.l (a7)+,d1 ; rts
 *
 * Only D0 changes. */
#include "ea_auto.h"

int Ea_15A260(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    push_long(m, r, r->d[1]);                       /* 0x15A260 movem.l d1,-(a7) */

    push_long(m, r, 0x15A26Au);                     /* 0x15A264 jsr 0x1338 */
    (void)Ea_001338(m, r);
    r->d[1] = (r->d[0] & 0x0000FFFFu) << 16;        /* 0x15A26A..0x15A26E */

    push_long(m, r, 0x15A276u);                     /* 0x15A270 jsr 0x1338 */
    (void)Ea_001338(m, r);
    r->d[0] = (r->d[0] & 0x0000FFFFu) | r->d[1];    /* 0x15A276..0x15A27C */

    r->d[1] = rd32(m, sp - 4u);                     /* 0x15A27E movem.l (a7)+,d1 */
    r->a[7] = sp + 4u;                              /* 0x15A282 rts */
    return 0;
}
