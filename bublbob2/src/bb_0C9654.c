/* ROM 0x0C9654: process pending player list at A5+0x6EA6 (flags A5+0x6ED0):
 * run slot handlers at A5-0x43B8 (+0x30 -> 0x0C96D8 table) or mark matching slots.
 * Stack: 0x0C96E2's movem.l d0/a0-a3,-(a7) save and its 0x0C9692 return address are written. */
#include "bb_auto.h"

/* ROM 0x0C96E2: clear +0x30(A2), transfer +0x3C(A2) to another active slot matching A1 if different from A1, and increment D2. */
static int sub_0C96E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a1 = r->a[1], a2 = r->a[2];
    uint32_t sp = r->a[7];
    uint32_t a3;

    push_movem(m, r, 0x0F01u);                 /* 0x0C96E2 movem.l d0/a0-a3,-(a7) */
    wr8(m, a2 + 0x30u, 0u);                    /* 0x0C96E6 */
    a3 = rd32(m, a2 + 0x3Cu);                  /* 0x0C96EA */
    if (a3 != a1) {                            /* 0x0C96EE-0x0C96F0 */
        uint32_t a0 = a5 - 0x43B8u;            /* 0x0C96F6 */
        uint16_t d0 = 3u;                      /* 0x0C96FA */

        wr32(m, a2 + 0x3Cu, 0u);               /* 0x0C96F2 */
        do {
            if (rd8(m, a0) & 0x80u) {          /* 0x0C96FC-0x0C9700 */
                if (rd32(m, a0 + 0x3Cu) == a1) { /* 0x0C9702-0x0C9708 */
                    wr32(m, a0 + 0x3Cu, a3);   /* 0x0C970A */
                    break;                     /* 0x0C970E */
                }
            }
            a0 += 0x40u;                       /* 0x0C9710 */
            d0 = (uint16_t)(d0 - 1u);          /* 0x0C9714 */
        } while (d0 != 0xFFFFu);
    }
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 1u)); /* 0x0C971C */
    r->a[7] = sp + 4u;                         /* 0x0C971E rts (after the 20-byte movem pop) */
    return 0;
}

int Bb_0C9654(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x6EA6u;                /* 0x0C9654 */
    uint32_t d1 = 0u;                          /* 0x0C9658 */
    uint32_t d0;

    for (;;) {
        uint8_t idx;

        d0 = 0u;                               /* 0x0C965A */
        idx = rd8(m, a0);                      /* 0x0C965C */
        d0 = idx;
        if ((int8_t)idx < 0)                   /* 0x0C965E-0x0C9660 bmi */
            break;
        r->a[1] = rd32(m, 0x000C9B78u + (uint32_t)((int32_t)(int16_t)d0 * 4)); /* 0x0C9662 */
        if (rd8(m, a5 + 0x6ED0u + (uint32_t)(int32_t)(int16_t)d0) != 0u) { /* 0x0C966A-0x0C9670 */
            uint16_t cnt;

            wr8(m, a5 + 0x6ED0u + (uint32_t)(int32_t)(int16_t)d0, 0u); /* 0x0C9672 */
            r->a[2] = a5 - 0x43B8u;            /* 0x0C9678 */
            r->d[2] = 0u;                      /* 0x0C967C */
            cnt = 3u;                          /* 0x0C967E */
            do {
                if (rd8(m, r->a[2]) & 0x80u) { /* 0x0C9680-0x0C9684 */
                    uint32_t target;

                    d1 = rd8(m, r->a[2] + 0x30u); /* 0x0C9686-0x0C9688 */
                    target = rd32(m, 0x000C96D8u + (uint32_t)((int32_t)(int16_t)d1 * 4)); /* 0x0C968C */
                    if (target == 0x000C96E2u) {
                        r->a[0] = a0;          /* A0 = list pointer at the jsr */
                        r->d[0] = cnt;         /* D0 = dbra counter at the jsr */
                        push_long(m, r, 0x000C9692u); /* 0x0C968C jsr (a16,d1.w*4), next PC 0x0C9692 */
                        if (sub_0C96E2(m, r) < 0)
                            return -1;
                    } else if (target != 0x000C96E0u) {
                        return -1;
                    }
                }
                r->a[2] += 0x40u;              /* 0x0C9694 */
                cnt = (uint16_t)(cnt - 1u);    /* 0x0C9698 */
            } while (cnt != 0xFFFFu);
            d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;

            if ((uint16_t)r->d[2] == 0u) {     /* 0x0C969C-0x0C969E */
                uint16_t d1w = 3u;             /* 0x0C96A2 */

                d0 = 0u;                       /* 0x0C96A0 */
                do {
                    uint32_t slot = a5 + (uint32_t)(int32_t)(int16_t)0xBC48 + (uint32_t)(int32_t)(int16_t)d0;

                    if (rd8(m, slot) & 0x80u) { /* 0x0C96A4-0x0C96AC */
                        uint32_t a3 = rd32(m, slot + 0x3Cu); /* 0x0C96AE */

                        r->a[3] = a3;
                        if (a3 == r->a[1]) {   /* 0x0C96B4-0x0C96B6 */
                            wr8(m, slot + 0x31u, 1u); /* 0x0C96B8 */
                            wr8(m, slot + 1u, (uint8_t)(rd8(m, slot + 1u) | 0x80u)); /* 0x0C96C0 */
                        }
                    }
                    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x40u); /* 0x0C96C8 */
                    d1w = (uint16_t)(d1w - 1u); /* 0x0C96CC */
                } while (d1w != 0xFFFFu);
                d1 = (d1 & 0xFFFF0000u) | 0xFFFFu;
            }
        }
        a0 += 1u;                              /* 0x0C96D0 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                             /* 0x0C96D6 rts */
    return 0;
}
