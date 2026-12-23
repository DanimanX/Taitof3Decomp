/* ROM 0x039030: AI action "back off to distance 0xE0 for at most 0x3C frames": if |D2.w| >= 0xE0 already, go back to the decision loop at 0x038EBA; else hold action 2 (A2+0x58) and yield one frame inside 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

int Kk_039030(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w;

    if (r->pc == 0x039040u) goto L_039040;                           /* back from the call, which yielded */
    r->d[0] = 0x003C00E0u;                                         /* 0x039030..0x039036 move.w #$3c, d0 ; swap d0 ; move.w #$e0, d0 */
    push_long(m, r, 0x00039040u);                                  /* 0x03903A jsr $2ac20.l */

    d2w = (uint16_t)r->d[2];
    if ((int16_t)d2w < 0) {                                        /* 0x02AC20..0x02AC22 tst.w d2 ; bpl.b $2ac26 */
        d2w = (uint16_t)(0u - d2w);                                /* 0x02AC24 neg.w d2 */
        r->d[2] = set_word(r->d[2], d2w);
    }
    if (d2w >= 0x00E0u) {                                          /* 0x02AC26..0x02AC28 cmp.w d0, d2 ; bcc.w $2a516 */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x02A516 moveq #$ff, d0 */
        r->a[7] += 4u;                                             /* 0x02A518 rts */
L_039040:
        r->pc = 0x00038EBAu;                                       /* 0x039040 bra.w $38eba */
        return 0;
    }

    /* 0x02ABB0..0x02ABB4 cmp.w d0, d2 ; bhi ; beq: never taken here, d2 < d0 */
    r->d[0] = 0x00E0003Cu;                                         /* 0x02ABB8 swap d0 */
    push_long(m, r, r->d[0]);                                      /* 0x02ABBA move.l d0, -(a7) */
    wr16(m, r->a[2] + 0x58u, 0x0002u);                             /* 0x02ABBC move.w #$2, $58(a2) */
    push_long(m, r, 0x0002ABC6u);                                  /* 0x02ABC2 jsr $2a8a2(pc) */
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
