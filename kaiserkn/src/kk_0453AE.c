/* ROM 0x0453AE: print D0 (at most 999) as 3 decimal digits, words going down from A0, attribute in the high byte of D6 */
#include "kk_auto.h"

/* 68020 divu.w: quotient in the low word, remainder in the high word; returns 1 (register kept) on overflow. */
static int divu_w(uint32_t *d, uint16_t by)
{
    uint32_t q = *d / by;
    if (q > 0xFFFFu) return 1;
    *d = ((*d % by) << 16) | q;
    return 0;
}


int Kk_0453AE(const f3mem_t *m, f3regs_t *r)
{
    if ((uint16_t)r->d[0] <= 0x03E7u) goto L_0453B8;                    /* 0x0453AE cmpi.w #$3e7,d0; 0x0453B2 bls $453b8 */
    r->d[0] = set_word(r->d[0], 0x03E7u);                               /* 0x0453B4 move.w #$3e7,d0 */
L_0453B8:
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0453B8 swap d0 */
    r->d[0] = set_word(r->d[0], 0u);                                    /* 0x0453BA clr.w d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0453BC swap d0 */
    divu_w(&r->d[0], 0x0064u);                                    /* 0x0453BE divu.w #$64,d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[0];               /* 0x0453C2 move.b d0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[6] + 0x30u); /* 0x0453C4 addi.b #$30,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x0453C8 move.w d6,-(a0) */
    r->d[0] = set_word(r->d[0], 0u);                                    /* 0x0453CA clr.w d0 */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0453CC swap d0 */
    divu_w(&r->d[0], 0x000Au);                                    /* 0x0453CE divu.w #$a,d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[0];               /* 0x0453D2 move.b d0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[6] + 0x30u); /* 0x0453D4 addi.b #$30,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x0453D8 move.w d6,-(a0) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                        /* 0x0453DA swap d0 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)r->d[0];               /* 0x0453DC move.b d0,d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[6] + 0x30u); /* 0x0453DE addi.b #$30,d6 */
    { uint16_t v = (uint16_t)r->d[6];  r->a[0] -= 2u; wr16(m, r->a[0], v); } /* 0x0453E2 move.w d6,-(a0) */
    r->a[7] += 4u; return 0;                                            /* 0x0453E4 rts */
}
