/* ROM 0x00B440: format unsigned decimal digits from D7 using power-of-10 table at 0x00B41C and emit tiles via Kk_04811C, restoring D5-D7 and returning. */
#include "kk_auto.h"

int Kk_00B440(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, d6w;

    for (;;) {
        /* 0x00B440  divu.w $b41c(pc, d6.w*2), d7 */
        uint16_t idx = (uint16_t)r->d[6];
        uint32_t addr = 0x0000B41Cu + (uint32_t)(int32_t)(int16_t)idx * 2u;
        uint32_t divisor = (uint32_t)rd16(m, addr);
        if (divisor != 0u) {
            uint32_t q = r->d[7] / divisor;
            uint32_t rem = r->d[7] % divisor;
            if (q <= 0xFFFFu) {
                r->d[7] = (rem << 16) | q;
            }
        }

        /* 0x00B444  move.w d7, d0 */
        d0w = (uint16_t)r->d[7];
        r->d[0] = set_word(r->d[0], d0w);

        /* 0x00B446  bne.b $b458 ; 0x00B448  tst.w d5 ; 0x00B44A  beq.b $b458 */
        if (d0w == 0u && (uint16_t)r->d[5] != 0u) {
            /* 0x00B44C  move.w #$20, d0 */
            r->d[0] = set_word(r->d[0], 0x0020u);
            /* 0x00B450  jsr $4811c.l */
            push_long(m, r, 0x0000B456u);
            if (Kk_04811C(m, r) < 0) {
                return -1;
            }
            /* 0x00B456  bra.b $b464 */
        } else {
            /* 0x00B458  moveq #$0, d5 */
            r->d[5] = 0u;
            /* 0x00B45A  addi.w #$30, d0 */
            d0w = (uint16_t)(d0w + 0x0030u);
            r->d[0] = set_word(r->d[0], d0w);
            /* 0x00B45E  jsr $4811c.l */
            push_long(m, r, 0x0000B464u);
            if (Kk_04811C(m, r) < 0) {
                return -1;
            }
        }

        /* 0x00B464  clr.w d7 ; 0x00B466  swap d7 */
        r->d[7] >>= 16;

        /* 0x00B468  subq.w #$1, d6 ; 0x00B46A  bne.b $b440 */
        d6w = (uint16_t)((uint16_t)r->d[6] - 1u);
        r->d[6] = set_word(r->d[6], d6w);
        if (d6w == 0u) {
            break;
        }
    }

    /* 0x00B46C  move.w d7, d0 ; 0x00B46E  addi.w #$30, d0 */
    d0w = (uint16_t)((uint16_t)r->d[7] + 0x0030u);
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x00B472  jsr $4811c.l */
    push_long(m, r, 0x0000B478u);
    if (Kk_04811C(m, r) < 0) {
        return -1;
    }

    /* 0x00B478  movem.l (a7)+, d5-d7 */
    r->d[5] = rd32(m, r->a[7] + 0u);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    /* 0x00B47C  rts */
    r->a[7] += 4u;
    return 0;
}
