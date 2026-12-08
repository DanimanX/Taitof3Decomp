/* ROM 0x06A8B8: pick the first of the four 0x30-byte slots at A4+0x140 whose
 * word is 1 and load its speed from the long table at 0x06A760 into A4+0x18
 * (halved while A4+0x68 is still 0).  When no slot matches, A4+0x18 is cleared
 * and A4+0x68 is set to 1. */
#include "gl_auto.h"

int Gl_06A8B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t a3 = a4 + 0x140u;                          /* 0x06A8B8 lea.l $140(a4),a3 */
    int i;

    d0 = (d0 & 0xFFFF0000u) | 3u;                       /* 0x06A8BC move.w #$3,d0 */
    for (i = 0; i < 4; i++) {                           /* 0x06A8C0..0x06A8CA dbra d0 */
        if (rd16(m, a3) == 1u) {                        /* 0x06A8C0 cmpi.w #$1,(a3) ; 0x06A8C4 beq */
            /* 0x06A8DA move.l (d16,PC,D0.w*4),d0 : long table at 0x06A760 */
            d0 = rd32(m, 0x06A760u + (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu) * 4u);
            if (rd16(m, a4 + 0x68u) == 0u)              /* 0x06A8E0 tst.w $68(a4) ; 0x06A8E4 bne */
                d0 = (uint32_t)((int32_t)d0 >> 1);      /* 0x06A8E6 asr.l #$1,d0 */
            wr32(m, a4 + 0x18u, d0);                    /* 0x06A8E8 move.l d0,$18(a4) */
            r->d[0] = d0;
            r->a[3] = a3;
            r->a[7] = sp + 4u;                          /* 0x06A8EC rts */
            return 0;
        }
        a3 += 0x30u;                                    /* 0x06A8C6 adda.w #$30,a3 */
        d0 = (d0 & 0xFFFF0000u) | (((d0 & 0xFFFFu) - 1u) & 0xFFFFu);
    }

    wr32(m, a4 + 0x18u, 0u);                            /* 0x06A8CE clr.l $18(a4) */
    wr16(m, a4 + 0x68u, 1u);                            /* 0x06A8D2 move.w #$1,$68(a4) */
    r->d[0] = d0;
    r->a[3] = a3;
    r->a[7] = sp + 4u;                                  /* 0x06A8D8 rts */
    return 0;
}
