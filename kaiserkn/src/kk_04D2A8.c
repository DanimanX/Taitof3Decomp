/* ROM 0x04D2A8: step bouncing particle velocity/position (D0-D3), flip sprite X on floor bounce (D3 < 0, D1 < 0), and despawn after 3 bounces. */
#include "kk_auto.h"

int Kk_04D2A8(const f3mem_t *m, f3regs_t *r)
{
    int32_t d1 = (int32_t)r->d[1] - 0x0000E000;                    /* 0x04D2A8 subi.l #$e000,d1 */
    uint32_t d2 = r->d[2] + r->d[0];                               /* 0x04D2AE add.l d0,d2 */
    int32_t d3 = (int32_t)r->d[3] + d1;                            /* 0x04D2B0 add.l d1,d3 */

    r->d[1] = (uint32_t)d1;
    r->d[2] = d2;
    r->d[3] = (uint32_t)d3;

    if (d3 < 0 && d1 < 0) {                                        /* 0x04D2B2..0x04D2B6 bpl.b $4d2dc ; tst.l d1 ; bpl.b $4d2dc */
        /* 0x04D2B8 (no capture reaches it yet, not counted) */
        uint32_t d5 = r->d[5];
        int32_t d6;

        d5 = (d5 << 16) | (d5 >> 16);                              /* 0x04D2B8 swap d5 */
        d5 ^= 0x0100u;                                             /* 0x04D2BA eori.w #$100,d5 */
        d5 = (d5 << 16) | (d5 >> 16);                              /* 0x04D2BE swap d5 */
        r->d[3] = 0u;                                              /* 0x04D2C0 moveq #0,d3 */
        d1 >>= 3;                                                  /* 0x04D2C2 asr.l #3,d1 */
        d6 = d1;                                                   /* 0x04D2C4 move.l d1,d6 */
        d1 += d6;                                                  /* 0x04D2C6 add.l d6,d1 */
        d1 += d6;                                                  /* 0x04D2C8 add.l d6,d1 */
        d1 = -d1;                                                  /* 0x04D2CA neg.l d1 */
        r->d[1] = (uint32_t)d1;
        r->d[6] = (uint32_t)d6;
        d5 = (d5 & 0xFFFF0000u) | (uint16_t)((d5 & 0xFFFFu) + 1u); /* 0x04D2CC addq.w #1,d5 */
        r->d[5] = d5;
        if ((uint16_t)d5 == 3u) {                                  /* 0x04D2CE..0x04D2D2 cmpi.w #3,d5 ; bne.b $4d2dc */
            r->a[7] += 4u;                                         /* 0x04D2D4 addq.l #4,a7 */
            wr16(m, r->a[6], 0xFFFFu);                             /* 0x04D2D6 move.w #$ffff,(a6) */
            r->pc = 0x04D29Eu;                                     /* 0x04D2DA bra.b $4d29e: the loop of 0x04D264 goes on */
            return 0;
        }
    }

    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x04D2DC rts */
    return 0;
}
