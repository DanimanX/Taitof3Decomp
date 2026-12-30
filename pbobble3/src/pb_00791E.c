/* ROM 0x00791E: test byte at arg0 against word mask arg2; draw "HI " (attr 2) via Pb_005688 if (byte & mask) == 1, else "LOW" (attr 5) at dst arg1. */
#include "pb_auto.h"

int Pb_00791E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x00791E link.w a6, #$0 */
    uint32_t a0;
    uint32_t d0, d1;

    wr32(m, a6_frame, r->a[6]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x007922 movea.l $8(a6), a0 */
    d0 = (uint32_t)rd8(m, a0);                      /* 0x007926..0x007928 moveq #$0, d0 ; move.b (a0), d0 */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, a6_frame + 16u); /* 0x00792A..0x00792E move.w $10(a6), d1 ; ext.l d1 */
    d0 &= d1;                                       /* 0x007930 and.l d1, d0 */
    d0 -= 1u;                                       /* 0x007932 subq.l #$1, d0 */

    r->a[0] = a0;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[6] = a6_frame;
    r->a[7] = a6_frame;

    if (d0 == 0u) {                                 /* 0x007934 bne.b $7946 */
        push_word(m, r, 0x0002u);                   /* 0x007936 move.w #$2, -(a7) */
        push_long(m, r, rd32(m, a6_frame + 12u));   /* 0x00793A move.l $c(a6), -(a7) */
        push_long(m, r, 0x000316FDu);               /* 0x00793E pea.l $316fd.l */
    } else {
        push_word(m, r, 0x0005u);                   /* 0x007946 move.w #$5, -(a7) */
        push_long(m, r, rd32(m, a6_frame + 12u));   /* 0x00794A move.l $c(a6), -(a7) */
        push_long(m, r, 0x00031701u);               /* 0x00794E pea.l $31701.l */
    }

    push_long(m, r, 0x0000795Au);                   /* 0x007954 jsr $5688.l */
    if (Pb_005688(m, r) < 0) {
        return -1;
    }
    r->a[7] += 10u;                                 /* 0x00795A lea.l $a(a7), a7 */

    r->a[6] = rd32(m, a6_frame);                    /* 0x00795E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x007960 rts */
    return 0;
}
