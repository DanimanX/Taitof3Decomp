/* ROM 0x0B0A14: populate top ceiling-drop row (mode 2 at target row) or clear row edge sentinels in grid A4. */
#include "pb_auto.h"

/* ROM 0x0B0BF8: clear slot flags at A2+0/A2+1 and mark slot A2+2 as wall/empty sentinel 0xFF. */
static int sub_0B0BF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 0u, 0u);                            /* 0x0B0BF8 clr.b (a2) */
    wr8(m, a2 + 1u, 0u);                            /* 0x0B0BFA clr.b $1(a2) */
    wr8(m, a2 + 2u, 0xFFu);                         /* 0x0B0BFE move.b #$ff, $2(a2) */
    r->a[7] += 4u;                                  /* 0x0B0C04 rts */
    return 0;
}

int Pb_0B0A14(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d0b = (uint8_t)(rd8(m, 0x0041F829u) - 7u); /* 0x0B0A20..0x0B0A28 */
    uint32_t a2 = r->a[4];
    int i;

    if (rd16(m, 0x0041F76Eu) == 2u) {               /* 0x0B0A14..0x0B0A1C */
        r->d[0] = (uint32_t)d0b;                    /* 0x0B0A20..0x0B0A28 */
        if ((uint16_t)d0b == rd16(m, 0x0041F7E0u)) { /* 0x0B0A2C..0x0B0A32 */
            if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) { /* 0x0B0A38..0x0B0A40 btst.b #$1,$41f838.l ; bne.w $b0b0c */
                for (i = 0; i < 8; i++) {           /* 0x0B0A44..0x0B0AEE */
                    wr8(m, a2 + 0u, 0x80u);
                    wr8(m, a2 + 1u, 0u);
                    wr8(m, a2 + 2u, 0x20u);
                    a2 += 0x10u;
                }
                wr8(m, a2 + 0u, 0u);                /* 0x0B0AF4..0x0B0B04 */
                wr8(m, a2 + 1u, 0u);
                wr8(m, a2 + 2u, 0xFFu);
                a2 += 0x10u;
            } else {
                wr8(m, a2 + 0u, 0u);                /* 0x0B0B0C..0x0B0B1C */
                wr8(m, a2 + 1u, 0u);
                wr8(m, a2 + 2u, 0xFFu);
                a2 += 0x10u;
                for (i = 0; i < 7; i++) {           /* 0x0B0B22..0x0B0BB6 */
                    wr8(m, a2 + 0u, 0x80u);
                    wr8(m, a2 + 1u, 0u);
                    wr8(m, a2 + 2u, 0x20u);
                    a2 += 0x10u;
                }
                wr8(m, a2 + 0u, 0u);                /* 0x0B0BBC..0x0B0BCC */
                wr8(m, a2 + 1u, 0u);
                wr8(m, a2 + 2u, 0xFFu);
                a2 += 0x10u;
            }
            r->a[2] = a2;
            r->a[7] += 4u;                          /* 0x0B0B0A / 0x0B0BD2 rts */
            return 0;
        }
    }

    r->a[2] = a2;                                   /* 0x0B0BD4 movea.l a4, a2 */
    if ((rd8(m, 0x0041F838u) & 0x02u) != 0u) {      /* 0x0B0BD6..0x0B0BDE */
        push_long(m, r, 0x000B0BF6u);               /* 0x0B0BF2 bsr.w $b0bf8 */
        sub_0B0BF8(m, r);
    }

    {
        uint16_t d1w = (uint16_t)((uint16_t)rd8(m, 0x0041F828u) - 1u); /* 0x0B0BE0..0x0B0BE8 */
        d1w = (uint16_t)(d1w << 4);                 /* 0x0B0BEC lsl.w #$4, d1 */
        a2 += (uint32_t)(int32_t)(int16_t)d1w;      /* 0x0B0BEE adda.l d1, a2 */
        r->d[1] = (uint32_t)d1w;
        r->a[2] = a2;
    }
    return sub_0B0BF8(m, r);                        /* 0x0B0BF0 / 0x0B0BF8..0x0B0C04 */
}
