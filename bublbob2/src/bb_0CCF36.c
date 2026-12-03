/* ROM 0x0CCF36: boss phase-0 idle/scan step; checks via 0x0CD450 if any live
 * player (state == 2) is within 120px in front; if not, counts down +0x64(A6)
 * (2x faster when rage bit 5 of +0x76 is set) and enters +0x74 = 1 on underflow. */
#include "bb_auto.h"

/* ROM 0x0CD450: scan 4 player slots (A5-0x36B8, status at A5-0x3280);
 * returns D0 = 0 if a player with state == 2 is within [0, 0x78) in front
 * of the boss (+0 bits 1) and |dy| < 0x78, else D0 = -1 (0xFFFFFFFF). */
static void h_0CD450(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t sp = r->a[7];
    uint32_t sv[7] = {
        r->d[1], r->d[2], r->d[3], r->d[4], r->d[5], r->a[0], r->a[1]
    };
    uint32_t a0 = a5 - 0x3280u;                /* 0x0CD454 */
    uint32_t a1 = a5 - 0x36B8u;                /* 0x0CD458 */
    uint16_t d1 = 3u;                          /* 0x0CD45C */
    uint32_t d0;

    r->a[7] = sp - 28u;                        /* 0x0CD450 movem.l d1-d5/a0-a1,-(a7) */
    for (int i = 0; i < 7; i++)
        wr32(m, r->a[7] + (uint32_t)i * 4u, sv[i]);

    for (;;) {
        if (rd8(m, a0) == 2u) {                /* 0x0CD45E-0x0CD462 */
            uint16_t dx;

            if (!(rd8(m, a6) & 0x02u))         /* 0x0CD464-0x0CD468 */
                dx = (uint16_t)(rd16(m, a1 + 6u) - rd16(m, a6 + 6u)); /* 0x0CD46A */
            else
                dx = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, a1 + 6u)); /* 0x0CD474 */
            if (!(dx & 0x8000u) && (int16_t)dx < 0x0078) { /* 0x0CD47C-0x0CD484 */
                uint16_t dy = (uint16_t)(rd16(m, a6 + 0x0Au) - rd16(m, a1 + 0x0Au)); /* 0x0CD486 */

                if (dy & 0x8000u)              /* 0x0CD48E bpl */
                    dy = (uint16_t)(-(int16_t)dy); /* 0x0CD490 */
                if ((int16_t)dy < 0x0078) {    /* 0x0CD492-0x0CD496 */
                    d0 = 0u;                   /* 0x0CD498 */
                    break;
                }
            }
        }
        a0 += 1u;                              /* 0x0CD49C */
        a1 += 0x80u;                           /* 0x0CD4A0 */
        d1 = (uint16_t)(d1 - 1u);              /* 0x0CD4A4 dbra */
        if (d1 == 0xFFFFu) {
            d0 = 0xFFFFFFFFu;                  /* 0x0CD4A8 moveq #$ff,d0 */
            break;
        }
    }

    r->d[0] = d0;
    r->d[1] = sv[0];                           /* 0x0CD4AA movem.l (a7)+ */
    r->d[2] = sv[1];
    r->d[3] = sv[2];
    r->d[4] = sv[3];
    r->d[5] = sv[4];
    r->a[0] = sv[5];
    r->a[1] = sv[6];
    r->a[7] = sp + 4u;                         /* 0x0CD4AE rts */
}

int Bb_0CCF36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, 0x000CCF3Au);              /* 0x0CCF36 bsr.w 0x0CD450 */
    h_0CD450(m, r);
    if ((uint16_t)r->d[0] != 0u) {             /* 0x0CCF3A-0x0CCF3C */
        uint32_t step = (rd8(m, a6 + 0x76u) & 0x20u) ? 2u : 1u; /* 0x0CCF3E-0x0CCF48 */
        uint16_t t = (uint16_t)(rd16(m, a6 + 0x64u) - (uint16_t)step); /* 0x0CCF4A */

        r->d[0] = step;
        wr16(m, a6 + 0x64u, t);
        if ((int16_t)t < 0) {                  /* 0x0CCF4E bpl */
            wr16(m, a6 + 0x64u, rd16(m, a6 + 0x78u)); /* 0x0CCF50 */
            wr8(m, a5 + 0x6EE1u, 0x1Eu);       /* 0x0CCF56 */
            wr8(m, a6 + 0x74u, (uint8_t)(rd8(m, a6 + 0x74u) + 1u)); /* 0x0CCF5C */
        }
    }
    r->a[7] += 4u;                             /* 0x0CCF60 rts */
    return 0;
}
