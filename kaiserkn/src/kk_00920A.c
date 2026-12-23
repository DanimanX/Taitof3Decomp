/* ROM 0x00920A: fill 4 x 4 tiles at A0 with D0 (nothing refers to it) */
#include "kk_auto.h"

int Kk_00920A(const f3mem_t *m, f3regs_t *r)
{

    push_long(m, r, r->a[0]);                                          /* 0x00920A move.l a0, -(a7) */
    r->d[7] = set_word(r->d[7], 0x0003u);                              /* 0x00920C move.w #$3, d7 */
L_009210:
    r->d[6] = set_word(r->d[6], 0x0003u);                              /* 0x009210 move.w #$3, d6 */
L_009214:
    wr16(m, r->a[0], (uint16_t)r->d[0]);                               /* 0x009214 move.w d0, (a0)+ */
    r->a[0] += 2u;
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));             /* 0x009216 dbra d6, $9214 */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_009214;
    r->a[0] += 0x78u;                                                  /* 0x00921A lea.l $78(a0), a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));             /* 0x00921E dbra d7, $9210 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_009210;
    r->a[0] = rd32(m, r->a[7]);                                        /* 0x009222 movea.l (a7)+, a0 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                           /* 0x009224 rts  */
    return 0;
}
