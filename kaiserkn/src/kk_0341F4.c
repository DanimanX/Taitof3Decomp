/* ROM 0x0341F4: save weighted-table pointer A0 into A2+0x134, roll PRNG byte via 0x001FF4, select row by (A5+0x13BC, A5+0x13BE), and jmp to handler. */
#include "kk_auto.h"

/* ROM 0x001FF4: advance 16-bit PRNG state at (A5-0x1E40) twice, returning first word in high D0 and second in low D0. */
static void sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint32_t d0l;

    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    d0w = rd16(m, a5 - 0x1E40u);                                   /* 0x001FFA move.w -$1e40(a5),d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */

    d0l = (r->d[0] & 0xFFFF0000u) | d0w;
    d0l = (d0l << 16) | (d0l >> 16);                               /* 0x001FF8 swap d0 */

    d0w = rd16(m, a5 - 0x1E40u);                                   /* 0x001FFA fall-through */
    d0w ^= 0x9630u;
    d0w = (uint16_t)(d0w - 0x6553u);
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));
    wr16(m, a5 - 0x1E40u, d0w);
    r->d[0] = (d0l & 0xFFFF0000u) | d0w;
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_0341F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint16_t d0w, d1w, d4w;

    wr32(m, a2 + 0x0134u, r->a[0]);                                /* 0x0341F4 move.l a0,$134(a2) */

    push_long(m, r, 0x000341FCu);                                  /* 0x0341F8 jsr $1ff4.w */
    sKk_001FF4(m, r);
    d0w = (uint16_t)(r->d[0] & 0x00FFu);                           /* 0x0341FC andi.w #$ff,d0 */

    a0 = rd32(m, a2 + 0x0134u);                                    /* 0x034200 movea.l $134(a2),a0 */
    d1w = (uint16_t)(((int16_t)rd16(m, a5 + 0x13BEu) >> 3) & 3);   /* 0x034204..0x03420A */
    d4w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 4u);                  /* 0x03420E..0x034214 */
    d1w = (uint16_t)((d1w + d4w) * 2u);                            /* 0x034216..0x034218 */

    r->d[1] = set_word(r->d[1], d1w);
    r->d[4] = set_word(r->d[4], d4w);

    for (;;) {
        uint16_t w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1w); /* 0x03421A sub.w (a0,d1.w),d0 */
        int borrow = (d0w < w);
        d0w = (uint16_t)(d0w - w);
        if (borrow) {                                              /* 0x03421E bcs.b $34226 */
            break;
        }
        a0 += 0x24u;                                               /* 0x034220..0x034224 lea.l $24(a0),a0 ; bra.b $3421a */
    }

    r->d[0] = set_word(r->d[0], d0w);
    a0 = rd32(m, a0 + 0x20u);                                      /* 0x034226 movea.l $20(a0),a0 */
    r->a[0] = a0;

    switch (a0) {                                                  /* 0x03422A jmp (a0) */
    case 0x00033ADCu:                                              /* 0x033ADC cmpi.w #$58,d2 ; bhi.w $337c8 */
        if ((uint16_t)r->d[2] > 0x0058u) {
            return 0;                                              /* exits to 0x0337C8 (stack untouched) */
        }
        return -1;                                                 /* 0x033AE4 (no capture reaches it yet, not counted) */
    case 0x00033B22u:                                              /* 0x033B22 cmpi.w #$64,d2 ; bhi.w $337c8 */
    case 0x00033B68u:                                              /* 0x033B68 cmpi.w #$64,d2 ; bhi.w $337c8 */
        if ((uint16_t)r->d[2] > 0x0064u) {
            return 0;                                              /* exits to 0x0337C8 (stack untouched) */
        }
        return -1;                                                 /* 0x033B2A/0x033B70 (no capture reaches it yet, not counted) */
    default:                                                       /* (no capture reaches it yet, not counted) */
        return -1;
    }
}
