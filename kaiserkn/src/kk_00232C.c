/* ROM 0x00232C: format unsigned integer in D4 as 3 decimal tile words (hundreds/tens/ones) backwards into -(A0), then restore D4-D7. */
#include "kk_auto.h"

/* ROM 0x002344: emit low byte of D4 plus '0' (0x0030) with D6 attribute to -(A0), replace D4 with sign-extended remainder. */
static void helper_002344(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4 = r->d[4];
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];
    uint16_t d6w;

    r->d[5] = set_word(r->d[5], 0x0030u);                          /* 0x002344 move.w #$30, d5 */
    d6 = (d6 & 0xFFFFFF00u) | (uint8_t)d4;                         /* 0x002348 move.b d4, d6 */
    d6w = (uint16_t)((uint16_t)d6 + 0x0030u);                      /* 0x00234A add.w d5, d6 */
    d6 = set_word(d6, d6w);
    a0 -= 2u;                                                      /* 0x00234C move.w d6, -(a0) */
    wr16(m, a0, d6w);
    d4 = (uint32_t)(int32_t)(int16_t)(d4 >> 16);                   /* 0x00234E..0x002350 swap d4 ; ext.l d4 */

    r->d[4] = d4;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x002352 rts */
}

/* ROM 0x00233C: divide D4 by D7.w; if quotient is non-zero emit digit via 0x002344, else emit fill char D5.b with D6 attribute.
 * (Implemented locally because kaiserkn/src/kk_00233C.c does not match ROM.) */
static void helper_00233C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4 = r->d[4];
    uint32_t d7 = r->d[7];
    uint32_t d6 = r->d[6];
    uint32_t d5 = r->d[5];
    uint32_t a0 = r->a[0];
    uint32_t divisor = d7 & 0xFFFFu;
    uint32_t q = 0u;

    if (divisor != 0u) {                                           /* 0x00233C divu.w d7, d4 */
        uint32_t qt = d4 / divisor;
        uint32_t rem = d4 % divisor;
        if (qt <= 0xFFFFu) {
            q = qt;
            d4 = (rem << 16) | (q & 0xFFFFu);
        } else {
            q = d4 & 0xFFFFu;
        }
    }
    r->d[4] = d4;

    if (q != 0u) {                                                 /* 0x00233E bne.b $2344 */
        helper_002344(m, r);                                       /* 0x002344..0x002352 */
        return;
    }

    d6 = (d6 & 0xFFFFFF00u) | (d5 & 0xFFu);                        /* 0x002340 move.b d5, d6 */
    a0 -= 2u;                                                      /* 0x002342 bra.b $234c ; 0x00234C move.w d6, -(a0) */
    wr16(m, a0, (uint16_t)d6);
    d4 = (uint32_t)(int32_t)(int16_t)(d4 >> 16);                   /* 0x00234E..0x002350 swap d4 ; ext.l d4 */

    r->d[4] = d4;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x002352 rts */
}

int Kk_00232C(const f3mem_t *m, f3regs_t *r)
{
    int i;

    r->d[7] = 0x00000064u;                                         /* 0x00232C moveq #$64, d7 */
    push_long(m, r, 0x00002330u);                                  /* 0x00232E bsr.b $233c */
    helper_00233C(m, r);

    r->d[7] = 0x0000000Au;                                         /* 0x002330 moveq #$a, d7 */
    push_long(m, r, 0x00002334u);                                  /* 0x002332 bsr.b $233c */
    helper_00233C(m, r);

    push_long(m, r, 0x00002336u);                                  /* 0x002334 bsr.b $2344 */
    helper_002344(m, r);

    for (i = 4; i <= 7; i++) {                                     /* 0x002336 movem.l (a7)+, d4-d7 */
        r->d[i] = rd32(m, r->a[7]);
        r->a[7] += 4u;
    }

    r->a[7] += 4u;                                                 /* 0x00233A rts */
    return 0;
}
