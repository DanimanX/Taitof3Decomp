/* ROM 0x03305E: AI/fighter wait loop checking A3+0x5A against 0x0F and yielding via 0x02A8A2 (jsr $A86); follow-up attack sequence at 0x03307A is not reached by captures. */
#include "kk_auto.h"

int Kk_03305E(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x03305Eu) {
        return -1;
    }

    if ((int16_t)rd16(m, r->a[3] + 0x5Au) < 0x000F) {              /* 0x03305E..0x033064 cmpi.w #$f,$5a(a3) ; bge.w $3307a */
        push_long(m, r, 0x0003306Eu);                              /* 0x033068 jsr $2a8a2.l */
        push_word(m, r, 0x0001u);                                  /* 0x02A8A2 move.w #$1,-(a7) */
        push_long(m, r, 0x0002A8AAu);                              /* 0x02A8A6 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    /* 0x03307A..0x0330D4 (no capture reaches it yet) */
    return -1;
}
