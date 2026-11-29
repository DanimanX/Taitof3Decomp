/* ROM 0x131C10: step the 160 32-byte blocks at 0x403090 (A5-0x4F70): retire a
 * block whose position high word has reached 320, otherwise tick its two
 * countdown timers (period +4, reloading it from D3/D4 when it underflows),
 * integrate both velocity longs (+0x10, +0x14) into the position longs (+8, +0xC)
 * and accelerate the second velocity by 0x4000.  D5/D3/D4 are the constants,
 * no calls and no stack use: only A0 and the data registers change. */
#include "ea_auto.h"

int Ea_131C10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint16_t w;
    int32_t  i;

    a0 = a5 - 0x4F70u;                                  /* 0x131C10 lea.l -$4f70(a5),a0 = 0x403090 */
    d0 = 0x00000020u;                                   /* 0x131C14 moveq #$20,d0 (whole 32 bits) */
    d1 = (r->d[1] & 0xFFFF0000u) | 0x009Fu;             /* 0x131C16 move.w #$9f,d1 */
    d2 = (r->d[2] & 0xFFFF0000u) | 0x0140u;             /* 0x131C1A move.w #$140,d2 */
    d3 = (r->d[3] & 0xFFFF0000u) | 0x0002u;             /* 0x131C1E move.w #$2,d3 */
    d4 = (r->d[4] & 0xFFFF0000u) | 0x0002u;             /* 0x131C22 move.w #$2,d4 */
    d5 = 0x00004000u;                                   /* 0x131C26 move.l #$4000,d5 */
    d6 = r->d[6];
    d7 = r->d[7];

    for (i = 0; i <= 0x9F; i++) {                       /* 0x131C6E dbra d1 -> 0x131C2C, 160 blocks */
        w = rd16(m, a0);                                /* 0x131C2C move.w (a0),d6 */
        d6 = (d6 & 0xFFFF0000u) | w;
        if (w != 0) {                                   /* 0x131C2E beq.w 0x131C6C */
            if ((int16_t)d2 > (int16_t)rd16(m, a0 + 0x08u)) {
                /* 0x131C32 cmp.w $8(a0),d2 ; bgt.w 0x131C40
                 * (high word of the position long still below 320: keep ticking) */

                w = (uint16_t)(rd16(m, a0 + 0x04u) - 1u); /* 0x131C40 subq.w #1,$4(a0) */
                wr16(m, a0 + 0x04u, w);
                if ((int16_t)w <= 0) {                  /* 0x131C44 bgt.w 0x131C58 */
                    wr16(m, a0 + 0x04u, (uint16_t)d3);  /* 0x131C48 move.w d3,$4(a0) */
                    w = (uint16_t)(rd16(m, a0 + 0x02u) - 1u); /* 0x131C4C subq.w #1,$2(a0) */
                    wr16(m, a0 + 0x02u, w);
                    if ((int16_t)w < 0)                 /* 0x131C50 bpl.w 0x131C58 */
                        wr16(m, a0 + 0x02u, (uint16_t)d4); /* 0x131C54 move.w d4,$2(a0) */
                }

                d7 = rd32(m, a0 + 0x10u);               /* 0x131C58 move.l $10(a0),d7 */
                wr32(m, a0 + 0x08u, rd32(m, a0 + 0x08u) + d7); /* 0x131C5C add.l d7,$8(a0) */
                d7 = rd32(m, a0 + 0x14u);               /* 0x131C60 move.l $14(a0),d7 */
                wr32(m, a0 + 0x0Cu, rd32(m, a0 + 0x0Cu) + d7); /* 0x131C64 add.l d7,$c(a0) */
                wr32(m, a0 + 0x14u, rd32(m, a0 + 0x14u) + d5); /* 0x131C68 add.l d5,$14(a0) */
            } else {
                wr16(m, a0, 0u);                        /* 0x131C3A clr.w (a0) */
            }
        }
        a0 += d0;                                       /* 0x131C6C adda.l d0,a0 */
    }
    d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;                  /* dbra leaves D1.w = -1 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;                             /* 0x131C72 rts pops the return address */
    return 0;
}
