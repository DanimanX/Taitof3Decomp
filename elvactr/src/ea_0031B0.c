/* ROM 0x0031B0: consume one pending entry of the request table indexed by the
 * object bytes at (A0)/(A0+2): if the word slot at A5-0x6152+idx*2 is set and
 * the byte slot at A5-0x6171+idx is non-zero, clear both and stage a 0x058F
 * message (index, sub-index, saved byte) at A5-0x7E2C, then flush it with the
 * 0x002E8C queue copy. */
#include "ea_auto.h"

int Ea_0031B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2, a3;
    uint32_t d0 = 0u;
    int32_t idx;

    r->d[0] = 0u;                                     /* 0x0031B0 moveq #$0,d0 */
    d0 = rd8(m, a0);                                  /* 0x0031B2 move.b (a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d0 & 0xFFu);

    d0 = (uint16_t)(d0 - 1u);                         /* 0x0031B4 subi.w #$1,d0 */
    d0 = (uint16_t)(d0 << 3);                         /* 0x0031B8 asl.w #$3,d0 */

    /* 0x0031BA add.b $2(a0),d0 */
    d0 = (d0 & ~0xFFu) | ((d0 + rd8(m, a0 + 2u)) & 0xFFu);
    r->d[0] = d0;

    idx = (int32_t)(int16_t)(uint16_t)d0;              /* d0.w sign-extended */

    a3 = a5 + (uint32_t)(int32_t)(int16_t)0x9EAEu + (uint32_t)(idx * 2); /* 0x0031BE */
    if (rd16(m, a3) == 0u) {                          /* 0x0031C4 tst.w (a3) ; beq */
        r->a[3] = a3;
        r->a[7] += 4u;
        return 0;
    }

    a2 = a5 + (uint32_t)(int32_t)(int16_t)0x9E8Fu + (uint32_t)idx; /* 0x0031C8 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a2);             /* 0x0031CE move.b (a2),d0 */
    r->d[0] = d0;
    if ((d0 & 0xFFu) == 0u) {                         /* 0x0031D0 beq */
        r->a[2] = a2;
        r->a[3] = a3;
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a3, 0u);                                  /* 0x0031D2 clr.w (a3) */
    wr8(m, a2, 0u);                                   /* 0x0031D4 clr.b (a2) */

    a2 = a5 - 0x7E2Cu;                                /* 0x0031D6 lea.l -$7e2c(a5),a2 */
    wr16(m, a2, 0x058Fu);                             /* 0x0031DA move.w #$58f,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                           /* 0x0031DE move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                      /* 0x0031E0 move.b $2(a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, (uint8_t)d0);                          /* 0x0031E4 move.b d0,(a2)+ */
    a2 += 1u;

    push_long(m, r, 0x0031ECu);                       /* 0x0031E6 bsr.w $2e8c */
    Ea_002E8C(m, r);

    r->a[2] = a2;
    r->a[3] = a3;
    r->a[7] += 4u;                                    /* 0x0031EA rts */
    return 0;
}
