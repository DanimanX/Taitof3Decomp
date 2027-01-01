/* ROM 0x05D794: UNVERIFIED (in unver_ok.tsv; 0x05D794 falls mid-instruction inside 0x05D792 lea.l $13f154.l,a0, and callee 0x12BBD8 holds ROM data table, not code): load pointer table entry at 0x13F154[A5+0x3070] and call 0x12BBD8 6 times. */
#include "pb_auto.h"

int Pb_05D794(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0013F154u;                      /* 0x05D792..0x05D794 lea.l $13f154.l, a0 */
    uint16_t d0w = rd16(m, a5 + 0x3070u);           /* 0x05D798 move.w $3070(a5), d0 */
    uint16_t d7w = 5u;                              /* 0x05D7A0 moveq #$5, d7 */

    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x05D79C movea.l (a0, d0.w * 4), a0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[7] = 5u;
    r->a[0] = a0;

    for (;;) {
        uint16_t w0 = rd16(m, a0);                  /* 0x05D7A2 move.w (a0)+, d0 */
        uint16_t w1 = rd16(m, a0 + 2u);             /* 0x05D7A4 move.w (a0)+, d1 */
        uint16_t w2 = rd16(m, a0 + 4u);             /* 0x05D7A6 move.w (a0)+, d2 */
        a0 += 6u;
        r->d[0] = set_word(r->d[0], w0);
        r->d[1] = set_word(r->d[1], w1);
        r->d[2] = set_word(r->d[2], w2);
        r->a[0] = a0;

        push_long(m, r, a0);                        /* 0x05D7A8 movem.l a0, -(a7) */
        push_long(m, r, 0x0013F1A4u);               /* 0x05D7AC move.l #$13f1a4, -(a7) */
        push_long(m, r, 0x0005D7B8u);               /* 0x05D7B2 jsr $12bbd8.l (ROM data table, not code) */
        r->pc = 0x0012BBD8u;
        return 0;

        r->a[7] += 4u;                              /* 0x05D7B8 addq.w #$4, a7 */
        a0 = rd32(m, r->a[7]);                      /* 0x05D7BA movem.l (a7)+, a0 */
        r->a[7] += 4u;
        r->a[0] = a0;

        d7w = (uint16_t)(d7w - 1u);                 /* 0x05D7BE dbra d7, $5d7a2 */
        r->d[7] = set_word(r->d[7], d7w);
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->a[7] += 4u;                                  /* 0x05D7C2 rts */
    return 0;
}
