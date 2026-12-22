/* ROM 0x020896: animation/sprite task using table 0x0208F8; draws sprite 0x12B0+entry via Kk_003E34, yields via 0x000A86, exits via 0x000CFE. */
#include "kk_auto.h"

int Kk_020896(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t sp;

    switch (r->pc) {
    case 0x020896u: break;
    case 0x0208E6u: goto L_0208E6;
    default: return -1;
    }

    r->a[3] = 0x000208F8u;                         /* 0x020896 lea.l $208f8(pc), a3 */
    /* 0x02089A bra.b $208ac */
    r->a[2] = rd32(m, r->a[7]);                    /* 0x0208AC movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x04u)); /* 0x0208AE move.w $4(a2), d2 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[2] + 0x08u)); /* 0x0208B2 move.w $8(a2), d3 */
    r->d[4] = 0x0000000Eu;                         /* 0x0208B6 moveq #$e, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x12u)); /* 0x0208B8 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] | rd16(m, r->a[2] + 0x0Cu))); /* 0x0208BC or.w $c(a2), d5 */
    r->d[7] = 0u;                                  /* 0x0208C0 moveq #$0, d7 */

L_0208C2:
    d0w = (uint16_t)r->d[7];                       /* 0x0208C2 move.w d7, d0 */
    d0w = (uint16_t)(d0w + d0w);                   /* 0x0208C4 add.w d0, d0 */
    /* DATA 0x0208F8-0x02091B: Animation frame words read via A3 at $208C6 until $FFFF. */
    d0w = rd16(m, (uint32_t)((int32_t)r->a[3] + (int32_t)(int16_t)d0w)); /* 0x0208C6 move.w (a3, d0.w), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w < 0) {                        /* 0x0208CA bmi.b $208f4 (exit 0x000CFE: no capture reaches it yet) */
        push_long(m, r, 0x000208F8u);              /* 0x0208F4 jsr $cfe.w */
        r->pc = 0x000CFEu;
        return 0;
    }
    if (d0w != 0u) {                               /* 0x0208CC beq.b $208de */
        d0w = (uint16_t)(d0w + 0x12B0u);           /* 0x0208CE addi.w #$12b0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        sp = r->a[7] - 16u;                        /* 0x0208D2 movem.l d2-d5, -(a7) */
        wr32(m, sp + 0u, r->d[2]);
        wr32(m, sp + 4u, r->d[3]);
        wr32(m, sp + 8u, r->d[4]);
        wr32(m, sp + 12u, r->d[5]);
        r->a[7] = sp;
        push_long(m, r, 0x000208DAu);              /* 0x0208D6 jsr $3e34.w */
        if (Kk_003E34(m, r) < 0)
            return -1;
        sp = r->a[7];                              /* 0x0208DA movem.l (a7)+, d2-d5 */
        r->d[2] = rd32(m, sp + 0u);
        r->d[3] = rd32(m, sp + 4u);
        r->d[4] = rd32(m, sp + 8u);
        r->d[5] = rd32(m, sp + 12u);
        r->a[7] = sp + 16u;
    }

    push_word(m, r, 1u);                           /* 0x0208DE move.w #$1, -(a7) */
    push_long(m, r, 0x000208E6u);                  /* 0x0208E2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0208E6:
    r->a[7] += 2u;                                 /* 0x0208E6 addq.l #$2, a7 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 1u) != 0u)    /* 0x0208E8 btst.b #$0, $13a9(a5) ; bne.b $208c2 */
        goto L_0208C2;
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u)); /* 0x0208F0 addq.w #$1, d7 */
    goto L_0208C2;                                 /* 0x0208F2 bra.b $208c2 */
}
