/* ROM 0x0ACA3C: bonus item "kick" (object A4): the delay +0x2C counts down
 * (a negative one is done); when it is over and no freeze (bit 0 of
 * A5+0x6A61; with the freeze the item is removed) a pending kick (bit 0 of
 * +0x25) launches it: visible (bit 2), x speed +-1.0 away from the kicking
 * player (+0x25 bit 1 picks the player at 0x0AC7C0; its flip bit 1),
 * y speed -4.0, timer 0x18. */
#include "bb_auto.h"

int Bb_0ACA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a1;
    uint16_t t = rd16(m, a4 + 0x2Cu);

    if (!(t & 0x8000u)) {                      /* 0x0ACA3C tst.w ; bmi */
        t = (uint16_t)(t - 1u);
        wr16(m, a4 + 0x2Cu, t);                /* 0x0ACA42 subq.w #1 ; bpl */
        if (!(t & 0x8000u)) {
            wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~0x01u)); /* 0x0ACA98 */
            goto out;
        }
    }
    if (rd8(m, a5 + 0x6A61u) & 0x01u) {        /* 0x0ACA48 */
        wr32(m, a4, 0u);                       /* 0x0ACAA0 clr.l (a4) */
        goto out;
    }
    if (!(rd8(m, a4 + 0x25u) & 0x01u))         /* 0x0ACA50 bclr #0 ; beq */
        goto out;
    wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~0x01u));
    wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u)); /* 0x0ACA58 */
    wr8(m, a4 + 0x0Eu, 0u);                    /* 0x0ACA5C */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x25u); /* 0x0ACA60 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 1); /* 0x0ACA64 asr.l #1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[1] & 1u); /* 0x0ACA66 andi.w #1 */
    a1 = rd32(m, 0x000AC7C0u + (r->d[1] & 1u) * 4u); /* 0x0ACA6A */
    r->a[1] = a1;
    wr32(m, a4 + 0x2Cu, 0x00010000u);          /* 0x0ACA70 */
    if (!(rd8(m, a1) & 0x02u))                 /* 0x0ACA78 */
        wr32(m, a4 + 0x2Cu, (uint32_t)-rd32(m, a4 + 0x2Cu)); /* 0x0ACA7E neg.l */
    wr16(m, a4 + 0x16u, 0u);                   /* 0x0ACA82 */
    wr32(m, a4 + 0x28u, 0xFFFC0000u);          /* 0x0ACA88 */
    wr8(m, a4 + 0x24u, 0x18u);                 /* 0x0ACA90 */
out:
    r->a[7] += 4u;                             /* rts */
    return 0;
}
