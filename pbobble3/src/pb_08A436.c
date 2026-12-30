/* ROM 0x08A436: tick an animation cursor (SP+4 = cursor) and advance through
 * 8-byte script entries, handling negative loop/jump opcodes. */
#include "pb_auto.h"

int Pb_08A436(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t a4, a3;
    uint16_t timer, d0w, cnt;

    wr32(m, a6, r->a[6]);                       /* 0x08A436 link.w a6,#0 */
    wr32(m, sp - 16u, r->d[0]);                 /* 0x08A43A movem.l d0/a3-a4,-(a7) */
    wr32(m, sp - 12u, r->a[3]);
    wr32(m, sp - 8u, r->a[4]);
    a4 = rd32(m, a6 + 8u);                      /* 0x08A43E movea.l $8(a6),a4 */
    timer = rd16(m, a4);                        /* 0x08A442 tst.w (a4) */
    if (timer != 0u) {                          /* 0x08A444 beq.b $8a478 */
        wr16(m, a4, (uint16_t)(timer - 1u));    /* 0x08A446 subq.w #1,(a4) */
        if ((int16_t)timer <= 1) {              /* 0x08A448 bgt.b $8a478 */
            a3 = rd32(m, a4 + 4u);              /* 0x08A44A movea.l $4(a4),a3 */
        step:
            a3 += 8u;                           /* 0x08A44E lea.l $8(a3),a3 */
        loop:
            d0w = rd16(m, a3);                  /* 0x08A452 move.w (a3),d0 */
            if ((d0w & 0x8000u) != 0u) {        /* 0x08A454 bpl.b $8a472 */
                /* 0x08A456..0x08A470 (no capture reaches it yet, not counted) */
                d0w = rd16(m, a3 + 2u);
                if (d0w != 0u) {
                    cnt = (uint16_t)(rd16(m, a4 + 2u) + 1u);
                    wr16(m, a4 + 2u, cnt);
                    if ((int16_t)d0w <= (int16_t)cnt) {
                        wr16(m, a4 + 2u, 0u);
                        goto step;
                    }
                }
                a3 = rd32(m, a3 + 4u);
                goto loop;
            }
            wr16(m, a4, d0w);                   /* 0x08A472 move.w d0,(a4) */
            wr32(m, a4 + 4u, a3);               /* 0x08A474 move.l a3,$4(a4) */
        }
    }
    /* 0x08A478..0x08A47E movem.l (a7)+,d0/a3-a4 ; unlk a6 ; rts */
    r->a[7] = sp + 4u;
    return 0;
}
