/* ROM 0x08E820: play sound 0xAF, set object timer A4+0x28 to 0x3B, and set state (A6) to 0x08E83C. */
#include "pb_auto.h"

int Pb_08E820(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x00AFu);                       /* 0x08E820 move.w #$af, -(a7) */
    push_long(m, r, 0x0008E82Au);                   /* 0x08E824 jsr $3c72.l */
    if (Pb_003C72(m, r) != 0)
        return -1;
    r->a[7] += 2u;                                  /* 0x08E82A lea.l $2(a7), a7 */

    wr16(m, r->a[4] + 0x28u, 0x003Bu);              /* 0x08E82E move.w #$3b, $28(a4) */
    wr32(m, r->a[6], 0x0008E83Cu);                  /* 0x08E834 move.l #$8e83c, (a6) */
    r->a[7] += 4u;                                  /* 0x08E83A rts */
    return 0;
}
