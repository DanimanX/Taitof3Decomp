/* ROM 0x032BFE: AI hold loop: request action 0x1C in A2+0x58 and yield a frame through 0x02A8A2 (then repeat while D6 bit 29 is set, else go to 0x032B90). */
#include "kk_auto.h"

int Kk_032BFE(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, 0x001Cu);                             /* 0x032BFE move.w #$1c,$58(a2) */
    push_long(m, r, 0x00032C0Au);                                  /* 0x032C04 jsr $2a8a2.l */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
    /* after the yield (no capture reaches it yet, not counted): 0x032C0A beq.w $32b90 ;
     * 0x032C0E btst #$1d,d6 ; 0x032C12 beq.w $32b90 ; 0x032C16 bra.w $32bfe */
}
