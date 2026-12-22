/* ROM 0x05C496: overlay tile-cycle animation slots (20 pointers at 0x05C688). D0.l < 0: start slot
 * D0.b at tile A0 (D1.w 0x1010 and D0.w sign choose the sequence); D0.l >= 0: step every slot. */
/* DATA 0x05C688-0x05C6D7: 20 pointers to the animation slots, read through a1 at 0x05C4AA, 0x05C4BE.. and 0x05C55C */
#include "kk_auto.h"

int Kk_05C496(const f3mem_t *m, f3regs_t *r)
{
    int wide = (uint16_t)r->d[1] != 0x1010u;
    uint32_t a1, a2;

    push_long(m, r, r->a[3]);                                      /* 0x05C496 movem.l a0-a3, -(a7) */
    push_long(m, r, r->a[2]);
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);

    if ((int32_t)r->d[0] < 0) {                                    /* 0x05C49A..0x05C49C tst.l d0 ; bmi.w $5c512 */
        if (!wide) {                                               /* 0x05C512..0x05C516 cmpi.w #$1010, d1 ; bne.w $5c524 */
            if ((int16_t)r->d[0] < 0)                              /* 0x05C51A..0x05C51C tst.w d0 ; bmi.w $5c53e */
                a2 = 0x0005C674u;                                  /* 0x05C53E..0x05C542 lea.l $5c674(pc), a2 ; bra.w $5c54e */
            else
                a2 = 0x0005C67Fu;                                  /* 0x05C520 bra.w $5c546 ; 0x05C546..0x05C54A lea.l $5c67f(pc), a2 ; bra.w $5c54e */
        } else {
            if ((int16_t)r->d[0] < 0)                              /* 0x05C524..0x05C526 tst.w d0 ; bmi.w $5c52e */
                a2 = 0x0005C662u;                                  /* 0x05C52E..0x05C532 lea.l $5c662(pc), a2 ; bra.w $5c54e */
            else
                a2 = 0x0005C66Bu;                                  /* 0x05C52A bra.w $5c536 ; 0x05C536..0x05C53A lea.l $5c66b(pc), a2 ; bra.w $5c54e */
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFu) << 2)); /* 0x05C54E..0x05C554 andi.w #$ff, d0 ; add.w d0, d0 x2 */
        a1 = rd32(m, 0x0005C688u + (r->d[0] & 0xFFFFu));           /* 0x05C556..0x05C55C lea.l $5c688.l, a1 ; movea.l (a1, d0.w), a1 */
        wr8(m, a1, 1u);                                            /* 0x05C560 move.b #$1, (a1) */
        wr32(m, a1 + 8u, r->a[0]);                                 /* 0x05C564 move.l a0, $8(a1) */
        wr32(m, a1 + 4u, a2);                                      /* 0x05C568..0x05C56C move.l a2, $4(a1) ; bra.w $5c4a4 */
    } else {
        uint32_t tab = 0x0005C688u;                                /* 0x05C4A0 bra.w $5c4aa ; 0x05C4AA lea.l $5c688(pc), a1 */
        uint16_t n;

        if (!wide)                                                 /* 0x05C4AE..0x05C4B2 cmpi.w #$1010, d1 ; bne.w $5c4be */
            n = 9u;                                                /* 0x05C4B6..0x05C4BA move.w #$9, d0 ; bra.w $5c4c2 */
        else
            n = 0x13u;                                             /* 0x05C4BE move.w #$13, d0 */
        do {
            uint32_t s = rd32(m, tab);                             /* 0x05C4C2 movea.l (a1), a0 */

            if (rd32(m, s) != 0u) {                                /* 0x05C4C4..0x05C4C6 tst.l (a0) ; beq.w $5c4fe */
                if ((int8_t)rd8(m, s) < 1) {                       /* 0x05C4CA..0x05C4CE cmpi.b #$1, (a0) ; blt.w $5c4fc */
                    wr8(m, s, (uint8_t)(rd8(m, s) + 1u));          /* 0x05C4FC addq.b #$1, (a0) */
                } else {
                    uint32_t a3 = rd32(m, s + 8u);                 /* 0x05C4D6 movea.l $8(a0), a3 */

                    a2 = rd32(m, s + 4u);                          /* 0x05C4D2 movea.l $4(a0), a2 */
                    if (!wide)                                     /* 0x05C4DA..0x05C4DE cmpi.w #$1010, d1 ; bne.w $5c4e8 */
                        wr8(m, a3, rd8(m, a2));                    /* 0x05C4E2..0x05C4E4 move.b (a2), (a3) ; bra.w $5c4ec */
                    else
                        wr8(m, a3 + 1u, rd8(m, a2));               /* 0x05C4E8 move.b (a2), $1(a3) */
                    a2 += 1u;                                      /* 0x05C4EC addq.w #$1, a2 */
                    if (rd8(m, a2) == 0u) {                        /* 0x05C4EE..0x05C4F0 tst.b (a2) ; beq.w $5c508 */
                        wr32(m, s, 0u);                            /* 0x05C508..0x05C50E move.l #$0, (a0) ; bra.w $5c4fe */
                    } else {
                        wr32(m, s + 4u, a2);                       /* 0x05C4F4 move.l a2, $4(a0) */
                        wr8(m, s, 1u);                             /* 0x05C4F8..0x05C4FC move.b #$0, (a0) ; addq.b #$1, (a0) */
                    }
                }
            }
            tab += 4u;                                             /* 0x05C4FE addq.w #$4, a1 */
            n = (uint16_t)(n - 1u);                                /* 0x05C500 dbra d0, $5c4c2 */
        } while (n != 0xFFFFu);
        r->d[0] = set_word(r->d[0], n);                            /* 0x05C504 bra.w $5c4a4 */
    }
    r->a[7] += 20u;                                                /* 0x05C4A4..0x05C4A8 movem.l (a7)+, a0-a3 (unchanged) ; rts */
    return 0;
}
