/* ROM 0x056058: scan 0x613000..0x6137FC for first non-zero long, flip tilemap bit 9 of word at +4 via 0x056084, and fill every +4 word up to 0x613800. */
#include "kk_auto.h"

/* ROM 0x056084: toggle bit 9 (0x0200) of D0.w while leaving bits 0..8 intact; updates D0.w and D1.w. */
static void sKk_056084(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = d0w;                                            /* 0x056084 move.w d0, d1 */

    (void)m;
    d0w &= 0x01FFu;                                                /* 0x056086 andi.w #$1ff, d0 */
    d1w &= 0xFE00u;                                                /* 0x05608A andi.w #$fe00, d1 */
    d1w = (uint16_t)((d1w >> 8) | (d1w << 8));                     /* 0x05608E ror.w #$8, d1 */
    d1w ^= 0x0002u;                                                /* 0x056090 bchg.b #$1, d1 */
    d1w = (uint16_t)((d1w << 8) | (d1w >> 8));                     /* 0x056094 rol.w #$8, d1 */
    d0w = (uint16_t)(d0w + d1w);                                   /* 0x056096 add.w d1, d0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[7] += 4u;                                                 /* 0x056098 rts */
}

int Kk_056058(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00613000u;                                     /* 0x056058 lea.l $613000.l, a0 */

    for (;;) {
        uint32_t v = rd32(m, a0);                                  /* 0x05605E tst.l (a0)+ */

        a0 += 4u;
        if (v != 0u) {                                             /* 0x056060 beq.w $5605e */
            break;
        }
    }

    if ((int32_t)a0 < (int32_t)0x00613800u) {                      /* 0x056064..0x05606A cmpa.l #$613800, a0 ; bge.b $56082 */
        uint16_t d0w;

        a0 -= 4u;                                                  /* 0x05606C subq.w #$4, a0 */
        d0w = rd16(m, a0 + 4u);                                    /* 0x05606E move.w $4(a0), d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = a0;

        push_long(m, r, 0x00056076u);                              /* 0x056072 jsr $56084(pc) */
        sKk_056084(m, r);
        d0w = (uint16_t)r->d[0];

        do {
            wr16(m, a0, d0w);                                      /* 0x056076 move.w d0, (a0) */
            a0 += 4u;                                              /* 0x056078 addq.l #$4, a0 */
        } while (a0 != 0x00613800u);                               /* 0x05607A..0x056080 cmpa.l #$613800, a0 ; bne.b $56076 */
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x056082 rts */
    return 0;
}
