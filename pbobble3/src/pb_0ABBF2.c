/* ROM 0x0ABBF2: Update player character animation state, sound, and sprite draw. */
#include "pb_auto.h"

int Pb_0ABBF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d2 = (uint32_t)rd8(m, a0 + 0x56u);     /* 0x0ABBF2..0x0ABBF4 */
    r->d[2] = d2;

    if ((uint8_t)d2 != rd8(m, a0 + 0x57u)) {        /* 0x0ABBF8..0x0ABBFC */
        if (rd8(m, a0 + 0x3Fu) == 5u && (uint8_t)d2 >= 2u && (uint8_t)d2 < 5u) { /* 0x0ABBFE..0x0ABC14 */
            wr8(m, 0x0041F841u, (uint8_t)(rd8(m, 0x0041F841u) & ~0x01u)); /* 0x0ABC16 */
            wr8(m, a0 + 0xC8u, 0u);                 /* 0x0ABC1E */
            wr8(m, a0 + 0xC9u, 0u);                 /* 0x0ABC22 */
            wr8(m, a0 + 0xCAu, 0u);                 /* 0x0ABC26 */
        }
        wr8(m, a0 + 0x57u, (uint8_t)d2);            /* 0x0ABC2A */
        wr8(m, a0 + 0x58u, 0u);                     /* 0x0ABC2E */
        wr8(m, a0 + 0x59u, 0u);                     /* 0x0ABC32 */
        wr8(m, a0 + 0x5Cu, 0u);                     /* 0x0ABC36 */
        wr8(m, a0 + 0x5Du, 0u);                     /* 0x0ABC3A */
        wr8(m, a0 + 0xC4u, 0u);                     /* 0x0ABC3E */
        wr8(m, a0 + 0xC5u, 0u);                     /* 0x0ABC42 */
        wr8(m, a0 + 0xC6u, 0u);                     /* 0x0ABC46 */
        wr8(m, a0 + 0xC7u, 0u);                     /* 0x0ABC4A */
    }

    uint8_t save6 = rd8(m, a0 + 6u);                /* 0x0ABC4E */
    uint8_t save7 = rd8(m, a0 + 7u);                /* 0x0ABC52 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | save6;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | save7;
    wr8(m, a0 + 6u, rd8(m, a0 + 0x58u));            /* 0x0ABC56 */
    wr8(m, a0 + 7u, rd8(m, a0 + 0x59u));            /* 0x0ABC5C */

    push_long(m, r, 0x000ABC68u);                   /* 0x0ABC62 jsr $ae492.l */
    if (Pb_0AE492(m, r) < 0) return -1;

    wr8(m, a0 + 0x58u, rd8(m, a0 + 6u));            /* 0x0ABC68 */
    wr8(m, a0 + 0x59u, rd8(m, a0 + 7u));            /* 0x0ABC6E */
    wr8(m, a0 + 6u, (uint8_t)(r->d[0] & 0xFFu));    /* 0x0ABC74 */
    wr8(m, a0 + 7u, (uint8_t)(r->d[1] & 0xFFu));    /* 0x0ABC78 */

    if ((rd8(m, a0) & 0x04u) != 0u) {               /* 0x0ABC7C..0x0ABC80 */
        uint8_t st = rd8(m, a0 + 0x56u);
        if (st != 8u && st != 9u && st != 10u) {    /* 0x0ABC82..0x0ABC98 */
            if ((rd8(m, 0x0041F83Eu) & 0x02u) != 0u) { /* 0x0ABC9A..0x0ABCA2 */
                wr8(m, a0 + 0x56u, 7u);             /* 0x0ABCDE */
            } else if (rd16(m, 0x0041F76Cu) == 1u) { /* 0x0ABCA4..0x0ABCAC */
                wr8(m, a0 + 0x56u, 1u);             /* 0x0ABCCE */
            } else {
                uint8_t b = ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) /* 0x0ABCAE..0x0ABCB6 */
                    ? rd8(m, 0x0041F83Cu)           /* 0x0ABCC4 */
                    : rd8(m, 0x0041F83Du);          /* 0x0ABCB8 */
                if ((b & 0x02u) != 0u) {            /* 0x0ABCC0, 0x0ABCCC */
                    wr8(m, a0 + 0x56u, 6u);         /* 0x0ABCD6..0x0ABCDC */
                } else {                            /* 0x0ABCC2 */
                    wr8(m, a0 + 0x56u, 1u);         /* 0x0ABCCE..0x0ABCD4 */
                }
            }
        }
    }

    r->a[7] += 4u;                                  /* 0x0ABCE4 rts */
    return 0;
}
