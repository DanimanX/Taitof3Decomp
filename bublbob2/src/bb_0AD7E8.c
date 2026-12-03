/* ROM 0x0AD7E8: raise the display levels together. On overflow, cap them,
 * play the completion sound when enabled, and replace enemies with sparkles. */
#include "bb_auto.h"

/* ROM 0x0B0402: remove every active enemy and place a sparkle at its position. */
static int replace_enemies(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t kind = rd16(m, sp + 4u);                  /* 0x0B0406 */
    uint32_t enemy = 0x404148u;                         /* 0x0B040A */

    r->a[7] -= 12u;                                     /* 0x0B0402 saves D6-D7/A2 */
    for (unsigned i = 0; i < 16u; ++i) {                /* 0x0B0410, 0x0B0434 */
        if (rd8(m, enemy) & 0x80u) {                   /* 0x0B0414-0x0B0418 */
            wr32(m, enemy, 0u);                        /* 0x0B041A */
            push_word(m, r, kind);                      /* 0x0B041C */
            push_word(m, r, rd16(m, enemy + 6u));      /* 0x0B041E */
            push_word(m, r, rd16(m, enemy + 0xAu));    /* 0x0B0422 */
            push_long(m, r, 0x0B042Au);                 /* 0x0B0426 */
            if (Bb_0AFC24(m, r) < 0)
                return -1;
            r->a[7] += 6u;                              /* 0x0B042A */
        }
        enemy += 0x80u;                                 /* 0x0B042E */
    }
    r->a[7] = sp + 4u;                                  /* 0x0B0438-0x0B043C */
    return 0;
}

int Bb_0AD7E8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], levels = a5 + 0x6D68u;
    uint32_t next = (uint32_t)rd16(m, levels) + 0x0808u;

    wr16(m, levels, (uint16_t)next);                   /* 0x0AD7E8 */
    if (next > 0xFFFFu) {                              /* 0x0AD7EE */
        wr16(m, levels, 0xFFFFu);                      /* 0x0AD7F2 */
        if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
            rd8(m, a5 - 0x326Bu) == 2u) {              /* 0x0AD7F8-0x0AD818 */
            wr16(m, a5 - 0x32B4u, 0x48u);             /* 0x0AD81A */
            push_word(m, r, 0x48u);                     /* 0x0AD820 */
            push_long(m, r, 0x0AD82Au);                 /* 0x0AD824 */
            if (Bb_0F42E6(m, r) < 0)
                return -1;
            r->a[7] += 2u;                              /* 0x0AD82A */
        }
        push_word(m, r, 0xB5u);                         /* 0x0AD82C */
        push_long(m, r, 0x0AD836u);                     /* 0x0AD830 */
        if (replace_enemies(m, r) < 0)
            return -1;
        r->a[7] += 2u;                                  /* 0x0AD836 */
        wr32(m, r->a[4], 0u);                           /* 0x0AD83A */
    }
    r->a[7] += 4u;                                      /* 0x0AD7F0 / 0x0AD83C */
    return 0;
}
