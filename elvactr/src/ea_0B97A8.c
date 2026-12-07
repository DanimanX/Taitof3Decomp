/* ROM 0x0B97A8: two independent held-direction latches, one per control panel
 * (panel 0 object at A5-0x842, panel 1 at A5+0x9A). Each block samples the
 * panel's direction word at +0x66; when it differs from the stored one it just
 * re-arms the repeat counter, otherwise it bumps the counter and asks 0x0B983A
 * whether the held direction should step. A confirmed step clears the counter
 * and resets the stored key to -1; the panel-1 block additionally nudges the
 * panel-0 field at A5-0x85A down by 0xA.
 *
 *   0B97A8  btst.b #0,A5-0x6105 (panel 0 enable) ; beq 0B97F0
 *   0B97B0  A0 = A5-0x842 ; D0 = w[A0+0x66]
 *   0B97B8  D0 == w[A5-0x858]?  yes: ++w[A5-0x85A] (D0), D1 = w[A5-0x856],
 *            0B983A(D0,D1); D0 != 0 -> done; else w[A5-0x854] -= 0xA,
 *            w[A5-0x85A] = 0, w[A5-0x856] = -1
 *          no: w[A5-0x858] = D0, w[A5-0x85A] = 0, w[A5-0x856] = 0
 *   0B97F0  same ladder for panel 1: btst.b #1,A5-0x6105 ; A0 = A5+0x9A,
 *            stored key w[A5-0x852], counter w[A5-0x854], key w[A5-0x850];
 *            the successful step subtracts 0xA from w[A5-0x85A] instead
 *   0B9838  rts
 *
 * Only D0, D1 and A0 change (plus the Work RAM words above). A5 is only read;
 * the single bsr return address is popped by 0B983A itself, so the rts pops
 * the caller's PC. */
#include "ea_auto.h"

int Ea_0B97A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;

    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u) {            /* 0x0B97A8 btst.b #$0 */
        a0 = a5 - 0x842u;                                  /* 0x0B97B0 lea.l */
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x66u));  /* 0x0B97B4 move.w */
        if ((uint16_t)r->d[0] == rd16(m, a5 - 0x858u)) {   /* 0x0B97B8 cmp.w */
            uint16_t n = (uint16_t)(rd16(m, a5 - 0x85Au) + 1u);

            wr16(m, a5 - 0x85Au, n);                       /* 0x0B97BE addq.w #1 */
            r->d[0] = set_word(r->d[0], n);                /* 0x0B97C2 move.w */
            r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x856u)); /* 0x0B97C6 */
            push_long(m, r, 0x000B97CEu);                  /* 0x0B97CA bsr.w */
            if (Ea_0B983A(m, r) != 0) return -1;
            if ((uint16_t)r->d[0] == 0u) {                 /* 0x0B97CE tst.w d0 */
                wr16(m, a5 - 0x854u,                       /* 0x0B97D2 subi.w #$a */
                     (uint16_t)(rd16(m, a5 - 0x854u) - 0x000Au));
                wr16(m, a5 - 0x85Au, 0u);                  /* 0x0B97D8 clr.w */
                wr16(m, a5 - 0x856u, 0xFFFFu);             /* 0x0B97DC */
            }
        } else {
            wr16(m, a5 - 0x858u, (uint16_t)r->d[0]);       /* 0x0B97E4 move.w */
            wr16(m, a5 - 0x85Au, 0u);                      /* 0x0B97E8 clr.w */
            wr16(m, a5 - 0x856u, 0u);                      /* 0x0B97EC clr.w */
        }
    }

    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u) {            /* 0x0B97F0 btst.b #$1 */
        a0 = a5 + 0x9Au;                                   /* 0x0B97F8 lea.l */
        r->a[0] = a0;
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x66u));  /* 0x0B97FC move.w */
        if ((uint16_t)r->d[0] == rd16(m, a5 - 0x852u)) {   /* 0x0B9800 cmp.w */
            uint16_t n = (uint16_t)(rd16(m, a5 - 0x854u) + 1u);

            wr16(m, a5 - 0x854u, n);                       /* 0x0B9806 addq.w #1 */
            r->d[0] = set_word(r->d[0], n);                /* 0x0B980A move.w */
            r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x850u)); /* 0x0B980E */
            push_long(m, r, 0x000B9816u);                  /* 0x0B9812 bsr.w */
            if (Ea_0B983A(m, r) != 0) return -1;
            if ((uint16_t)r->d[0] == 0u) {                 /* 0x0B9816 tst.w d0 */
                wr16(m, a5 - 0x85Au,                       /* 0x0B981A subi.w #$a */
                     (uint16_t)(rd16(m, a5 - 0x85Au) - 0x000Au));
                wr16(m, a5 - 0x854u, 0u);                  /* 0x0B9820 clr.w */
                wr16(m, a5 - 0x850u, 0xFFFFu);             /* 0x0B9824 */
            }
        } else {
            wr16(m, a5 - 0x852u, (uint16_t)r->d[0]);       /* 0x0B982C move.w */
            wr16(m, a5 - 0x854u, 0u);                      /* 0x0B9830 clr.w */
            wr16(m, a5 - 0x850u, 0u);                      /* 0x0B9834 clr.w */
        }
    }

    r->a[7] = sp + 4u;                                     /* 0x0B9838 rts */
    return 0;
}
