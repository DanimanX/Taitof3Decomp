/* ROM 0x0452F6: advance the 3-word step script pointed at by A0 for the object
 * at A4 (index A4+0x2C2, delay A4+0x2C4). Returns D0 = 0 when the step was
 * taken/reloaded or the delay is still running, D0.w = 0xFF when the index ran
 * past the script's count word.
 *
 *   0452F6  D0.w = A4+0x2C2 (step index)
 *   0452FA  A4+0x2C4 -= 1 ; if still >= 0 -> 0x045322 (return 0)
 *   045300  cmp.w (A0)+,D0 (count word, A0 -> first entry) ; blt 0x045308
 *   045304  D0 = 0xFF ; rts
 *   045308  A0 += 6*index ; load delay/target/step from the entry
 *   04531E  A4+0x2C2 += 1 ; D0 = 0 ; rts
 */
#include "gl_auto.h"

int Gl_0452F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint16_t d0, d1, w;

    d0 = rd16(m, a4 + 0x2C2u);                     /* 0x0452F6 move.w $2c2(a4),d0 */

    w = (uint16_t)(rd16(m, a4 + 0x2C4u) - 1u);     /* 0x0452FA subq.w #$1,$2c4(a4) */
    wr16(m, a4 + 0x2C4u, w);
    if ((int16_t)w >= 0) {                         /* 0x0452FE bpl.b $45322 */
        r->d[0] = 0u;                              /* 0x045322 moveq #$0,d0 */
        r->a[7] += 4u;                             /* 0x045324 rts */
        return 0;
    }

    w = rd16(m, a0);                               /* 0x045300 cmp.w (a0)+,d0 */
    a0 += 2u;
    r->a[0] = a0;
    if ((int16_t)d0 >= (int16_t)w) {               /* 0x045302 blt.b $45308 not taken */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x045304 moveq #$ff,d0 */
        r->a[7] += 4u;                             /* 0x045306 rts */
        return 0;
    }

    d1 = d0;                                       /* 0x045308 move.w d0,d1 */
    d0 = (uint16_t)(d0 + d0);                      /* 0x04530A add.w d0,d0 */
    d0 = (uint16_t)(d0 + d1);                      /* 0x04530C add.w d1,d0 */
    a0 += (uint32_t)((int16_t)d0 * 2);             /* 0x04530E lea (a0,d0.w*2),a0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;        /* D1 = step index (move.w) */

    wr16(m, a4 + 0x2C4u, rd16(m, a0));             /* 0x045312 move.w (a0)+,$2c4(a4) */
    a0 += 2u;
    wr16(m, a4 + 0x2CEu, rd16(m, a0));             /* 0x045316 move.w (a0)+,$2ce(a4) */
    a0 += 2u;
    wr16(m, a4 + 0x2C6u, rd16(m, a0));             /* 0x04531A move.w (a0),$2c6(a4) */
    r->a[0] = a0;
    wr16(m, a4 + 0x2C2u,
         (uint16_t)(rd16(m, a4 + 0x2C2u) + 1u));    /* 0x04531E addq.w #$1,$2c2(a4) */

    r->d[0] = 0u;                                  /* 0x045322 moveq #$0,d0 */
    r->a[7] += 4u;                                 /* 0x045324 rts */
    return 0;
}
