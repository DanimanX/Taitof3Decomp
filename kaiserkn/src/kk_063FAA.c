/* ROM 0x063FAA: rotate three longwords each frame. Verified by injecting entries and resumes. */
#include "kk_auto.h"

int Kk_063FAA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x063F9Au:
        r->d[0] = set_word(r->d[0], 0); /* 0x063F9A */
        r->a[0] = 0x00440000u + 0xE80u + 0x68u; /* 0x063F9C..0x063FA6 */
        goto L_063FAA;
    case 0x063FAAu: goto L_063FAA;
    case 0x063FC2u: goto L_063FC2;
    default: return -1;
    }
L_063FAA:
    r->d[1] = rd32(m, r->a[0] + 8u);                             /* 0x063FAA move.l $8(a0), d1 */
    wr32(m, r->a[0] + 8u, rd32(m, r->a[0] + 4u));                /* 0x063FAE move.l $4(a0), $8(a0) */
    wr32(m, r->a[0] + 4u, rd32(m, r->a[0]));                     /* 0x063FB4 move.l (a0), $4(a0) */
    wr32(m, r->a[0], r->d[1]);                                   /* 0x063FB8 move.l d1, (a0) */
    push_word(m, r, 0x00000001u);                                /* 0x063FBA move.w #$1, -(a7) */
    push_long(m, r, 0x00063FC2u);                                /* 0x063FBE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_063FC2:
    r->a[7] += 2u;                                               /* 0x063FC2 addq.l #$2, a7 */
    goto L_063FAA;                                               /* 0x063FC4 bra.b $63faa */
}
