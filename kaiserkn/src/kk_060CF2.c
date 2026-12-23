/* ROM 0x060CF2: save D0, spawn task id 0x002B (handler 0x064104) via Kk_000C56, then yield 1 frame per tick while bit 5 of A5+0x67C2 stays set; restore D0 and return (0x060D1C) once it clears. */
#include "kk_auto.h"

int Kk_060CF2(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x060D1Cu) {
        /* Resume at the return instruction where the preceding segment stops. */
        r->pc = rd32(m, r->a[7]);                                  /* 0x060D1C rts */
        r->a[7] += 4u;
        return 0;
    }

    switch (r->pc) {
    case 0x00060CF2u:
        goto L_060CF2;
    case 0x00060D0Eu:
        goto L_060D0E;
    default:
        return -1;
    }

L_060CF2:
    push_long(m, r, r->d[0]);                                      /* 0x060CF2 movem.l d0,-(a7) */
    push_long(m, r, 0x00064104u);                                  /* 0x060CF6 move.l #$64104,-(a7) */
    push_word(m, r, 0x002Bu);                                      /* 0x060CFC move.w #$2b,-(a7) */
    push_long(m, r, 0x00060D04u);                                  /* 0x060D00 jsr $c56.w */
    if (Kk_000C56(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                                 /* 0x060D04 addq.l #$6,a7 */

L_060D06:
    push_word(m, r, 1u);                                           /* 0x060D06 move.w #$1,-(a7) */
    push_long(m, r, 0x00060D0Eu);                                  /* 0x060D0A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_060D0E:
    r->a[7] += 2u;                                                 /* 0x060D0E addq.l #$2,a7 */
    if ((rd8(m, r->a[5] + 0x67C2u) & 0x20u) != 0u)                 /* 0x060D10 btst.b #$5,$67c2(a5) */
        goto L_060D06;                                             /* 0x060D16 bne.b $60d06 */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x060D18 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->pc = 0x00060D1Cu;                                           /* Stop before the return instruction. */
    return 0;
}
