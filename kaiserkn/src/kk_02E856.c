/* ROM 0x02E856: CPU-fighter AI task entry: pop the fighter object into A2, init it (0x02A522), install the
 * AI handler vectors 0x02EF0C/0x02EEC6/0x02ED6C/0x02ED6C at A2+0x100..0x10C, clear A2+0x11E, then wait
 * frames (0x02A596 -> 0x02A8A2 -> jsr $A86) until the round-start flag A5+0x13A2 is set; afterwards saves
 * SP at A2+0x120 and falls into the AI loop 0x02E88C. The verified segment ends at the first frame yield. */
#include "kk_auto.h"

int Kk_02E856(const f3mem_t *m, f3regs_t *r)
{
    r->a[2] = rd32(m, r->a[7]);                                    /* 0x02E856 movea.l (a7)+,a2 */
    r->a[7] += 4u;

    push_long(m, r, 0x0002E85Eu);                                  /* 0x02E858 jsr $2a522.l */
    if (Kk_02A522(m, r) < 0) {
        return -1;
    }

    wr32(m, r->a[2] + 0x100u, 0x0002EF0Cu);                        /* 0x02E85E move.l #$2ef0c,$100(a2) */
    wr32(m, r->a[2] + 0x104u, 0x0002EEC6u);                        /* 0x02E866 move.l #$2eec6,$104(a2) */
    wr32(m, r->a[2] + 0x108u, 0x0002ED6Cu);                        /* 0x02E86E move.l #$2ed6c,$108(a2) */
    wr32(m, r->a[2] + 0x10Cu, 0x0002ED6Cu);                        /* 0x02E876 move.l #$2ed6c,$10c(a2) */
    wr16(m, r->a[2] + 0x11Eu, 0u);                                 /* 0x02E87E clr.w $11e(a2) */

    /* ROM 0x02A596: wait-for-round-start loop: jsr 0x02A8A2 (yields one frame), until A5+0x13A2 != 0 */
    push_long(m, r, 0x0002E888u);                                  /* 0x02E882 jsr $2a596.l */
    push_long(m, r, 0x0002A59Au);                                  /* 0x02A596 jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w (frame yield) */
    r->pc = 0x00000A86u;
    return 0;
}
