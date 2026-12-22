/* ROM 0x068C9C: draw two consecutive animation slots. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_068C9C(const f3mem_t *m, f3regs_t *r)
{
    r->d[5] = set_word(r->d[5], 0x0001u);                        /* 0x068C9C move.w #$1, d5 */
L_068CA0:
    for (int j = 4; j >= 0; --j) push_long(m, r, r->d[j]);       /* 0x068CA0 movem.l d0-d4, -(a7) */
    r->d[1] = set_word(r->d[1], 0xFFFFu);                        /* 0x068CA4 move.w #$ffff, d1 */
    push_long(m, r, 0x00068CAEu);                                /* 0x068CA8 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) return -1;
    for (int j = 0; j <= 4; ++j) {                               /* 0x068CAE movem.l (a7)+, d0-d4 */
        r->d[j] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }
    r->d[0] += 0x00010001u;                                      /* 0x068CB2 addi.l #$10001, d0 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));       /* 0x068CB8 dbra d5, $68ca0 */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L_068CA0;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;           /* 0x068CBC rts  */
}
