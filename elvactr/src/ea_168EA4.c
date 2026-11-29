/* ROM 0x168EA4: mode-gated one-shot — when the word at A5-0x6104 (0x401EFC)
 * equals 5, store word 0x000E into the object field A4+0x96; otherwise nothing.
 *
 *   168EA4  cmpi.w   #$5,-$6104(a5)   ; 0x9EFC(a5) = 0x401EFC
 *   168EAA  bne.b    $168EB2
 *   168EAC  move.w   #$e,$96(a4)
 *   168EB2  rts
 *
 * No register is modified; the rts pops the return address (SP += 4). */
#include "ea_auto.h"

int Ea_168EA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x6104u) == 5u) {              /* 0x168EA4 cmpi.w #5 */
        wr16(m, a4 + 0x96u, 0x000Eu);               /* 0x168EAC move.w #$e,$96(a4) */
    }

    r->a[7] += 4u;                                  /* 0x168EB2 rts */
    return 0;
}
