/* ROM 0x0103CA: fighter action dispatcher: clear $1A(A2), clear bit 2 of $1(A2), then jump through the word table at 0x0103E2 indexed by action $58(A2) (exit at the handler PC). */
#include "kk_auto.h"

int Kk_0103CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t w;

    if (r->pc == 0x0103D4u) goto L_0103D4;                         /* the states come back here (bra/bpl) */

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x0103CA clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x0103CE bclr.b #$2, $1(a2) */
L_0103D4:
    w = rd16(m, a2 + 0x58u);                                       /* 0x0103D4 move.w $58(a2), d0 */
    w = (uint16_t)(w + w);                                         /* 0x0103D8 add.w d0, d0 */
    w = rd16(m, 0x0103E2u + (uint32_t)(int32_t)(int16_t)w);        /* 0x0103DA move.w $103e2(pc, d0.w), d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->pc = 0x0103E2u + (uint32_t)(int32_t)(int16_t)w;             /* 0x0103DE jmp $103e2(pc, d0.w) */
    /* three states of the table are only a jump to a shared move */
    if (r->pc == 0x0105B4u) r->pc = 0x005946u;                     /* 0x0105B4 jmp $5946.w */
    else if (r->pc == 0x0105B8u) r->pc = 0x005960u;                /* 0x0105B8 jmp $5960.w */
    else if (r->pc == 0x0105BCu) r->pc = 0x00597Au;                /* 0x0105BC jmp $597a.w */
    return 0;
}
