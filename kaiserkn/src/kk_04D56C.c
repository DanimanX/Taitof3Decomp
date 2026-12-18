/* ROM 0x04D56C: spawn particle type 5 at (A5+0x5E90, 0x022E0F4F) with vel (0x10000, 0) via 0x04D1CE. */
#include "kk_auto.h"

/* ROM 0x04D1CE: find an expired particle slot in A5+0x5798 (48 x 0x20 bytes), initialize it with D0-D3 and handler D4.w, and tick remaining timers. */
static int sKk_04D1CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] + 0x5798u;                               /* 0x04D1CE lea.l $5798(a5),a0 */
    uint16_t d7w = 0x002Fu;                                        /* 0x04D1D4 move.w #$2f,d7 */
    int found = 0;

    push_word(m, r, (uint16_t)r->d[7]);                            /* 0x04D1D2 move.w d7,-(a7) */
    for (;;) {
        uint16_t t = (uint16_t)(rd16(m, a0) - 1u);                 /* 0x04D1D8 subq.w #$1,(a0) */
        wr16(m, a0, t);
        if ((int16_t)t < 0) {                                      /* 0x04D1DA bmi.b $4d1e8 */
            found = 1;
            break;
        }
        a0 += 0x20u;                                               /* 0x04D1DC lea.l $20(a0),a0 */
        d7w = (uint16_t)(d7w - 1u);                                /* 0x04D1E0 dbra d7,$4d1d8 */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    if (found) {
        uint32_t d0 = r->d[0];
        uint32_t d1 = r->d[1];
        uint32_t d2 = r->d[2];
        uint32_t d3 = r->d[3];
        uint16_t d4w = (uint16_t)r->d[4];

        wr16(m, a0, 0x002Fu);                                      /* 0x04D1E8 move.w #$2f,(a0) */
        wr16(m, a0 + 0x1Au, 0u);                                   /* 0x04D1EC clr.w $1a(a0) */
        wr16(m, a0 + 2u, 0u);                                      /* 0x04D1F0 clr.w $2(a0) */
        wr16(m, a0 + 0x1Eu, 0u);                                   /* 0x04D1F4 clr.w $1e(a0) */
        wr16(m, a0 + 0x1Cu, (uint16_t)d3);                         /* 0x04D1F8 move.w d3,$1c(a0) */
        d3 = (d3 << 16) | (d3 >> 16);                              /* 0x04D1FC swap d3 */
        wr16(m, a0 + 0x18u, (uint16_t)d3);                         /* 0x04D1FE move.w d3,$18(a0) */
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)d2;                    /* 0x04D202 move.w d2,d3 */
        d3 = (d3 << 16) | (d3 >> 16);                              /* 0x04D204 swap d3 */
        d2 &= 0xFFFF0000u;                                         /* 0x04D206 clr.w d2 */
        d3 &= 0xFFFF0000u;                                         /* 0x04D208 clr.w d3 */
        wr32(m, a0 + 0x08u, d0);                                   /* 0x04D20A movem.l d0-d3,$8(a0) */
        wr32(m, a0 + 0x0Cu, d1);
        wr32(m, a0 + 0x10u, d2);
        wr32(m, a0 + 0x14u, d3);
        r->d[2] = d2;
        r->d[3] = d3;
        wr32(m, a0 + 4u, rd32(m, 0x0004D1B6u + (uint32_t)(int32_t)(int16_t)d4w * 4u)); /* 0x04D210 move.l $4d1b6(pc,d4.w*4),$4(a0) */
        for (;;) {
            a0 += 0x20u;                                           /* 0x04D21E lea.l $20(a0),a0 */
            d7w = (uint16_t)(d7w - 1u);                            /* 0x04D222 dbra d7,$4d218 */
            if (d7w == 0xFFFFu) {
                break;
            }
            {
                uint16_t cur = rd16(m, a0);
                if ((int16_t)cur >= 0) {                           /* 0x04D218..0x04D21C tst.w (a0) ; bmi ; subq.w #1,(a0) */
                    wr16(m, a0, (uint16_t)(cur - 1u));
                }
            }
        }
    }

    r->a[0] = a0;
    r->d[7] = set_word(r->d[7], rd16(m, r->a[7]));                 /* 0x04D226 move.w (a7)+,d7 */
    r->a[7] += 2u;
    r->a[7] += 4u;                                                 /* 0x04D228 rts */
    return 0;
}

int Kk_04D56C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d2;

    r->d[0] = 0x00010000u;                                         /* 0x04D56C move.l #$10000,d0 */
    r->d[1] = 0u;                                                  /* 0x04D572 moveq #$0,d1 */
    d2 = (r->d[2] & 0xFFFF0000u) | rd16(m, r->a[5] + 0x5E90u);     /* 0x04D574 move.w $5e90(a5),d2 */
    d2 = (d2 << 16) | (d2 >> 16);                                  /* 0x04D578 swap d2 */
    r->d[2] = d2;
    r->d[3] = 0x022E0F4Fu;                                         /* 0x04D57A move.l #$22e0f4f,d3 */
    r->d[4] = 5u;                                                  /* 0x04D580 moveq #$5,d4 */
    return sKk_04D1CE(m, r);                                       /* 0x04D582 jmp $4d1ce(pc) */
}
