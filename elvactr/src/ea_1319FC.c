/* ROM 0x1319FC: derive a 6-bit sprite cell/flip word from the byte word at
 * A5+0x34EC (scaled by either 0xA0 or 0xB0 depending on the mode word at
 * A5-0x7EC2) and store it into four sprite-RAM halfwords, each pair written
 * forward or backward according to that same mode word. */
#include "ea_auto.h"

int Ea_1319FC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t a0 = r->a[0];

    /* 0x1319FC move.w 0x34EC(A5),D0 ; 0x131A00 move.w D0,D1
     * 0x131A02 andi.w #$FF,D0 ; 0x131A06 andi.w #$FF,D1
     * -> D0 and D1 both hold the low byte of the A5 word (upper halves kept). */
    d0 = (d0 & 0xFFFF0000u) | (uint32_t)rd16(m, a5 + 0x34ECu);
    d1 = (d1 & 0xFFFF0000u) | (d0 & 0xFFFFu);
    d0 = (d0 & 0xFFFF0000u) | (d0 & 0xFFu);
    d1 = (d1 & 0xFFFF0000u) | (d1 & 0xFFu);

    /* 0x131A0A tst.w -0x7EC2(A5) (0x40013E) ; 0x131A0E bne 0x131A22 */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        /* 0x131A12 neg.w D0 ; 0x131A14 lsl.w #6,D0 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(-(int16_t)(d0 & 0xFFFFu));
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((d0 << 6) & 0xFFFFu);
        /* 0x131A16 muls.w #$A0,D1 (full 32-bit sign-extended product) */
        d1 = (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) * 0xA0);
        d1 = (uint32_t)((int32_t)d1 >> 2);             /* 0x131A1A asr.l #2 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d0 + d1); /* 0x131A1C add.w */
        /* 0x131A1E bra 0x131A2C */
    } else {
        /* 0x131A22 lsl.w #6,D0 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)((d0 << 6) & 0xFFFFu);
        /* 0x131A24 muls.w #$B0,D1 */
        d1 = (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) * 0xB0);
        d1 = (uint32_t)((int32_t)d1 >> 2);             /* 0x131A28 asr.l #2 */
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d0 + d1); /* 0x131A2A add.w */
    }

    /* 0x131A2C eori.w #$3F,D0 */
    d0 = (d0 & 0xFFFF0000u) | ((d0 ^ 0x3Fu) & 0xFFFFu);

    /* 0x131A30 tst.w -0x7EC2(A5) ; 0x131A34 bne 0x131A4E */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        /* 0x131A38 lea 0x62A430,A0 ; 0x131A3E move.w #0,D1
         * 0x131A42 move.w D0,D2 */
        a0 = 0x0062A430u;
        d1 = d1 & 0xFFFF0000u;
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);
        /* 0x131A44 move.w D2,(A0)+ ; 0x131A46 dbra D1,0x131A44:
         * counter starts at 0, so the body runs once and D1 becomes 0xFFFF. */
        do {
            wr16(m, a0, (uint16_t)d2);
            a0 += 2u;
            d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d1 - 1u);
        } while ((d1 & 0xFFFFu) != 0xFFFFu);
        /* 0x131A4A bra 0x131A60 */
    } else {
        /* 0x131A4E lea 0x62A5D0,A0 ; 0x131A54 move.w #0,D1
         * 0x131A58 move.w D0,D2 */
        a0 = 0x0062A5D0u;
        d1 = d1 & 0xFFFF0000u;
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);
        /* 0x131A5A move.w D2,-(A0) ; 0x131A5C dbra D1,0x131A5A */
        do {
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d2);
            d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d1 - 1u);
        } while ((d1 & 0xFFFFu) != 0xFFFFu);
    }

    /* 0x131A60 tst.w -0x7EC2(A5) ; 0x131A64 bne 0x131A7E */
    if (rd16(m, a5 - 0x7EC2u) == 0u) {
        /* 0x131A68 lea 0x62A630,A0 ; 0x131A6E move.w #0,D1
         * 0x131A72 move.w D0,D2 */
        a0 = 0x0062A630u;
        d1 = d1 & 0xFFFF0000u;
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);
        /* 0x131A74 move.w D2,(A0)+ ; 0x131A76 dbra D1,0x131A74 */
        do {
            wr16(m, a0, (uint16_t)d2);
            a0 += 2u;
            d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d1 - 1u);
        } while ((d1 & 0xFFFFu) != 0xFFFFu);
        /* 0x131A7A bra 0x131A90 */
    } else {
        /* 0x131A7E lea 0x62A7D0,A0 ; 0x131A84 move.w #0,D1
         * 0x131A88 move.w D0,D2 */
        a0 = 0x0062A7D0u;
        d1 = d1 & 0xFFFF0000u;
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);
        /* 0x131A8A move.w D2,-(A0) ; 0x131A8C dbra D1,0x131A8A */
        do {
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d2);
            d1 = (d1 & 0xFFFF0000u) | (uint32_t)(uint16_t)(d1 - 1u);
        } while ((d1 & 0xFFFFu) != 0xFFFFu);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x131A90 rts pops the return address */
    return 0;
}
