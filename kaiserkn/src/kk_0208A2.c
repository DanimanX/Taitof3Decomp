/* ROM 0x0208A2: task spawning sprite sequence from table 0x02093A (0x12B0 + entry) via 0x003E34, yielding each frame via 0x000A86 and ending via 0x000CFE. */
#include "kk_auto.h"

int Kk_0208A2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d7w;
    uint32_t a2, a3, sp;

    switch (r->pc) {
    case 0x000208A2u:
        r->a[3] = 0x0002093Au;                                     /* 0x0208A2 lea.l $2093a(pc), a3 */
        a3 = r->a[3];                                              /* 0x0208A6 bra.b $208ac */
        a2 = rd32(m, r->a[7]);                                     /* 0x0208AC movea.l (a7)+, a2 */
        r->a[7] += 4u;
        r->a[2] = a2;
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 4u));             /* 0x0208AE move.w $4(a2), d2 */
        r->d[3] = set_word(r->d[3], rd16(m, a2 + 8u));             /* 0x0208B2 move.w $8(a2), d3 */
        r->d[4] = 0x0000000Eu;                                     /* 0x0208B6 moveq #$e, d4 */
        {
            uint16_t d5w = rd16(m, a2 + 0x12u);                    /* 0x0208B8 move.w $12(a2), d5 */
            d5w |= rd16(m, a2 + 0x0Cu);                            /* 0x0208BC or.w $c(a2), d5 */
            r->d[5] = set_word(r->d[5], d5w);
        }
        r->d[7] = 0u;                                              /* 0x0208C0 moveq #$0, d7 */
        break;
    case 0x000208E6u:
        r->a[7] += 2u;                                             /* 0x0208E6 addq.l #$2, a7 */
        if ((rd8(m, r->a[5] + 0x13A9u) & 0x01u) == 0u) {           /* 0x0208E8..0x0208EE btst.b #$0, $13a9(a5) ; bne.b $208c2 */
            d7w = (uint16_t)((r->d[7] & 0xFFFFu) + 1u);            /* 0x0208F0 addq.w #$1, d7 */
            r->d[7] = set_word(r->d[7], d7w);
        }
        a3 = r->a[3];
        break;
    default:
        return -1;
    }

    /* 0x0208C2: */
    d0w = (uint16_t)(r->d[7] & 0xFFFFu);                           /* 0x0208C2 move.w d7, d0 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x0208C4 add.w d0, d0 */
    d0w = rd16(m, (uint32_t)((int32_t)a3 + (int32_t)(int16_t)d0w));/* 0x0208C6 move.w (a3, d0.w), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((d0w & 0x8000u) != 0u) {                                   /* 0x0208CA bmi.b $208f4 */
        /* 0x0208F4 jsr $cfe.w -> 0x000CFE..0x000D08: clear -(a6), bra.w $a92 (no capture reaches it yet) */
        push_long(m, r, 0x000208F8u);
        return -1;
    }
    if (d0w != 0u) {                                               /* 0x0208CC beq.b $208de */
        d0w = (uint16_t)(d0w + 0x12B0u);                           /* 0x0208CE addi.w #$12b0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        sp = r->a[7] - 16u;                                        /* 0x0208D2 movem.l d2-d5, -(a7) */
        wr32(m, sp + 0u, r->d[2]);
        wr32(m, sp + 4u, r->d[3]);
        wr32(m, sp + 8u, r->d[4]);
        wr32(m, sp + 12u, r->d[5]);
        r->a[7] = sp;
        push_long(m, r, 0x000208DAu);                              /* 0x0208D6 jsr $3e34.w */
        if (Kk_003E34(m, r) < 0) {
            return -1;
        }
        sp = r->a[7];                                              /* 0x0208DA movem.l (a7)+, d2-d5 */
        r->d[2] = rd32(m, sp + 0u);
        r->d[3] = rd32(m, sp + 4u);
        r->d[4] = rd32(m, sp + 8u);
        r->d[5] = rd32(m, sp + 12u);
        r->a[7] = sp + 16u;
    }

    push_word(m, r, 0x0001u);                                      /* 0x0208DE move.w #$1, -(a7) */
    push_long(m, r, 0x000208E6u);                                  /* 0x0208E2 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
