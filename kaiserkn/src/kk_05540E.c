/* ROM 0x05540E: music 0x214 and fade 3, then wait 2 frames (yields) */
#include "kk_auto.h"

int Kk_05540E(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0005540Eu: goto L_05540E;
    case 0x0005542Au: goto L_05542A;
    case 0x00055422u: goto L_055422;
    default: goto L_05540E;
    }

L_05540E:
    r->d[0] = set_word(r->d[0], 0x0214u);                              /* 0x05540E move.w #$214, d0 */
    push_long(m, r, 0x00055418u);                                      /* 0x055412 jsr $48196.l */
    if (Kk_048196(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], 0x0003u);                              /* 0x055418 move.w #$3, d0 */
    push_long(m, r, 0x00055422u);                                      /* 0x05541C jsr $5fd28.l */
    if (Kk_05FD28(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_055422:
    push_word(m, r, 0x0002u);                                          /* 0x055422 move.w #$2, -(a7) */
    push_long(m, r, 0x0005542Au);                                      /* 0x055426 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05542A:
    r->a[7] += 2u;                                                     /* 0x05542A addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05542C rts  */
    return 0;
}
