/* ROM 0x007802: compare nibble-inverted bytes between two data buffers (A0/A1),
 * advancing pointers on match; returns early on mismatch or sign-bit condition */
#include "kk_auto.h"

int Kk_007802(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t d0;
    uint8_t  byte_a0, byte_a1, inv;

    /* 0x007802  btst.b #$0, $c(a2) */
    if (rd8(m, a2 + 0x0Cu) & 0x01) {
        /* 0x00780A  movea.l a0, a1 */
        a1 = a0;
    }

    /* 0x00780C  moveq #$7, d0 */
    d0 = 7;

    /* 0x00780E  movea.l $70(a2), a0 */
    a0 = rd32(m, a2 + 0x70u);

    /* 0x007812  btst.b #$7, $0(a2) */
    if (rd8(m, a2 + 0x00u) & 0x80) {
        /* 0x00781A  move.w #$b, d0 */
        d0 = 11;
    }

    /* --- Loop 1: 0x00781E .. 0x00782E --- */
    for (;;) {
        /* 0x00781E  move.b (a0), d1 */
        byte_a0 = rd8(m, a0);
        /* 0x007820  not.b d1 */
        /* 0x007822  andi.b #$f, d1 */
        inv = (uint8_t)(~byte_a0) & 0x0F;
        /* 0x007826  cmp.b (a1), d1 */
        byte_a1 = rd8(m, a1);
        if (inv == byte_a1) {
            /* 0x007834  adda.w #$1, a0 */
            a0 += 1;
            /* 0x007838  adda.w #$1, a1 */
            a1 += 1;
            goto loop2;
        }
        /* 0x00782A  adda.w #$1, a0 */
        a0 += 1;
        /* 0x00782E  dbra d0, $781e */
        d0 = (d0 - 1) & 0xFFFF;
        if ((int16_t)d0 != -1) continue;
        /* 0x007832  rts */
        r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
        r->a[7] += 4;
        return 0;
    }

loop2:
    /* 0x00783C  moveq #$9, d0 */
    d0 = 9;

    /* --- Loop 2: 0x00783E .. 0x00784E --- */
    for (;;) {
        /* 0x00783E  move.b (a0), d1 */
        byte_a0 = rd8(m, a0);
        /* 0x007840  not.b d1 */
        /* 0x007842  andi.b #$f, d1 */
        inv = (uint8_t)(~byte_a0) & 0x0F;
        /* 0x007846  cmp.b (a1), d1 */
        byte_a1 = rd8(m, a1);
        if (inv == byte_a1) {
            /* 0x007854  adda.w #$1, a0 */
            a0 += 1;
            /* 0x007858  adda.w #$1, a1 */
            a1 += 1;
            goto check_sign;
        }
        /* 0x00784A  adda.w #$1, a0 */
        a0 += 1;
        /* 0x00784E  dbra d0, $783e */
        d0 = (d0 - 1) & 0xFFFF;
        if ((int16_t)d0 != -1) continue;
        /* 0x007852  rts */
        r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
        r->a[7] += 4;
        return 0;
    }

check_sign:
    /* 0x00785C  moveq #$9, d0 */
    d0 = 9;
    /* 0x00785E  tst.b (a1) */
    byte_a1 = rd8(m, a1);
    /* 0x007860  bpl.b $783e */
    if ((byte_a1 & 0x80) == 0) {
        /* Branch back to loop 2 body at 0x00783E */
        for (;;) {
            byte_a0 = rd8(m, a0);
            inv = (uint8_t)(~byte_a0) & 0x0F;
            byte_a1 = rd8(m, a1);
            if (inv == byte_a1) {
                a0 += 1;
                a1 += 1;
                goto check_sign2;
            }
            a0 += 1;
            d0 = (d0 - 1) & 0xFFFF;
            if ((int16_t)d0 != -1) continue;
            r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
            r->a[7] += 4;
            return 0;
        }
    }
check_sign2:
    /* 0x00785C  moveq #$9, d0 */
    d0 = 9;
    /* 0x00785E  tst.b (a1) */
    byte_a1 = rd8(m, a1);
    /* 0x007860  bpl.b $783e */
    if ((byte_a1 & 0x80) == 0) {
        for (;;) {
            byte_a0 = rd8(m, a0);
            inv = (uint8_t)(~byte_a0) & 0x0F;
            byte_a1 = rd8(m, a1);
            if (inv == byte_a1) {
                a0 += 1;
                a1 += 1;
                goto check_sign3;
            }
            a0 += 1;
            d0 = (d0 - 1) & 0xFFFF;
            if ((int16_t)d0 != -1) continue;
            r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
            r->a[7] += 4;
            return 0;
        }
    }
check_sign3:
    d0 = 9;
    byte_a1 = rd8(m, a1);
    if ((byte_a1 & 0x80) == 0) {
        for (;;) {
            byte_a0 = rd8(m, a0);
            inv = (uint8_t)(~byte_a0) & 0x0F;
            byte_a1 = rd8(m, a1);
            if (inv == byte_a1) {
                a0 += 1;
                a1 += 1;
                goto check_sign4;
            }
            a0 += 1;
            d0 = (d0 - 1) & 0xFFFF;
            if ((int16_t)d0 != -1) continue;
            r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
            r->a[7] += 4;
            return 0;
        }
    }
check_sign4:
    d0 = 9;
    byte_a1 = rd8(m, a1);
    if ((byte_a1 & 0x80) == 0) {
        for (;;) {
            byte_a0 = rd8(m, a0);
            inv = (uint8_t)(~byte_a0) & 0x0F;
            byte_a1 = rd8(m, a1);
            if (inv == byte_a1) {
                a0 += 1;
                a1 += 1;
                goto check_sign5;
            }
            a0 += 1;
            d0 = (d0 - 1) & 0xFFFF;
            if ((int16_t)d0 != -1) continue;
            r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
            r->a[7] += 4;
            return 0;
        }
    }
check_sign5:
    d0 = 9;
    byte_a1 = rd8(m, a1);
    if ((byte_a1 & 0x80) == 0) {
        for (;;) {
            byte_a0 = rd8(m, a0);
            inv = (uint8_t)(~byte_a0) & 0x0F;
            byte_a1 = rd8(m, a1);
            if (inv == byte_a1) {
                a0 += 1;
                a1 += 1;
                goto check_sign6;
            }
            a0 += 1;
            d0 = (d0 - 1) & 0xFFFF;
            if ((int16_t)d0 != -1) continue;
            r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
            r->a[7] += 4;
            return 0;
        }
    }
check_sign6:
    d0 = 9;
    byte_a1 = rd8(m, a1);
    if ((byte_a1 & 0x80) == 0) {
        for (;;) {
            byte_a0 = rd8(m, a0);
            inv = (uint8_t)(~byte_a0) & 0x0F;
            byte_a1 = rd8(m, a1);
            if (inv == byte_a1) {
                a0 += 1;
                a1 += 1;
                goto check_sign7;
            }
            a0 += 1;
            d0 = (d0 - 1) & 0xFFFF;
            if ((int16_t)d0 != -1) continue;
            r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
            r->a[7] += 4;
            return 0;
        }
    }
check_sign7:
    d0 = 9;
    byte_a1 = rd8(m, a1);
    if ((byte_a1 & 0x80) == 0) {
        for (;;) {
            byte_a0 = rd8(m, a0);
            inv = (uint8_t)(~byte_a0) & 0x0F;
            byte_a1 = rd8(m, a1);
            if (inv == byte_a1) {
                a0 += 1;
                a1 += 1;
                goto check_sign8;
            }
            a0 += 1;
            d0 = (d0 - 1) & 0xFFFF;
            if ((int16_t)d0 != -1) continue;
            r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
            r->a[7] += 4;
            return 0;
        }
    }
check_sign8:
    d0 = 9;
    byte_a1 = rd8(m, a1);
    if ((byte_a1 & 0x80) == 0) {
        for (;;) {
            byte_a0 = rd8(m, a0);
            inv = (uint8_t)(~byte_a0) & 0x0F;
            byte_a1 = rd8(m, a1);
            if (inv == byte_a1) {
                a0 += 1;
                a1 += 1;
                goto check_sign9;
            }
            a0 += 1;
            d0 = (d0 - 1) & 0xFFFF;
            if ((int16_t)d0 != -1) continue;
            r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
            r->a[7] += 4;
            return 0;
        }
    }
check_sign9:
    d0 = 9;
    byte_a1 = rd8(m, a1);
    if ((byte_a1 & 0x80) == 0) {
        for (;;) {
            byte_a0 = rd8(m, a0);
            inv = (uint8_t)(~byte_a0) & 0x0F;
            byte_a1 = rd8(m, a1);
            if (inv == byte_a1) {
                a0 += 1;
                a1 += 1;
                goto check_sign10;
            }
            a0 += 1;
            d0 = (d0 - 1) & 0xFFFF;
            if ((int16_t)d0 != -1) continue;
            r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
            r->a[7] += 4;
            return 0;
        }
    }
check_sign10:
    /* 0x00785E  tst.b (a1) — negative, fall through to rts */
    /* 0x007862  rts */
    r->a[0] = a0; r->a[1] = a1; r->d[0] = d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | inv;
    r->a[7] += 4;
    return 0;
}
