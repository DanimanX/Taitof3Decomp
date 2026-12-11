/* ROM 0x0A681C: when (A2-0x64).w == 0, queue two palette fade-to-target blocks (0x4884 and 0x2004, 0x1E entries at 0x0A6BAE) via 0x002CCA and one fade-down (0x2084) via 0x002D44. */
#include "gl_auto.h"

int Gl_0A681C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t flag = rd16(m, r->a[2] - 0x64u);      /* 0x0A681C move.w -$64(a2), d0 */

    r->d[0] = set_word(r->d[0], flag);
    if (flag == 0u) {                              /* 0x0A6820 bne.b $a6864 */
        r->d[1] = set_word(r->d[1], 0x001Eu);      /* 0x0A6822 move.w #$1e, d1 */
        r->d[2] = set_word(r->d[2], 0x0004u);      /* 0x0A6826 move.w #$4, d2 */
        r->d[0] = set_word(r->d[0], 0x4884u);      /* 0x0A682A move.w #$4884, d0 */
        r->a[0] = 0x000A6BAEu;                     /* 0x0A682E lea.l $a6bae.l, a0 */
        push_long(m, r, 0x000A683Au);              /* 0x0A6834 jsr $2cca.l */
        if (Gl_002CCA(m, r) < 0)
            return -1;

        r->d[1] = set_word(r->d[1], 0x001Eu);      /* 0x0A683A move.w #$1e, d1 */
        r->d[2] = set_word(r->d[2], 0x0004u);      /* 0x0A683E move.w #$4, d2 */
        r->d[0] = set_word(r->d[0], 0x2004u);      /* 0x0A6842 move.w #$2004, d0 */
        r->a[0] = 0x000A6BAEu;                     /* 0x0A6846 lea.l $a6bae.l, a0 */
        push_long(m, r, 0x000A6852u);              /* 0x0A684C jsr $2cca.l */
        if (Gl_002CCA(m, r) < 0)
            return -1;

        r->d[1] = set_word(r->d[1], 0x001Eu);      /* 0x0A6852 move.w #$1e, d1 */
        r->d[2] = set_word(r->d[2], 0x0004u);      /* 0x0A6856 move.w #$4, d2 */
        r->d[0] = set_word(r->d[0], 0x2084u);      /* 0x0A685A move.w #$2084, d0 */
        push_long(m, r, 0x000A6864u);              /* 0x0A685E jsr $2d44.l */
        if (Gl_002D44(m, r) < 0)
            return -1;
    }

    r->a[7] += 4u;                                 /* 0x0A6864 rts */
    return 0;
}
