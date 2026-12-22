/* ROM 0x0553F6: reset the sprites (0x0024FE, 0x002578), then wait a frame (yields) */
#include "kk_auto.h"

/* ROM 0x0024FE: clear the character layer 0x611000 and its line scroll */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{

    r->a[0] = 0x00611000u;                                             /* 0x0024FE lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                             /* 0x002504 move.l #$1000, d1 */
    push_long(m, r, 0x00002510u);                                      /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A200u;                                             /* 0x002510 lea.l $62a200.l, a0 */
    r->d[1] = 0x00000200u;                                             /* 0x002516 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                              /* 0x00251C move.w #$3f, d0 */
    { const uint32_t ret = rd32(m, r->a[7]); if (Kk_001FC6(m, r) < 0) return -1; r->pc = ret; return 0; } /* 0x002520 jmp $1fc6.l */
}


int Kk_0553F6(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x000553F6u: goto L_0553F6;
    case 0x0005540Au: goto L_05540A;
    case 0x00055402u: goto L_055402;
    default: goto L_0553F6;
    }

L_0553F6:
    push_long(m, r, 0x000553FCu);                                      /* 0x0553F6 jsr $24fe.l */
    if (sKk_0024FE(m, r) < 0) return -1;
    push_long(m, r, 0x00055402u);                                      /* 0x0553FC jsr $2578.l */
    if (Kk_002578(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_055402:
    push_word(m, r, 0x0001u);                                          /* 0x055402 move.w #$1, -(a7) */
    push_long(m, r, 0x0005540Au);                                      /* 0x055406 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05540A:
    r->a[7] += 2u;                                                     /* 0x05540A addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x05540C rts  */
    return 0;
}
