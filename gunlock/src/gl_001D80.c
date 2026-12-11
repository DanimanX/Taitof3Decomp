/* ROM 0x001D80: Draw the unsigned byte in D0 as up to three decimal digits. */
#include "gl_auto.h"

int Gl_001D80(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                    /* 0x001D80 */
    r->d[0] &= 0xFFu;                                      /* 0x001D82 */
    if (r->d[0] != 0u) {                                   /* 0x001D88 */
        r->a[0] += 0x180u;                                 /* 0x001D8A */
        r->d[2] = set_word(r->d[2], 2u);                    /* 0x001D8E */
        do {
            uint32_t value = r->d[0];
            uint32_t remainder = value % 10u;
            r->d[0] = (remainder << 16) | (value / 10u);     /* 0x001D92 */
            if (r->d[0] == 0u) {                            /* 0x001D96..0x001D98 */
                do {
                    r->a[0] -= 0x80u;                       /* 0x001DB8 */
                    wr16(m, r->a[0], 0u);                   /* 0x001DBC */
                    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
                } while ((uint16_t)r->d[2] != 0xFFFFu);      /* 0x001DBE */
                break;
            }
            /* 0x001D9A..0x001DA0 Swap and add the ASCII digit base. */
            r->d[1] = (r->d[1] & 0xFFFFFF00u) | (remainder + 0x30u);
            r->a[0] -= 0x80u;                               /* 0x001DA2 */
            wr16(m, r->a[0], (uint16_t)r->d[1]);            /* 0x001DA6 */
            r->d[0] = value / 10u;                          /* 0x001DA8..0x001DAA */
            r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - 1u));
        } while ((uint16_t)r->d[2] != 0xFFFFu);             /* 0x001DAC */
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x20u;          /* 0x001DCA */
        wr16(m, r->a[0], (uint16_t)r->d[1]);                /* 0x001DCE */
        wr16(m, r->a[0] + 0x80u, (uint16_t)r->d[1]);        /* 0x001DD0 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0x30u;          /* 0x001DD4 */
        wr16(m, r->a[0] + 0x100u, (uint16_t)r->d[1]);       /* 0x001DD8 */
    }

    r->a[0] += 0x180u;                 /* 0x001DB0 / 0x001DC2 / 0x001DDC */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7]));           /* 0x001DB4 / 0x001DC6 / 0x001DE0 */
    r->a[7] += 6u;                     /* Restore D2.w and RTS at 0x001DB6 / 0x001DC8 / 0x001DE2. */
    return 0;
}
