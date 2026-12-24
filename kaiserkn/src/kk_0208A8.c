/* ROM 0x0208A8: task: play a timed sound/command script (table at 0x02095A, one entry per frame), ending at the negative terminator. */
#include "kk_auto.h"

int Kk_0208A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;
    uint16_t v;

    if (r->pc == 0x0208ACu) goto L_0208AC;
    if (r->pc == 0x0208E6u) goto L_0208E6;
    if (r->pc != 0x0208A8u) return -1;

    r->a[3] = 0x0002095Au;                             /* 0x0208A8 */
L_0208AC:
    r->a[2] = rd32(m, r->a[7]);                        /* 0x0208AC */
    r->a[7] += 4u;
    a2 = r->a[2];
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u));     /* 0x0208AE */
    r->d[3] = set_word(r->d[3], rd16(m, a2 + 8u));     /* 0x0208B2 */
    r->d[4] = 0x0Eu;                                   /* 0x0208B6 */
    r->d[5] = set_word(r->d[5], rd16(m, a2 + 0x12u) | rd16(m, a2 + 0x0Cu)); /* 0x0208B8 */
    r->d[7] = 0u;                                      /* 0x0208C0 */

L_0208C2:
    v = (uint16_t)((uint16_t)r->d[7] * 2u);            /* 0x0208C2 */
    v = rd16(m, r->a[3] + (uint32_t)(int32_t)(int16_t)v); /* 0x0208C6 */
    r->d[0] = set_word(r->d[0], v);
    if (v & 0x8000u) {                                 /* 0x0208CA bmi */
        push_long(m, r, 0x000208F8u);                  /* 0x0208F4 jsr $cfe.w (task ends) */
        r->a[6] = rd32(m, 0x0040E162u);                /* 0x000CFE */
        wr16(m, r->a[6] - 2u, 0u);                     /* 0x000D04 */
        r->pc = 0x000A92u;
        return 0;
    }
    if (v != 0u) {                                     /* 0x0208CC beq */
        r->d[0] = set_word(r->d[0], v + 0x12B0u);      /* 0x0208CE */
        push_long(m, r, r->d[5]);                      /* 0x0208D2 movem.l d2-d5 */
        push_long(m, r, r->d[4]);
        push_long(m, r, r->d[3]);
        push_long(m, r, r->d[2]);
        push_long(m, r, 0x000208DAu);                  /* 0x0208D6 */
        if (Kk_003E34(m, r) < 0) return -1;
        r->d[2] = rd32(m, r->a[7]);                    /* 0x0208DA */
        r->d[3] = rd32(m, r->a[7] + 4u);
        r->d[4] = rd32(m, r->a[7] + 8u);
        r->d[5] = rd32(m, r->a[7] + 12u);
        r->a[7] += 16u;
    }
    push_word(m, r, 1u);                               /* 0x0208DE */
    push_long(m, r, 0x000208E6u);                      /* 0x0208E2 jsr $a86 */
    r->pc = 0x000A86u;
    return 0;

L_0208E6:
    r->a[7] += 2u;                                     /* 0x0208E6 */
    if (!(rd8(m, r->a[5] + 0x13A9u) & 1u)) {           /* 0x0208E8..0x0208EE btst.b #0, $13a9(a5) ; bne.b $208c2 */
        r->d[7] = set_word(r->d[7], (uint16_t)r->d[7] + 1u); /* 0x0208F0..0x0208F2 addq.w #1, d7 ; bra.b $208c2 */
    }
    goto L_0208C2;
}
