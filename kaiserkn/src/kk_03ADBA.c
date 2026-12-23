/* ROM 0x03ADBA: AI wait loop: while the opponent's status word (D6) has bit 31 set, clears the fighter's command word A2+0x58 and yields 1 frame via 0x02A8A2 (jsr $A86); otherwise jumps to 0x03A03E. */
#include "kk_auto.h"

int Kk_03ADBA(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x03ADCCu) goto wait_again;        /* 0x03ADCC bra.b */
    if (r->pc != 0x0003ADBAu) {
        return -1;
    }

wait_again:
    if ((r->d[6] & 0x80000000u) == 0u) {              /* 0x03ADBA btst #$1f,d6 ; 0x03ADBE beq.w $3a03e */
        r->pc = 0x0003A03Eu;
        return 0;
    }

    wr16(m, r->a[2] + 0x58u, 0x0000u);                /* 0x03ADC2 clr.w $58(a2) */

    /* 0x03ADC6 jsr $2a8a2.l ; its first two instructions (0x02A8A2 move.w #1,-(a7) ;
     * 0x02A8A6 jsr $a86.w) yield; the task resumes at 0x02A8AA, inside the callee,
     * and only later comes back to the loop branch. */
    push_long(m, r, 0x0003ADCCu);
    push_word(m, r, 0x0001u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x00000A86u;
    return 0;
}
