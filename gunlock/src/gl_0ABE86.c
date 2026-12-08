/* ROM 0x0ABE86: spawn two objects via Gl_002CCA (0x002CCA): object $2384 from the
 * table at $AC0A6, then object $2404 from the table at $AC38E, both with D1=$1E
 * and D2=8 (moveq is a LONG op, so it clears the whole data register). */
#include "gl_auto.h"

int Gl_0ABE86(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0ABE86 move.w #$2384,d0  (word op: high word of D0 kept) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2384u;
    /* 0x0ABE8A moveq #$1e,d1    (long op: whole register = $0000001E) */
    r->d[1] = 0x0000001Eu;
    /* 0x0ABE8C moveq #$8,d2     (long op: whole register = $00000008) */
    r->d[2] = 0x00000008u;
    /* 0x0ABE8E lea.l $ac0a6.l,a0 */
    r->a[0] = 0x000AC0A6u;

    /* 0x0ABE94 jsr $2cca.l */
    push_long(m, r, 0x0ABE9Au);
    Gl_002CCA(m, r);

    /* 0x0ABE9A move.w #$2404,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x2404u;
    /* 0x0ABE9E moveq #$1e,d1 */
    r->d[1] = 0x0000001Eu;
    /* 0x0ABEA0 moveq #$8,d2 */
    r->d[2] = 0x00000008u;
    /* 0x0ABEA2 lea.l $ac38e.l,a0 */
    r->a[0] = 0x000AC38Eu;

    /* 0x0ABEA8 jsr $2cca.l */
    push_long(m, r, 0x0ABEAEu);
    Gl_002CCA(m, r);

    /* 0x0ABEAE rts */
    r->a[7] += 4u;
    return 0;
}
