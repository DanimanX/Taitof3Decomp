/* ROM 0x0C296C: probe the "occupied" flags of the object at A4. The +0x6A
 * word picks the +0x34/+0x36 slot through SEQ (0xFF when the word is zero),
 * which also picks the bit (2 or 3) tested in the row at A4+0x0E; the twelve
 * 2-byte entries of that row starting at (A4+0x0C - 0x18) & 0x1E are scanned
 * for the bit. Returns 0 when the slot is taken (0x0C28E4), -1 when a scanned
 * entry has the bit set (0x0C28E8), else the last scanned offset.
 *
 *   0C296C  tst.w $6a(a4) ; seq.b d0 ; ext.w d0
 *   0C2974  tst.w $36(a4,d0.w) ; bne 0C28E4 (moveq #0,d0 ; rts)
 *   0C297C  d2 = 3 + d0 ; d1 = -24 ; d0 = (w[A4+0xC] - 24) & 0x1E
 *   0C298C  btst.b d2, A4+0xE+d0 ; bne 0C28E8 (moveq #-1,d0 ; rts)
 *   0C2994  d0 += 2 ; d1 += 2 ; bmi 0C2988  (twelve entries, d1 = -24..-2) */
#include "ea_auto.h"

int Ea_0C296C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1, d2;

    d0 = (d0 & 0xFFFF0000u) |
         (rd16(m, a4 + 0x006Au) == 0u ? 0xFFFFu : 0x0000u);

    if (rd16(m, a4 + 0x0036u + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u) != 0u) {
        r->d[0] = 0u;                                      /* 0x0C28E4 moveq #$0,d0 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0004u);
        r->a[7] += 4u;                                     /* 0x0C28E6 rts */
        return 0;
    }

    d2 = 0x00000003u;                                      /* 0x0C297C moveq #$3,d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d0)); /* 0x0C297E */
    d1 = 0xFFFFFFE8u;                                      /* 0x0C2980 moveq #$e8,d1 */
    d0 = set_word(d0, rd16(m, a4 + 0x000Cu));              /* 0x0C2982 move.w $c(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x0C2986 */

    for (;;) {
        uint32_t addr;

        d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x001Eu)); /* 0x0C2988 andi.w */
        addr = a4 + 0x000Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
        /* 0x0C298C btst.l d2,$e(a4,d0.w): bit (D2 mod 8) of that byte. */
        if ((rd8(m, addr) & (uint8_t)(1u << (d2 & 7u))) != 0u) {
            r->d[0] = 0xFFFFFFFFu;                         /* 0x0C28E8 moveq #$ff,d0 */
            r->d[1] = d1;
            r->d[2] = d2;
            r->sr = (uint16_t)((r->sr & ~0x000Fu) | 0x0008u);
            r->a[7] += 4u;                                 /* 0x0C28EA rts */
            return 0;
        }
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 2u));  /* 0x0C2994 addq.w #$2,d0 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 2u));  /* 0x0C2996 addq.w #$2,d1 */
        if ((int16_t)(uint16_t)d1 >= 0)                    /* 0x0C2998 bmi $c2988 */
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->sr = (uint16_t)((r->sr & ~0x001Fu) | ((uint16_t)d1 == 0u ? 0x0015u : 0u));
    r->a[7] += 4u;                                         /* 0x0C299A rts */
    return 0;
}
