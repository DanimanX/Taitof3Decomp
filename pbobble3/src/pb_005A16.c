/* ROM 0x005A16: copy at most max_len bytes of NUL-terminated string from 8(A6) to C(A6) (or unbounded via 0x005A32 if 10(A6) <= 0), returning length in D0.w. */
#include "pb_auto.h"

int Pb_005A16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t a1, a0;
    uint16_t d0 = 0u, d7;

    wr32(m, a6, r->a[6]);                               /* 0x005A16 link.w a6,#$0 */
    r->a[6] = a6;
    r->a[7] = a6 - 16u;                                 /* 0x005A1A movem.l d1/d6-d7/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[6]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    a1 = rd32(m, a6 + 8u);                              /* 0x005A1E movea.l $8(a6),a1 */
    a0 = rd32(m, a6 + 12u);                             /* 0x005A22 movea.l $c(a6),a0 */
    r->a[1] = a1;
    r->a[0] = a0;
    r->d[0] = 0u;                                       /* 0x005A26 moveq #$0,d0 */
    r->d[6] = 1u;                                       /* 0x005A28 moveq #$1,d6 */
    d7 = rd16(m, a6 + 16u);                             /* 0x005A2A move.w $10(a6),d7 */
    d7 = (uint16_t)(d7 - 1u);                           /* 0x005A2E subq.w #$1,d7 */
    r->d[7] = set_word(r->d[7], d7);

    if ((d7 & 0x8000u) != 0u) {                         /* 0x005A30 bpl.b $5a36 (not taken -> 0x005A32) */
        return Pb_005A32(m, r);
    }

    for (;;) {                                          /* 0x005A36..0x005A40 (bounded loop in 0x005A32 tail) */
        uint8_t ch = rd8(m, a1++);                      /* 0x005A36 move.b (a1)+,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                                 /* 0x005A38 beq.b $5a42 */
            break;
        }
        wr8(m, a0++, ch);                               /* 0x005A3A move.b d1,(a0)+ */
        d0 = (uint16_t)(d0 + 1u);                       /* 0x005A3C addq.w #1,d0 */
        d7 = (uint16_t)(d7 - 1u);                       /* 0x005A3E sub.w d6,d7 (d6 == 1) */
        if ((d7 & 0x8000u) != 0u) {                     /* 0x005A40 bpl.b $5a36 */
            break;
        }
    }

    wr8(m, a0, 0u);                                     /* 0x005A42 clr.b (a0) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;

    r->d[1] = rd32(m, r->a[7] + 0u);                    /* 0x005A44 movem.l (a7)+,d1/d6-d7/a1 */
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);

    r->a[7] = r->a[6];                                  /* 0x005A48 unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;

    r->a[7] += 4u;                                      /* 0x005A4A rts */
    return 0;
}
