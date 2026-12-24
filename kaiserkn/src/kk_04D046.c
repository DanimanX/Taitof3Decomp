/* ROM 0x04D046: queue a palette upload (D0.w colors, A0 to A1), waiting a frame while the queue is full (yields; resumes at 0x04D05A) */
#include "kk_auto.h"

int Kk_04D046(const f3mem_t *m, f3regs_t *r)
{

    switch (r->pc) {
    case 0x0004D05Au: goto L_04D05A;
    default: goto L_04D046;
    }

L_04D046:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04D046 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                   /* 0x04D048 clr.w d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x04D04A swap d0 */
L_04D04C:
    push_long(m, r, 0x0004D050u);                                      /* 0x04D04C..0x04D050 jsr $2cc2.w ; beq.b $4d05e */
    if (Kk_002CC2(m, r) < 0) return -1;
    if (r->d[1] == 0u) goto L_04D05E;
    push_word(m, r, 0x0001u);                                          /* 0x04D052 move.w #$1, -(a7) */
    push_long(m, r, 0x0004D05Au);                                      /* 0x04D056 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_04D05A:
    r->a[7] += 2u;                                                     /* 0x04D05A addq.l #$2, a7 */
    goto L_04D04C;                                                     /* 0x04D05C bra.b $4d04c */
L_04D05E:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x04D05E rts  */
    return 0;
}
