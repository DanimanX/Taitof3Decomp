/* ROM 0x05FC48: one frame, then D0.b = 0xFF: no new button of the player D7; a new button gives D0.w - 1 with D0.b = 0 (nothing refers to it) */
#include "kk_auto.h"



int Kk_05FC48(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0005FC48u: goto L_05FC48;
    case 0x0005FC50u: goto L_05FC50;
    default: return -1;
    }

L_05FC48:
    push_word(m, r, 0x0001u);                                          /* 0x05FC48 move.w #$1, -(a7) */
    push_long(m, r, 0x0005FC50u);                                      /* 0x05FC4C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05FC50:
    r->a[7] += 2u;                                                     /* 0x05FC50 addq.l #$2, a7 */
    push_long(m, r, 0x0005FC56u);                                      /* 0x05FC52..0x05FC56 jsr $5fce4(pc) ; bmi.w $5fc5c */
    r->pc = 0x0005FCE4u;
    if (Kk_05FCE4(m, r) < 0) return -1;
    if ((int8_t)((uint8_t)r->d[0]) < 0) goto L_05FC5C;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0001u)); /* 0x05FC5A subq.w #$1, d0 */
L_05FC5C:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05FC5C rts  */
    return 0;
}
