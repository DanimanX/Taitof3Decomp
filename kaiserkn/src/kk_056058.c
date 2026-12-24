/* ROM 0x056058: scan 0x613000..0x6137FC for first non-zero long, flip tilemap bit 9 of word at +4 via 0x056084, and fill every +4 word up to 0x613800. */
#include "kk_auto.h"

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
        Kk_056084(m, r);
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
