/* ROM 0x01B926: when the round target count A5+0xF8 differs from A5+0x1E2, scan
 * the 16 enemies at A5-0x3EB8 (0x80 apart); if exactly one is hit (+0x3E != 0),
 * delayed (+0x58 == 4), or has +0x58 < 2, call 0x01B8E2 to enrage (bit 4 of
 * +1, +0xE = 0x98).
 * Fix: 0x01B8E2's own movem.l d1/a6,-(a7) save (8 bytes at SP-24..SP-17) is
 * written, and the scan's dbra leaves d1 = 0xFFFF for that save. */
#include "bb_auto.h"

/* ROM 0x01B8E2: enrage every live enemy without bit 7 of +3 that is hit or has
 * +0x58 < 2 (sets bit 4 of +1 and +0xE = 0x98). */
static void h_01B8E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[5] - 0x3EB8u;           /* 0x01B8E6 */
    uint32_t sp = r->a[7];
    int i;

    r->a[7] = sp - 8u;                         /* 0x01B8E2 movem.l d1/a6,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);            /* saved d1 = 0x0000FFFF */
    wr32(m, r->a[7] + 4u, r->a[6]);            /* saved a6 = A5-0x3EB8+0x800 */

    for (i = 0x0F; i >= 0; i--) {              /* 0x01B8EA move.w #$f,d1 ... dbra */
        if ((rd8(m, a6) & 0x80u) && !(rd8(m, a6 + 3u) & 0x80u)) { /* 0x01B8EE-0x01B8F4 */
            if (rd16(m, a6 + 0x3Eu) != 0u ||   /* 0x01B8FC */
                ((uint16_t)(rd16(m, a6 + 0x58u) - 2u) & 0x8000u)) { /* 0x01B904 cmpi.w #2 ; bpl */
                wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x10u)); /* 0x01B90C */
                wr8(m, a6 + 0x0Eu, 0x98u);     /* 0x01B912 */
            }
        }
        a6 += 0x80u;                           /* 0x01B918 */
    }
    r->a[7] = sp;                              /* 0x01B920 movem.l (a7)+,d1/a6 */
    r->a[7] += 4u;                             /* 0x01B924 rts */
}

int Bb_01B926(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t d1 = rd16(m, a5 + 0x00F8u);       /* 0x01B926 */
    uint32_t sv1, sva0 = r->a[0], sva6 = r->a[6];
    uint32_t a6, a0;
    int i;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if (d1 == rd16(m, a5 + 0x01E2u))           /* 0x01B92A-0x01B92E */
        goto out;
    sv1 = r->d[1];
    wr32(m, sp - 12u, sv1); wr32(m, sp - 8u, sva0); wr32(m, sp - 4u, sva6); /* 0x01B930 movem.l */
    r->a[7] = sp - 12u;
    a6 = a5 - 0x3EB8u;                         /* 0x01B934 */
    a0 = 0u;                                   /* 0x01B938 */
    for (i = 0x0F; i >= 0; i--) {              /* 0x01B93E move.w #$f,d1 ... dbra */
        if (rd8(m, a6) & 0x80u) {              /* 0x01B942 */
            uint16_t s58 = rd16(m, a6 + 0x58u);
            if (rd16(m, a6 + 0x3Eu) != 0u || s58 == 4u || /* 0x01B948-0x01B950 */
                ((uint16_t)(s58 - 2u) & 0x8000u)) { /* 0x01B958 cmpi.w #2 ; bpl */
                if (a0 != 0u)                  /* 0x01B960 */
                    goto restore;
                a0 = a6;                       /* 0x01B968 */
            }
        }
        a6 += 0x80u;                           /* 0x01B96A */
    }
    if (a0 != 0u) {                            /* 0x01B972 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0000FFFFu; /* 0x01B93E dbra d1 -> 0xFFFF */
        r->a[6] = a6;                          /* 0x01B96A scan left a6 at A5-0x3EB8+0x800 */
        push_long(m, r, 0x0001B97Eu);          /* 0x01B97A bsr.w 0x01B8E2 */
        h_01B8E2(m, r);
    }
restore:
    r->d[1] = sv1; r->a[0] = sva0; r->a[6] = sva6; /* 0x01B97E movem.l (a7)+ */
out:
    r->a[7] = sp + 4u;                         /* 0x01B982 rts */
    return 0;
}
