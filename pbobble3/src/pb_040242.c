/* ROM 0x040242: mask arg1.w tilemap words at 0x626000 starting at ((arg0.w + *(A5-0x504)) & 0xFF) * 2 with 0x1FFF. */
#include "pb_auto.h"

int Pb_040242(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 12u;
    uint16_t d0w, d1w;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);                     /* 0x040242 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x040246 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    d0w = rd16(m, a6_frame + 8u);                   /* 0x04024A move.w $8(a6), d0 */
    d1w = rd16(m, a6_frame + 10u);                  /* 0x04024E move.w $a(a6), d1 */
    d0w = (uint16_t)(d0w + rd16(m, a5 - 0x0504u));  /* 0x040252 add.w -$504(a5), d0 */
    d0w &= 0x00FFu;                                 /* 0x040256 andi.w #$ff, d0 */
    a0 = 0x00626000u + (uint32_t)(int32_t)(int16_t)d0w * 2u; /* 0x04025A lea.l $626000(d0.w*2), a0 */

    d1w = (uint16_t)(d1w - 1u);                     /* 0x040266 subq.w #$1, d1 */
    do {                                            /* 0x040268..0x04026A */
        wr16(m, a0, rd16(m, a0) & 0x1FFFu);         /* 0x040268 and.w #$1fff, (a0)+ */
        a0 += 2u;
    } while (d1w-- != 0u);                          /* 0x04026A dbra d1, $40268 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04026E movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x040272 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x040274 rts */
    return 0;
}
