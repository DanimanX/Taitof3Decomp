/* ROM 0x134E56: fade-step tick. Counts the 4-call divider at A5+0x362C down;
 * when it reaches zero it reloads 4, steps the ramp index at A5+0x362A down
 * one and copies one word from the 9-entry fade ramp 0x134EB6[index] to the
 * playfield word at 0x626230 (post-increment) when the direction flag at
 * A5-0x7EC2 (0x40013E) is zero, else to 0x6263CE (pre-decrement from
 * 0x6263D0). A disarmed divider (0xFFFF, seeded at 0x134B58) or an exhausted
 * ramp index just returns.
 *
 *   134E56  tst.w A5+0x362C ; bmi.w rts        divider disarmed (0xFFFF)
 *   134E5E  subq.w #1,A5+0x362C ; bgt.w rts    still counting: leave
 *   134E66  move.w #4,A5+0x362C                reload the 4-call divider
 *   134E6C  subq.w #1,A5+0x362A ; bmi.w rts    ramp index exhausted
 *   134E74  D0.W = A5+0x362A                   index AFTER the decrement
 *   134E78  tst.w A5-0x7EC2 (0x40013E) ; bne.w 0x134E9C
 *   134E80  A0 = 0x626230 ; D1.W = 0
 *   134E8A  D2.W = tbl[0x134EB6 + D0.W*2]      (ext word 0x022A: D0.w, scale 2)
 *   134E92  move.w D2,(A0)+ ; dbra D1,0x134E92 (D1.W = 0 -> exactly one pass)
 *   134E98  bra.w rts
 *   134E9C  A0 = 0x6263D0 ; D1.W = 0
 *   134EA6  D2.W = tbl[0x134EB6 + D0.W*2]      (ext word 0x020E: D0.w, scale 2)
 *   134EAE  move.w D2,-(A0) ; dbra D1,0x134EAE (one pass, write at 0x6263CE)
 *   134EB4  rts
 *
 * The ramp is FFFF,EEFF,EEEE,DDEE,DDDD,CCDD,CCCC,BBCC,BBBB (9 entries).
 * Register effect: only D0.W, D1.W (0xFFFF after the dbra), D2.W and A0
 * change, plus the tick words at A5+0x362A/0x362C and the one word stored to
 * 0x626230 / 0x6263CE. No callees. */
#include "ea_auto.h"

int Ea_134E56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0];
    uint32_t idx;
    int16_t n;
    uint16_t w;

    /* 0x134E56 tst.w A5+0x362C ; 0x134E5A bmi.w 0x134EB4 */
    n = (int16_t)rd16(m, a5 + 0x362Cu);
    if (n >= 0) {
        n--;                                        /* 0x134E5E subq.w #1,A5+0x362C */
        wr16(m, a5 + 0x362Cu, (uint16_t)n);
        if (n <= 0) {                               /* 0x134E62 bgt.w 0x134EB4 */
            wr16(m, a5 + 0x362Cu, 4u);              /* 0x134E66 move.w #4,A5+0x362C */

            n = (int16_t)rd16(m, a5 + 0x362Au);     /* 0x134E6C subq.w #1,A5+0x362A */
            n--;
            wr16(m, a5 + 0x362Au, (uint16_t)n);
            if (n >= 0) {                           /* 0x134E70 bmi.w 0x134EB4 */
                d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)n;   /* 0x134E74 */
                /* D0.W is sign-extended as a word index, then scaled by 2. */
                idx = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;

                if (rd16(m, a5 - 0x7EC2u) == 0u) {  /* 0x134E78 bne.w 0x134E9C */
                    a0 = 0x626230u;                 /* 0x134E80 lea.l */
                    d1 = (d1 & 0xFFFF0000u) | 0u;   /* 0x134E86 move.w #0,D1 */
                    d2 = (d2 & 0xFFFF0000u) |
                         (uint32_t)rd16(m, 0x134EB6u + idx * 2u);  /* 0x134E8A */
                    for (;;) {                      /* 0x134E92 move.w D2,(A0)+ */
                        wr16(m, a0, (uint16_t)d2);
                        a0 += 2u;
                        w = (uint16_t)((d1 & 0xFFFFu) - 1u);  /* 0x134E94 dbra D1 */
                        d1 = (d1 & 0xFFFF0000u) | (uint32_t)w;
                        if (w == 0xFFFFu)
                            break;
                    }
                    /* 0x134E98 bra.w 0x134EB4 */
                } else {
                    a0 = 0x6263D0u;                 /* 0x134E9C lea.l */
                    d1 = (d1 & 0xFFFF0000u) | 0u;   /* 0x134EA2 move.w #0,D1 */
                    d2 = (d2 & 0xFFFF0000u) |
                         (uint32_t)rd16(m, 0x134EB6u + idx * 2u);  /* 0x134EA6 */
                    for (;;) {                      /* 0x134EAE move.w D2,-(A0) */
                        a0 -= 2u;
                        wr16(m, a0, (uint16_t)d2);
                        w = (uint16_t)((d1 & 0xFFFFu) - 1u);  /* 0x134EB0 dbra D1 */
                        d1 = (d1 & 0xFFFF0000u) | (uint32_t)w;
                        if (w == 0xFFFFu)
                            break;
                    }
                }
            }
        }
    }

    /* 0x134EB4 rts */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
    return 0;
}
