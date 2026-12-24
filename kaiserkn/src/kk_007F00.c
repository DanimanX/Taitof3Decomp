/* ROM 0x007F00: pop word arg, call 0x096ED4 with *(A1), copy ROM word 0x10DCB8 to A5+0x27DC, set D6.w=0x8500 and D0.w=*(A1), call Kk_002370, and stop at 0x007EB4 rts. */
#include "kk_auto.h"

int Kk_007F00(const f3mem_t *m, f3regs_t *r)
{
    uint16_t id = rd16(m, r->a[1]);

    r->a[7] += 2u;                                                 /* 0x007F00 addq.l #$2, a7 */
    push_word(m, r, id);                                           /* 0x007F02 move.w (a1), -(a7) */
    push_long(m, r, 0x00007F0Au);                                  /* 0x007F04 jsr $96ed4.l */
    if (Kk_096ED4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 2u;                                                 /* 0x007F0A addq.l #$2, a7 */
    wr16(m, r->a[5] + 0x27DCu, rd16(m, 0x0010DCB8u));              /* 0x007F0C move.w $10dcb8.l, $27dc(a5) */

    /* ROM 0x007EA8: load D6.w=0x8500, D0.w=*(A1), and call Kk_002370 to format 4 hex digits before A0. */
    r->d[6] = set_word(r->d[6], 0x8500u);                          /* 0x007F14 bra.b $7ea8 ; 0x007EA8 move.w #$8500, d6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                 /* 0x007EAC move.w (a1), d0 */
    push_long(m, r, 0x00007EB4u);                                  /* 0x007EAE jsr $2370.l */
    if (Kk_002370(m, r) < 0) {
        return -1;
    }
    return 0;                                                      /* exits at 0x007EB4 rts (stack untouched) */
}
