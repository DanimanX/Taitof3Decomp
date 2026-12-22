/* ROM 0x065E20: launch task 3 and wait. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_065E20(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x065E20u: goto L_065E20;
    case 0x065E44u: goto L_065E44;
    case 0x065E4Eu: goto L_065E4E;
    default: return -1;
    }
L_065E20:
    push_word(m, r, (uint16_t)r->d[0]);                          /* 0x065E20 move.w d0, -(a7) */
    push_word(m, r, 0x00000005u);                                /* 0x065E22 move.w #$5, -(a7) */
    push_long(m, r, 0x00065E2Au);                                /* 0x065E26 jsr $c4c.w */
    if (Kk_000C4C(m, r) < 0) return -1;
    r->a[7] += 2u;                                               /* 0x065E2A addq.l #$2, a7 */
    push_long(m, r, 0x00065E54u);                                /* 0x065E2C move.l #$65e54, -(a7) */
    push_word(m, r, 0x00000003u);                                /* 0x065E32 move.w #$3, -(a7) */
    push_long(m, r, 0x00065E3Au);                                /* 0x065E36 jsr $c56.w */
    if (Kk_000C56(m, r) < 0) return -1;
    r->a[7] += 6u;                                               /* 0x065E3A addq.l #$6, a7 */
    push_word(m, r, 0x00000001u);                                /* 0x065E3C move.w #$1, -(a7) */
    push_long(m, r, 0x00065E44u);                                /* 0x065E40 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_065E44:
    r->a[7] += 2u;                                               /* 0x065E44 addq.l #$2, a7 */
L_065E46:
    push_word(m, r, 0x00000001u);                                /* 0x065E46 move.w #$1, -(a7) */
    push_long(m, r, 0x00065E4Eu);                                /* 0x065E4A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_065E4E:
    r->a[7] += 2u;                                               /* 0x065E4E addq.l #$2, a7 */
    goto L_065E46;                                               /* 0x065E50 bra.w $65e46 */
}
