/* ROM 0x003C3E: copy two words from the (A3)+ stream into A4+0x76 / A4+0x78,
 * then stash the advanced A3 pointer at A4+0x1C (the branch tail at 0x003DBE):
 *
 *   003C3E  move.w (A3)+,$76(A4)     ; word 0 from the ROM stream
 *   003C42  move.w (A3)+,$78(A4)     ; word 1
 *   003C46  bra.w  0x003DBE          ; tail, not a call
 *   003DBE  move.l A3,$1C(A4)        ; A3 now points past both words
 *   003DC2  rts
 *
 * Only those three Work RAM fields change; A3 advances by 4 and every other
 * register, plus the stack, is left exactly as it came in. */
#include "ea_auto.h"

int Ea_003C3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x76u, rd16(m, a3));   /* 0x003C3E move.w (A3)+,$76(A4) */
    a3 += 2u;
    wr16(m, a4 + 0x78u, rd16(m, a3));   /* 0x003C42 move.w (A3)+,$78(A4) */
    a3 += 2u;

    wr32(m, a4 + 0x1Cu, a3);            /* 0x003DBE move.l A3,$1C(A4) (bra tail) */
    r->a[3] = a3;
    r->a[7] += 4u;                      /* 0x003DC2 rts pops the return address */
    return 0;
}
