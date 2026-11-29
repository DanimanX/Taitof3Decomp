/* ROM 0x006AA8: render a 32-bit value as a fixed-width decimal string, writing
 * words backwards from a calculated buffer end; attribute bits from the third
 * argument are folded into each word, and the 32-bit /10 division is done in
 * two halves (high word first, then the low word with the high remainder). */
#include "ea_auto.h"

int Ea_006AA8(const f3mem_t *m, f3regs_t *r) {
    uint32_t sp = r->a[7];
    uint32_t a6;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3;
    uint32_t d4;
    uint32_t d5 = r->d[5];
    uint32_t a0;
    uint32_t dividend;
    uint16_t divisor;

    /* 0x006AA8 link.w a6,#0 */
    sp -= 4;
    wr32(m, sp, r->a[6]);
    a6 = sp;

    /* 0x006AAC movem.l d1-d5/a0,-(a7) */
    sp -= 24;
    wr32(m, sp + 0, d1);
    wr32(m, sp + 4, d2);
    wr32(m, sp + 8, r->d[3]);
    wr32(m, sp + 12, r->d[4]);
    wr32(m, sp + 16, d5);
    wr32(m, sp + 20, r->a[0]);

    /* 0x006AB0 move.l $8(a6),d3 */
    d3 = rd32(m, a6 + 8);

    /* 0x006AB4 move.w $c(a6),d1 */
    d1 = (d1 & 0xFFFF0000) | rd16(m, a6 + 12);

    /* 0x006AB8 movea.l $e(a6),a0 */
    a0 = rd32(m, a6 + 14);

    /* 0x006ABC move.w $12(a6),d2 */
    d2 = (d2 & 0xFFFF0000) | rd16(m, a6 + 18);

    /* 0x006AC0 andi.w #$3f,d2 */
    d2 = (d2 & 0xFFFF0000) | (d2 & 0x3F);

    /* 0x006AC4 add.w d2,d2 */
    d2 = (d2 & 0xFFFF0000) | ((d2 + d2) & 0xFFFF);

    /* 0x006AC6 lsl.w #$8,d2 */
    d2 = (d2 & 0xFFFF0000) | ((d2 << 8) & 0xFFFF);

    /* 0x006AC8 move.w d1,d0 */
    d0 = (d0 & 0xFFFF0000) | (d1 & 0xFFFF);

    /* 0x006ACA lsl.w #$1,d0 */
    d0 = (d0 & 0xFFFF0000) | ((d0 << 1) & 0xFFFF);

    /* 0x006ACC adda.w d0,a0 */
    a0 += (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFF);

    /* 0x006ACE subq.w #$1,d1 */
    d1 = (d1 & 0xFFFF0000) | ((d1 - 1) & 0xFFFF);

    /* 0x006AD0 move.l a0,d0 */
    d0 = a0;

    /* 0x006AD2 moveq #$0,d4 */
    d4 = 0;

    /* 0x006AD4 move.w d3,d4 */
    d4 = (d4 & 0xFFFF0000) | (d3 & 0xFFFF);

    /* 0x006AD6 clr.w d3 */
    d3 = d3 & 0xFFFF0000;

    /* 0x006AD8 swap d3 */
    d3 = (d3 << 16) | (d3 >> 16);

    do {
        /* 0x006ADA tst.w d3 */
        if (d3 & 0xFFFF) {
            goto L_6af4;
        }

        /* 0x006AE0 tst.w d4 */
        if (d4 & 0xFFFF) {
            goto L_6af4;
        }

        /* 0x006AE6 cmpa.l d0,a0 */
        if (a0 == d0) {
            /* 0x006AE8 beq.w $6b10 */
            goto L_6b10;
        }

        /* 0x006AEC move.b #$30,d2 */
        d2 = (d2 & 0xFFFFFF00) | 0x30;

        /* 0x006AF0 bra.w $6b14 */
        goto L_6b14;

    L_6af4:
        /* 0x006AF4 divu.w #$a,d3 */
        dividend = d3;
        divisor = 10;
        if ((dividend / divisor) <= 0xFFFF) {
            d3 = (dividend / divisor) | ((dividend % divisor) << 16);
        }

        /* 0x006AF8 move.l d3,d5 */
        d5 = d3;

        /* 0x006AFA clr.w d5 */
        d5 = d5 & 0xFFFF0000;

        /* 0x006AFC add.l d5,d4 */
        d4 += d5;

        /* 0x006AFE swap d3 */
        d3 = (d3 << 16) | (d3 >> 16);

        /* 0x006B00 clr.w d3 */
        d3 = d3 & 0xFFFF0000;

        /* 0x006B02 swap d3 */
        d3 = (d3 << 16) | (d3 >> 16);

        /* 0x006B04 divu.w #$a,d4 */
        dividend = d4;
        divisor = 10;
        if ((dividend / divisor) <= 0xFFFF) {
            d4 = (dividend / divisor) | ((dividend % divisor) << 16);
        }

        /* 0x006B08 swap d4 */
        d4 = (d4 << 16) | (d4 >> 16);

        /* 0x006B0A move.b d4,d2 */
        d2 = (d2 & 0xFFFFFF00) | (d4 & 0xFF);

        /* 0x006B0C clr.w d4 */
        d4 = d4 & 0xFFFF0000;

        /* 0x006B0E swap d4 */
        d4 = (d4 << 16) | (d4 >> 16);

    L_6b10:
        /* 0x006B10 addi.b #$30,d2 */
        d2 = (d2 & 0xFFFFFF00) | ((d2 + 0x30) & 0xFF);

    L_6b14:
        /* 0x006B14 move.w d2,-(a0) */
        a0 -= 2;
        wr16(m, a0, (uint16_t)(d2 & 0xFFFF));

        /* 0x006B16 dbra d1,$6ada */
        d1 = (d1 & 0xFFFF0000) | ((d1 - 1) & 0xFFFF);
    } while ((d1 & 0xFFFF) != 0xFFFF);

    /* 0x006B1A movem.l (a7)+,d1-d5/a0 */
    r->d[1] = rd32(m, sp + 0);
    r->d[2] = rd32(m, sp + 4);
    r->d[3] = rd32(m, sp + 8);
    r->d[4] = rd32(m, sp + 12);
    r->d[5] = rd32(m, sp + 16);
    r->a[0] = rd32(m, sp + 20);
    sp += 24;

    /* 0x006B1E unlk a6 */
    r->a[6] = rd32(m, sp);
    sp += 4;

    /* d0 is the only register modified */
    r->d[0] = d0;

    /* 0x006B20 rts */
    r->a[7] = sp + 4;

    return 0;
}
