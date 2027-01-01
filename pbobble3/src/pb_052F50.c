/* ROM 0x052F50: (0x052F50 is mid-instruction of 0x052F4C lea.l $12235a.l, a0 in routine 0x052F4C..0x052FA0): check flag bit D0 in A5-0x464 and table entry at 0x12235A, copy palette word A5+0x2FB0[D0] to A5+0x2FD6[D0], emit sound packet via Pb_003D04, and update A5+0x2FD0. */
#include "pb_auto.h"

int Pb_052F50(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0, a1;
    uint16_t d2w;
    int rc;

    a0 = 0x0012235Au;                               /* 0x052F4C..0x052F51 lea.l $12235a.l, a0 (0x052F50 is mid-instruction) */
    d1 = (d1 & 0xFFFFFF00u) | rd8(m, rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u)); /* 0x052F52..0x052F55 move.b ([a0, d0.w * 4]), d1 (0x052F54 is mid-instruction) */
    a0 = a5 + 0x2FB0u;                              /* 0x052F56 lea.l $2fb0(a5), a0 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u; /* 0x052F5A lea.l (a0, d0.w * 2), a0 */
    a1 = a5 + 0x2FD6u;                              /* 0x052F5E lea.l $2fd6(a5), a1 */
    a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u; /* 0x052F62 lea.l (a1, d0.w * 2), a1 */

    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;

    d2w = rd16(m, a5 - 0x0464u);                    /* 0x052F66 move.w -$464(a5), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    if ((r->d[2] & (1u << (d0 & 31u))) == 0u) {     /* 0x052F6A..0x052F6C btst.l d0, d2 ; beq.b $52f9a */
        r->d[0] = 0u;                               /* 0x052F9A moveq #$0, d0 */
        r->a[7] += 4u;                              /* 0x052F9C rts */
        return 0;
    }

    if ((d1 & 0x10u) == 0u) {                       /* 0x052F6E..0x052F72 btst.b #$4, d1 ; beq.b $52f9e */
        r->d[0] = 1u;                               /* 0x052F9E moveq #$1, d0 */
        r->a[7] += 4u;                              /* 0x052FA0 rts */
        return 0;
    }

    wr16(m, a1, rd16(m, a0));                       /* 0x052F74 move.w (a0), (a1) */
    r->d[2] &= ~(1u << (d0 & 31u));                 /* 0x052F76 bclr.b d0, d2 */
    wr16(m, a5 - 0x0464u, (uint16_t)r->d[2]);       /* 0x052F78 move.w d2, -$464(a5) */

    push_word(m, r, 0x000Au);                       /* 0x052F7C move.w #$a, -(a7) */
    push_long(m, r, 0x00052F86u);                   /* 0x052F80 jsr $3d04.l */
    if ((rc = Pb_003D04(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 2u;                                  /* 0x052F86 lea.l $2(a7), a7 */

    if (rd16(m, a5 + 0x2FD0u) == 0u) {              /* 0x052F8A..0x052F8E tst.w $2fd0(a5) ; bne.w $52f9a */
        wr16(m, a5 + 0x2FD0u, (uint16_t)r->d[0]);   /* 0x052F92 move.w d0, $2fd0(a5) */
        wr16(m, a5 + 0x2FD0u, (uint16_t)(rd16(m, a5 + 0x2FD0u) + 1u)); /* 0x052F96 addq.w #$1, $2fd0(a5) */
    }

    r->d[0] = 0u;                                   /* 0x052F9A moveq #$0, d0 */
    r->a[7] += 4u;                                  /* 0x052F9C rts */
    return 0;
}
