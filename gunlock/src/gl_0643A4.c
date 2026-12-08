/* ROM 0x0643A4: applies the per-frame velocity $18/$1c(A4) to the position
 * $8/$c(A4); each axis is re-aimed from $64-$8 and $68-$c over 32 frames only
 * while |velocity| stays within the $6c/$70(A4) limits. */
#include "gl_auto.h"

int Gl_0643A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x64u);                       /* 0x0643A4 move.l $64(a4), d0 */
    r->d[0] -= rd32(m, a4 + 0x08u);                      /* 0x0643A8 sub.l $8(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);         /* 0x0643AC asr.l #$5, d0 */
    r->d[1] = r->d[0];                                   /* 0x0643AE move.l d0, d1 */
    if ((r->d[0] & 0x80000000u) != 0u) {                 /* 0x0643B0 bpl.b $643b4 */
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);         /* 0x0643B2 neg.l d1 */
    }
    if (!(r->d[1] > rd32(m, a4 + 0x6Cu))) {              /* 0x0643B4 cmp.l $6c(a4), d1 ; 0x0643B8 bhi.b */
        wr32(m, a4 + 0x18u, r->d[0]);                    /* 0x0643BA move.l d0, $18(a4) */
    }
    r->d[0] = rd32(m, a4 + 0x18u);                       /* 0x0643BE move.l $18(a4), d0 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + r->d[0]);  /* 0x0643C2 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x68u);                       /* 0x0643C6 move.l $68(a4), d0 */
    r->d[0] -= rd32(m, a4 + 0x0Cu);                      /* 0x0643CA sub.l $c(a4), d0 */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 5);         /* 0x0643CE asr.l #$5, d0 */
    r->d[1] = r->d[0];                                   /* 0x0643D0 move.l d0, d1 */
    if ((r->d[0] & 0x80000000u) != 0u) {                 /* 0x0643D2 bpl.b $643d6 */
        r->d[1] = (uint32_t)(-(int32_t)r->d[1]);         /* 0x0643D4 neg.l d1 */
    }
    if (!(r->d[1] > rd32(m, a4 + 0x70u))) {              /* 0x0643D6 cmp.l $70(a4), d1 ; 0x0643DA bhi.b */
        wr32(m, a4 + 0x1Cu, r->d[0]);                    /* 0x0643DC move.l d0, $1c(a4) */
    }
    r->d[0] = rd32(m, a4 + 0x1Cu);                       /* 0x0643E0 move.l $1c(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + r->d[0]);  /* 0x0643E4 add.l d0, $c(a4) */
    r->a[7] += 4u;                                       /* 0x0643E8 rts */
    return 0;
}
