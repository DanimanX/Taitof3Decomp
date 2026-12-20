/* ROM 0x02B3E6: CPU fighter reaction selector: pick action code D1 (D0=0) from opponent A3 state and distance D2.w, else continue at 0x02B568. */
#include "kk_auto.h"

#define RET(v) do { r->d[1] = (uint32_t)(v); r->d[0] = 0u; r->a[7] += 4u; return 0; } while (0)
#define RETW(v) do { r->d[1] = set_word(r->d[1], (v)); r->d[0] = 0u; r->a[7] += 4u; return 0; } while (0)

int Kk_02B3E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d2 = (uint16_t)r->d[2];
    uint32_t d6 = r->d[6];
    uint16_t st;

    if (rd16(m, r->a[2] + 0x11Eu) != 0u)                         /* 0x02B3E6 */
        return Kk_02B568(m, r);
    st = rd16(m, a3 + 0x5Cu);
    if (!(r->d[7] & 0x20000000u) && d2 <= 0xA8u && d2 >= 0x40u && st == 1u &&
        !(rd8(m, rd32(m, a3 + 0x2Cu) + 1u) & 0x80u)) {           /* 0x02B3EE */
        r->d[1] = 0u;                                            /* 0x02B414 */
        RET(0);
    }
    if (st == 6u || st == 7u || st == 8u) RET(-9);               /* 0x02B41A */
    if (d2 <= 0xA0u && st == 3u) RET(-4);                        /* 0x02B444 */
    if (d2 <= 0xA0u && (d6 & 0x20000000u)) {                     /* 0x02B458 */
        int16_t v = (int16_t)rd16(m, a3 + 0x58u);
        if (v >= 0x1C && v <= 0x1F) RET(-5);                     /* 0x02B464 */
    }
    if (st == 4u) RET(-6);                                       /* 0x02B47A */
    if (st == 9u && d2 <= 0xC8u && d2 >= 0x50u) RET(-10);        /* 0x02B488 */
    if (st == 10u && d2 <= 0x9Cu && d2 >= 0x46u) RET(-11);       /* 0x02B4A2 */
    if (st == 12u && d2 <= 0xC8u && d2 >= 0x50u) RET(-10);       /* 0x02B4BC */
    if (d2 <= 0x80u && st == 13u) RETW(0xFFF2u);                 /* 0x02B4D6 */
    if (!(d2 & 0x8000u) && d2 <= 0x44u) RETW(0xFFF4u);           /* 0x02B4EC */
    if (!(d6 & 0x80000000u) && d2 >= 0x50u && d2 <= 0xB0u && (d6 & 0x20000000u))
        RETW(0xFFF3u);                                           /* 0x02B4FE */
    if (st == 15u && d2 <= 0xA0u) RETW(0xFFF1u);                 /* 0x02B51C */
    if (rd16(m, a3 + 0x5Au) == 1u && d2 <= 0x72u) RET(-8);       /* 0x02B532 */
    if (st == 2u && d2 <= 0xA0u) RET(-2);                        /* 0x02B546 */
    if (st == 5u) RET(-7);                                       /* 0x02B55A */
    return Kk_02B568(m, r);
}
