/* ROM 0x06EC64: step active display pairs each frame. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_06EC64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int negative;
    switch (r->pc) {
    case 0x06EC64u: goto L_06EC64;
    case 0x06EC8Au: goto L_06EC8A;
    default: return -1;
    }
L_06EC64:
    negative = (int8_t)rd8(m, a5 + 0x6A82u) < 0;                 /* 0x06EC64 tst.b $6a82(a5) */
    if (negative) goto L_06EC74;                                 /* 0x06EC68 bmi.w $6ec74 */
    push_long(m, r, 0x0006EC70u);                                /* 0x06EC6C jsr $6ecea(pc) */
    if (Kk_06ECEA(m, r) < 0) return -1;
    push_long(m, r, 0x0006EC74u);                                /* 0x06EC70 jsr $6ecfc(pc) */
    if (Kk_06ECFC(m, r) < 0) return -1;
L_06EC74:
    negative = (int8_t)rd8(m, a5 + 0x6A84u) < 0;                 /* 0x06EC74 tst.b $6a84(a5) */
    if (negative) goto L_06EC82;                                 /* 0x06EC78 bmi.b $6ec82 */
    push_long(m, r, 0x0006EC7Eu);                                /* 0x06EC7A jsr $6ed20(pc) */
    if (Kk_06ED20(m, r) < 0) return -1;
    push_long(m, r, 0x0006EC82u);                                /* 0x06EC7E jsr $6ed32(pc) */
    if (Kk_06ED32(m, r) < 0) return -1;
L_06EC82:
    push_word(m, r, 0x00000001u);                                /* 0x06EC82 move.w #$1, -(a7) */
    push_long(m, r, 0x0006EC8Au);                                /* 0x06EC86 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_06EC8A:
    r->a[7] += 2u;                                               /* 0x06EC8A addq.l #$2, a7 */
    goto L_06EC64;                                               /* 0x06EC8C bra.w $6ec64 */
}
