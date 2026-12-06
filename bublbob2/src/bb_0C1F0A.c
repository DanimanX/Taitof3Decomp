/* ROM 0x0C1F0A: reverse boss/enemy direction at walls (bits 2/3 of +1) and trigger bounce sound 0x45.
 * Fixed: d0 gets the 0x0C1F06 table word and the 0x0C1F68 dummy 0x45 push is reproduced. */
#include "bb_auto.h"

int Bb_0C1F0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t saved_d0 = r->d[0];
    uint8_t d0 = rd8(m, a6 + 0x60u);
    uint16_t tw;

    push_long(m, r, saved_d0);                 /* 0x0C1F0A movem.l d0,-(a7) */
    if (d0 == 0u) {                            /* 0x0C1F14 tst.b d0 ; bne */
        if (rd8(m, a6 + 1u) & 4u) {            /* 0x0C1F18-0x0C1F1E btst #2,$1(a6) ; beq */
            wr8(m, a6 + 0x60u, 1u);            /* 0x0C1F20 */
            wr32(m, a6 + 0x40u, 0u);           /* 0x0C1F26 */
            tw = rd16(m, 0x000C1F06u);         /* 0x0C1F2A move.w $c1f06(pc,d0.w),d0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | tw;
            wr8(m, a6 + 0x52u, (uint8_t)tw);   /* 0x0C1F2E */
        }
    } else if (rd8(m, a6 + 1u) & 8u) {         /* 0x0C1F34-0x0C1F3A btst #3,$1(a6) ; beq */
        wr8(m, a6 + 0x60u, 0u);                /* 0x0C1F3C */
        wr32(m, a6 + 0x40u, 0u);               /* 0x0C1F40 */
        tw = rd16(m, 0x000C1F06u + (uint32_t)d0 * 2u); /* 0x0C1F44 move.w $c1f06(pc,d0.w),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | tw;
        wr8(m, a6 + 0x52u, (uint8_t)tw);       /* 0x0C1F48 */
    }
    if ((int8_t)rd8(m, a5 + 0x6E86u) <= 1) {   /* 0x0C1F4C-0x0C1F52 cmpi.b #1,$6e86(a5) ; bgt */
        if (rd8(m, a5 - 0x7E62u) != 0u ||      /* 0x0C1F54 tst.b -$7e62(a5) */
            rd8(m, a5 + 0x021Cu) == 0u ||      /* 0x0C1F5A tst.b $21c(a5) */
            rd8(m, a5 - 0x326Bu) == 2u) {      /* 0x0C1F60 cmpi.b #2,-$326b(a5) */
            wr16(m, a5 - 0x32B4u, 0x45u);      /* 0x0C1F76 */
            push_word(m, r, 0x45u);            /* 0x0C1F7C */
            push_long(m, r, 0x000C1F86u);      /* 0x0C1F80 jsr $f42e6 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                     /* 0x0C1F86 */
        } else {
            push_word(m, r, 0x45u);            /* 0x0C1F68 move.w #$45,-(a7) */
            r->a[7] += 2u;                     /* 0x0C1F70 adda.w #$2,a7 (cmp #$8b never equal) */
        }
        wr8(m, a5 + 0x6E86u, (uint8_t)(rd8(m, a5 + 0x6E86u) + 1u)); /* 0x0C1F88 */
    }
    r->d[0] = saved_d0;                        /* 0x0C1F8C movem.l (a7)+,d0 */
    r->a[7] += 8u;                             /* +4 movem +4 rts */
    return 0;
}
