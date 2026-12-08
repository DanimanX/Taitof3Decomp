/* ROM 0x03C61C: take a free 0x24-byte slot from the sprite/effect pool (A5+0x6220
 * forward, or A5+0x68E0 backward when the byte NOTed at A5+0x621C has bit 7
 * set) and fill it from the 12-byte definition record at 0x3CB80, indexed by
 * 3*(D4 high word). D0/D1 are the caller's coordinates, kept relative to the
 * object at A0. A1 = the slot, or 0 when the pool is disabled (A5-0x5CE4),
 * D1 <= -0x8000, or no slot is free. */
#include "gl_auto.h"

int Gl_03C61C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint32_t d2, d3;
    uint16_t d6;
    uint8_t nb;

    /* 0x03C61C tst.w -$5ce4(a5) ; 0x03C620 bne.b $3c642 */
    if (rd16(m, a5 - 0x5CE4u) != 0u)
        goto empty;
    /* 0x03C622 cmpi.l #$ffff8000,d1 ; 0x03C628 ble.b $3c642 */
    if ((int32_t)r->d[1] <= (int32_t)0xFFFF8000)
        goto empty;

    /* 0x03C62A not.b $621c(a5) ; 0x03C62E bmi.b $3c64a */
    nb = (uint8_t)~rd8(m, a5 + 0x621Cu);
    wr8(m, a5 + 0x621Cu, nb);

    if (nb & 0x80u) {
        /* 0x03C64A lea.l $68e0(a5),a1 ; 0x03C64E moveq #$2f,d6 */
        a1 = a5 + 0x68E0u;
        r->d[6] = 0x2Fu;
        for (;;) {
            a1 -= 0x24u;                            /* 0x03C650 lea.l -$24(a1),a1 */
            /* 0x03C654 tst.l (a1) ; 0x03C656 bmi.b $3c664 */
            if ((int32_t)rd32(m, a1) < 0)
                break;
            d6 = (uint16_t)((uint16_t)r->d[6] - 1u); /* 0x03C658 dbra d6,$3c650 */
            r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
            if (d6 == 0xFFFFu)
                goto empty;
        }
    } else {
        /* 0x03C630 lea.l $6220(a5),a1 ; 0x03C634 moveq #$2f,d6 */
        a1 = a5 + 0x6220u;
        r->d[6] = 0x2Fu;
        for (;;) {
            /* 0x03C636 tst.l (a1) ; 0x03C638 bmi.b $3c664 */
            if ((int32_t)rd32(m, a1) < 0)
                break;
            a1 += 0x24u;                            /* 0x03C63A lea.l $24(a1),a1 */
            d6 = (uint16_t)((uint16_t)r->d[6] - 1u); /* 0x03C63E dbra d6,$3c636 */
            r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
            if (d6 == 0xFFFFu)
                goto empty;
        }
    }

    /* 0x03C664 move.l a0,-(a7) */
    sp -= 4u;
    wr32(m, sp, a0);

    /* 0x03C666 move.l d4,d2 ; 0x03C668 swap d2 ; 0x03C66A move.w d2,d3
     * 0x03C66C add.w d2,d2 ; 0x03C66E add.w d3,d2 */
    d2 = (r->d[4] << 16) | (r->d[4] >> 16);
    d3 = (r->d[3] & 0xFFFF0000u) | (d2 & 0xFFFFu);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d2);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d3);

    /* 0x03C670 lea.l $50e(a16,d2.w*4),a0 — record table at 0x3CB80 */
    a0 = 0x0003CB80u + (uint32_t)(int32_t)(int16_t)(uint16_t)d2 * 4u;

    /* 0x03C676 move.l (a0)+,d2 ; 0x03C678 move.w d2,$8(a1) */
    d2 = rd32(m, a0);
    a0 += 4u;
    wr16(m, a1 + 8u, (uint16_t)d2);
    /* 0x03C67C move.l (a0)+,(a1) */
    wr32(m, a1, rd32(m, a0));
    a0 += 4u;
    /* 0x03C67E move.w ([a0]),$4(a1): the long at a0 is a pointer to the word */
    wr16(m, a1 + 4u, rd16(m, rd32(m, a0)));
    /* 0x03C684 movea.l (a7)+,a0 */
    a0 = rd32(m, sp);
    sp += 4u;

    /* 0x03C686 movem.l d0-d1,$c(a1) */
    wr32(m, a1 + 0x0Cu, r->d[0]);
    wr32(m, a1 + 0x10u, r->d[1]);

    /* 0x03C68C move.l d0,d2 ; 0x03C68E move.l d1,d3
     * 0x03C690 sub.l (a0),d2 ; 0x03C692 sub.l $4(a0),d3
     * 0x03C696 asr.l #$8,d2 ; 0x03C698 asr.l #$8,d3
     * 0x03C69A subq.w #$8,d2 ; 0x03C69C subq.w #$8,d3 */
    d2 = r->d[0];
    d3 = r->d[1];
    d2 -= rd32(m, a0);
    d3 -= rd32(m, a0 + 4u);
    d2 = (uint32_t)((int32_t)d2 >> 8);
    d3 = (uint32_t)((int32_t)d3 >> 8);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 8u);
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 8u);
    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x03C69E move.w d2,$1c(a1) ; 0x03C6A2 move.w d3,$1e(a1) */
    wr16(m, a1 + 0x1Cu, (uint16_t)d2);
    wr16(m, a1 + 0x1Eu, (uint16_t)d3);
    /* 0x03C6A6 move.l a0,$20(a1) */
    wr32(m, a1 + 0x20u, a0);
    /* 0x03C6AA move.w #$6,$6(a1) ; 0x03C6B0 clr.w $a(a1) */
    wr16(m, a1 + 6u, 6u);
    wr16(m, a1 + 0x0Au, 0u);

    /* 0x03C6B4 tst.l a1 ; 0x03C6B6 rts */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;
    return 0;

empty:
    /* 0x03C642 addq.l #$4,a7 ; 0x03C644 suba.l a1,a1 ; 0x03C646 tst.l a1 ; 0x03C648 rts */
    r->a[1] = 0u;
    r->a[7] = sp + 4u;
    return 0;
}
