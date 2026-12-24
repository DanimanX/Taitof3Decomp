/* ROM 0x035062: clear A2+0x58 and wait one frame through 0x02A8A2 (yields via jsr $A86); then return D0.w = 0xFFFF when D2/D3 (distances) are within the A0+2/A0+4 limits, repeat while bit 31 of D6 is set, else D0.w = 0. */
#include "kk_auto.h"

int Kk_035062(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x03508Cu) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x03508C rts */
        r->a[7] += 4u;
        return 0;
    }

    switch (r->pc) {
    case 0x00035062u:
        goto L_035062;
    case 0x0003506Cu:                                              /* return of jsr $2a8a2.l */
        goto L_03506C;
    default:
        return -1;
    }

L_035062:
    wr16(m, r->a[2] + 0x58u, 0u);                                  /* 0x035062 clr.w $58(a2) */
    push_long(m, r, 0x0003506Cu);                                  /* 0x035066 jsr $2a8a2.l */
    /* 0x02A8A2 move.w #$1,-(a7) ; 0x02A8A6 jsr $a86.w */
    push_word(m, r, 1u);
    push_long(m, r, 0x0002A8AAu);
    r->pc = 0x00000A86u;
    return 0;

L_03506C:
    if ((uint16_t)r->d[2] <= rd16(m, r->a[0] + 2u) &&              /* 0x03506C cmp.w $2(a0),d2 ; 0x035070 bhi.w $35082 */
        (uint16_t)r->d[3] <= rd16(m, r->a[0] + 4u)) {              /* 0x035074 cmp.w $4(a0),d3 ; 0x035078 bhi.w $35082 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);                      /* 0x03507C move.w #$ffff,d0 ; 0x035080 bra.b $3508c */
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u); /* its flags: a beq / bmi after the rts reads them */
    } else {
        if ((r->d[6] & 0x80000000u) != 0u)                         /* 0x035082 btst.l #$1f,d6 */
            goto L_035062;                                         /* 0x035086 bne.w $35062 */
        r->d[0] = set_word(r->d[0], 0u);                           /* 0x03508A clr.w d0 */
        r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u); /* its flags: a beq / bmi after the rts reads them */
    }
    r->pc = 0x0003508Cu;                                           /* Stop before the return instruction. */
    return 0;
}
