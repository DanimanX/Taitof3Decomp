/* ROM 0x006B22: right-to-left decimal digit writer. Frame args (A6):
 * +8 word value, +0xA long destination pointer, +0xE word fill byte,
 * +0x10 word field width. Writes a NUL at dst+width, then the value's decimal
 * digits backwards from there (at most width-1 digits, stopping when the
 * quotient reaches 0), then pads left with the fill byte down to dst. */
#include "ea_auto.h"

/* divu.w D1w,D7 (32-bit dividend / 16-bit divisor): quotient in the low word,
 * remainder in the high word; Dn unchanged on overflow. */
static void h_divu10(uint32_t *dn)
{
    uint32_t q = *dn / 10u;
    uint32_t rem = *dn % 10u;
    if (q <= 0xFFFFu)
        *dn = (rem << 16) | q;
}

int Ea_006B22(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    uint32_t a6, a0, d7;
    uint16_t d1, d2;
    uint8_t digit;

    push_long(m, r, r->a[6]);                     /* 0x006B22 link.w a6,#$0 */
    a6 = r->a[7];
    push_movem(m, r, 0x0186u);                    /* 0x006B26 movem.l d1-d2/d7/a0 */
    d1 = 10;                                      /* 0x006B3C moveq #$a,d1 */

    d7 = rd16(m, a6 + 0x08u);                     /* 0x006B2A..2C moveq #0 ; move.w $8(a6),d7 */
    a0 = rd32(m, a6 + 0x0Au);                     /* 0x006B30 movea.l $a(a6),a0 */
    d2 = rd16(m, a6 + 0x10u);                     /* 0x006B34 move.w $10(a6),d2 */
    a0 += (uint32_t)(int32_t)(int16_t)d2;         /* 0x006B38 adda.w d2,a0 */
    wr8(m, a0, 0u);                               /* 0x006B3A clr.b (a0) */

    d2 = (uint16_t)(d2 - 1u);                     /* 0x006B3E subq.w #1,d2 */
    if ((int16_t)d2 > 0) {                        /* 0x006B40 ble 0x6B54 */
        for (;;) {
            /* 0x006B42 divu.w d1,d7 ; 0x006B44 swap d7 ; 0x006B46 addi.b #$30 */
            h_divu10(&d7);
            d7 = (d7 << 16) | (d7 >> 16);
            digit = (uint8_t)((d7 & 0xFFu) + 0x30u);
            d7 = (d7 & 0xFFFFFF00u) | digit;
            a0 -= 1u;                             /* 0x006B4A move.b d7,-(a0) */
            wr8(m, a0, digit);
            d7 &= 0xFFFF0000u;                    /* 0x006B4C clr.w d7 */
            d7 = (d7 << 16) | (d7 >> 16);         /* 0x006B4E swap d7 */

            if (d7 == 0u)                         /* 0x006B50 dbeq d2: Z set -> fall through */
                break;
            d2 = (uint16_t)(d2 - 1u);
            if (d2 == 0xFFFFu)                    /* the counter ran out */
                break;
        }
    }

    d1 = rd16(m, a6 + 0x0Eu);                     /* 0x006B54 move.w $e(a6),d1 */
    for (;;) {
        d2 = (uint16_t)(d2 - 1u);                 /* 0x006B58 subq.w #1,d2 */
        if ((int16_t)d2 < 0)                      /* 0x006B5A blt 0x6B60 */
            break;
        a0 -= 1u;                                 /* 0x006B5C move.b d1,-(a0) */
        wr8(m, a0, (uint8_t)d1);
    }

    r->d[1] = rd32(m, r->a[7] + 0u);              /* 0x006B60 movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = a6;                                 /* 0x006B64 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] = sp + 4u;                            /* 0x006B66 rts */
    return 0;
}
