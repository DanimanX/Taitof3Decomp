/* ROM 0x04F2A4: tick initial palette-fade delay (A2), queue Kk_002D50 fade step, reload timer from script *(A2+2) - 6, and transition handler A2-0xC to Kk_04F2D4. */
#include "kk_auto.h"

int Kk_04F2A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint8_t b;

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04F2A4..0x04F2AA btst.b #$0,$13a9(a5) ; bne.b $4f2ee */
        r->a[7] += 4u;                                             /* 0x04F2EE rts */
        return 0;
    }
    if (rd8(m, a5 + 0x5796u) != 0u) {                              /* 0x04F2AC..0x04F2B0 tst.b $5796(a5) ; bne.b $4f2ee */
        r->a[7] += 4u;                                             /* 0x04F2EE rts */
        return 0;
    }

    b = (uint8_t)(rd8(m, a2) - 1u);                                /* 0x04F2B2 subq.b #$1,(a2) */
    wr8(m, a2, b);
    if ((int8_t)b >= 0) {                                          /* 0x04F2B4 bpl.b $4f2ee */
        r->a[7] += 4u;                                             /* 0x04F2EE rts */
        return 0;
    }

    r->d[0] = 4u;                                                  /* 0x04F2B6 moveq #$4,d0 */
    r->a[1] = 0x00443860u;                                         /* 0x04F2B8 lea.l $443860.l,a1 */
    push_long(m, r, 0x0004F2C2u);                                  /* 0x04F2BE jsr $2d50.w */
    if (Kk_002D50(m, r) < 0) {
        return -1;
    }

    b = (uint8_t)(rd8(m, rd32(m, a2 + 2u)) - 6u);                  /* 0x04F2C2..0x04F2C8 move.b ([$2,a2]),d0 ; subq.b #$6,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    wr8(m, a2, b);                                                 /* 0x04F2CA move.b d0,(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004F2D4u);                              /* 0x04F2CC move.l #$4f2d4,-$c(a2) */
    return Kk_04F2D4(m, r);                                        /* fall through to 0x04F2D4 */
}
