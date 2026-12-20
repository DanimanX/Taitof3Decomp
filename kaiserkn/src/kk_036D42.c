/* ROM 0x036D42: CPU fighter reaction selector: pick action code D1 (D0=0) from opponent A3 state and distance D2.w, else continue at 0x036EBE. */
#include "kk_auto.h"

#define RET(v) do { r->d[1] = (uint32_t)(v); r->d[0] = 0u; r->a[7] += 4u; return 0; } while (0)
#define RETW(v) do { r->d[1] = set_word(r->d[1], (v)); r->d[0] = 0u; r->a[7] += 4u; return 0; } while (0)

int Kk_036D42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint16_t d2 = (uint16_t)r->d[2];
    uint32_t d6 = r->d[6];
    uint16_t st;

    if (rd16(m, r->a[2] + 0x11Eu) != 0u)                         /* 0x036D42 */
        return Kk_036EBE(m, r);
    st = rd16(m, a3 + 0x5Cu);
    if (!(r->d[7] & 0x20000000u) && st == 1u) {                  /* 0x036D4A */
        r->d[1] = 0u;                                            /* 0x036D5A */
        RET(0);
    }
    if (st == 6u || st == 7u || st == 8u) RET(-9);               /* 0x036D60 */
    if (d2 <= 0xA0u && st == 3u) RET(-4);                        /* 0x036D8A */
    if (d2 <= 0xA0u && (d6 & 0x20000000u)) {                     /* 0x036D9E */
        int16_t v = (int16_t)rd16(m, a3 + 0x58u);
        if (v >= 0x1C && v <= 0x1F) RET(-5);                     /* 0x036DAA */
    }
    if (st == 4u) RET(-6);                                       /* 0x036DC0 */
    if (st == 9u && d2 <= 0xD8u && d2 >= 0x50u) RET(-10);        /* 0x036DCE */
    if (st == 10u && d2 <= 0xB0u && d2 >= 0x46u) RET(-11);       /* 0x036DE8 */
    if (st == 12u && d2 <= 0xE8u && d2 >= 0x50u) RET(-10);       /* 0x036E02 */
    if (d2 <= 0x80u && st == 13u) RETW(0xFFF2u);                 /* 0x036E1C */
    if (!(d2 & 0x8000u) && d2 <= 0x3Eu) RETW(0xFFF4u);           /* 0x036E32 */
    if (!(d6 & 0x80000000u) && d2 >= 0x50u && d2 <= 0xA0u && (d6 & 0x20000000u))
        RETW(0xFFF3u);                                           /* 0x036E44 */
    if (st == 15u && d2 <= 0xA0u) RETW(0xFFF1u);                 /* 0x036E62 */
    if (st == 14u) RETW(0xFFF0u);                                /* 0x036E78 */
    if (rd16(m, a3 + 0x5Au) == 1u && d2 <= 0x72u) RET(-8);       /* 0x036E88 */
    if (st == 2u && d2 <= 0xA0u) RET(-2);                        /* 0x036E9C */
    if (st == 5u) RET(-7);                                       /* 0x036EB0 */
    return Kk_036EBE(m, r);
}
