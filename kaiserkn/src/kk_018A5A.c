/* ROM 0x018A5A: set D6=0x16, pop D0, call Kk_0076F0 and Kk_007722, set A2+0x5A to 0x24 if D0.w > 0x3E else 0x1A, and tail-jump to 0x005BF0. */
#include "kk_auto.h"

int Kk_018A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x018A5Cu) goto L_018A5C;
    r->d[6] = 0x16u;                                               /* 0x018A5A moveq #$16, d6 */
L_018A5C:
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x018A5C movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00018A64u);                                  /* 0x018A60 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00018A68u);                                  /* 0x018A64 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x003E) {                     /* 0x018A68..0x018A6C cmpi.w #$3e, d0 ; ble.b $18a78 */
        wr16(m, a2 + 0x5Au, 0x0024u);                              /* 0x018A6E move.w #$24, $5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Au);                              /* 0x018A78 move.w #$1a, $5a(a2) */
    }
    r->pc = 0x00005BF0u;                                           /* 0x018A74/0x018A7E jmp $5bf0.w */
    return 0;
}
