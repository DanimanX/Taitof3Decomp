/* ROM 0x08EF04: continue state handler at 0x08EE50, advancing frame counter and drawing 4 corner sprites until table end. */
#include "pb_auto.h"

/* partial 0x08EE4A (entry 0x08EE50): animate 4-quadrant sprite sequence from 0x08EF12, calling Pb_08ED0C on frame 6, then clear (A6) and set state A5-0x3F6 = 2 when finished. */
static int sub_08EE50(const f3mem_t *m, f3regs_t *r)
{
    static const struct {
        uint16_t flags;
        uint16_t y;
        uint16_t x;
        uint32_t ret_addr;
    } quads[4] = {
        { 0u, 0x0054u, 0x0060u, 0x0008EE98u },
        { 2u, 0x0074u, 0x0060u, 0x0008EEB8u },
        { 1u, 0x0054u, 0x00A0u, 0x0008EED8u },
        { 3u, 0x0074u, 0x00A0u, 0x0008EEF8u },
    };
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t cnt;
    uint32_t d0;
    uint32_t spr;
    int rc;

    cnt = (uint16_t)(rd16(m, a4 + 0x28u) + 1u);     /* 0x08EE50 addq.w #$1, $28(a4) */
    wr16(m, a4 + 0x28u, cnt);
    d0 = (uint32_t)cnt;                             /* 0x08EE54..0x08EE56 moveq #$0, d0 ; move.w $28(a4), d0 */
    r->d[0] = d0;

    if (cnt == 6u) {                                /* 0x08EE5A..0x08EE5E cmpi.w #$6, d0 ; bne.b $8ee6c */
        push_long(m, r, d0);                        /* 0x08EE60 movem.l d0, -(a7) */
        push_long(m, r, 0x0008EE68u);               /* 0x08EE64 bsr.w $8ed0c */
        if ((rc = Pb_08ED0C(m, r)) < 0) {
            return rc;
        }
        d0 = rd32(m, r->a[7]);                      /* 0x08EE68 movem.l (a7)+, d0 */
        r->a[7] += 4u;
    }

    {
        uint32_t q = d0 / 3u;                       /* 0x08EE6C divu.w #$3, d0 */
        uint32_t rem = d0 % 3u;
        if (q <= 0xFFFFu) {
            d0 = (rem << 16) | q;
        }
    }
    r->a[0] = 0x0008EF12u;                          /* 0x08EE70 lea.l $8ef12(pc), a0 */
    spr = rd32(m, (uint32_t)(0x0008EF12 + (int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x08EE74 move.l (a0, d0.w*4), d0 */
    r->d[0] = spr;

    if (spr == 0u) {                                /* 0x08EE78 beq.w $8ef08 */
        wr16(m, a5 - 0x03F6u, 2u);                  /* 0x08EF08 move.w #$2, -$3f6(a5) */
        wr32(m, a6, 0u);                            /* 0x08EF0E clr.l (a6) */
        r->a[7] += 4u;                              /* 0x08EF10 rts */
        return 0;
    }

    for (int i = 0; i < 4; i++) {                   /* 0x08EE7C..0x08EEF8 */
        push_word(m, r, quads[i].flags);
        push_word(m, r, 0x01A6u);
        push_word(m, r, quads[i].y);
        push_word(m, r, quads[i].x);
        push_word(m, r, 0u);
        push_long(m, r, spr);
        push_long(m, r, quads[i].ret_addr);
        if ((rc = Pb_002A70(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 14u;
    }

    wr32(m, a6, 0x0008EF04u);                       /* 0x08EEFC move.l #$8ef04, (a6) */
    r->a[7] += 4u;                                  /* 0x08EF02 rts */
    return 0;
}

int Pb_08EF04(const f3mem_t *m, f3regs_t *r)
{
    return sub_08EE50(m, r);                        /* 0x08EF04 bra.w $8ee50 */
}
