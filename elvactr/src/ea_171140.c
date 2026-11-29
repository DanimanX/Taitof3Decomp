/* ROM 0x171140: ring-stack push guarded by a free-count word.  While the count
 * at A5+0x1CF0 is non-zero, take the top pointer at A5+0x1D00, drop it by 18
 * and lay down one 8-word record at [top-18 .. top): the long read from
 * (A1 + (int16)D4.w) (brief extension 0x4000: index D4.w, scale 1, disp 0),
 * then 0, 0, D0.w, D1.w, D2.w, 0, 0, decrement the count and store the new
 * top pointer back.  With a zero count it is a bare rts. */
#include "ea_auto.h"

int Ea_171140(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3;

    if (rd16(m, a5 + 0x1CF0u) == 0u) {              /* 0x171140 tst.w $1cf0(a5) */
        r->a[7] += 4u;                              /* 0x171144 beq.b $171164 ; rts */
        return 0;
    }

    a3 = rd32(m, a5 + 0x1D00u);                     /* 0x171146 movea.l $1d00(a5),a3 */

    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x17114A clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x17114C clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[2]);       /* 0x17114E move.w d2,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[1]);       /* 0x171150 move.w d1,-(a3) */
    a3 -= 2u; wr16(m, a3, (uint16_t)r->d[0]);       /* 0x171152 move.w d0,-(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171154 clr.w -(a3) */
    a3 -= 2u; wr16(m, a3, 0u);                      /* 0x171156 clr.w -(a3) */

    a3 -= 4u;                                       /* 0x171158 move.l (a1,d4.w),-(a3) */
    wr32(m, a3, rd32(m, r->a[1] +
                  (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[4]));
    r->a[3] = a3;

    wr16(m, a5 + 0x1CF0u,                           /* 0x17115C subq.w #1,$1cf0(a5) */
         (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a3);                      /* 0x171160 move.l a3,$1d00(a5) */

    r->a[7] += 4u;                                  /* 0x171164 rts */
    return 0;
}
