/* ROM 0x08F75E: select sprite pointers from A5+0x2FE1 bits and draw two sprites via Pb_002A70. */
#include "pb_auto.h"

int Pb_08F75E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flags = rd8(m, a5 + 0x2FE1u);
    uint32_t d0 = 0u;                                   /* 0x08F75E moveq #$0, d0 */
    uint32_t d1 = 0u;                                   /* 0x08F788 moveq #$0, d1 */

    if (flags & 0x02u) {                                /* 0x08F760..0x08F766 btst.b #$1, $2fe1(a5) ; beq.b */
        /* 0x08F768 (no capture reaches it yet, not counted) */
        d0 = 3u;
    }
    if (flags & 0x01u) {                                /* 0x08F76A..0x08F770 btst.b #$0, $2fe1(a5) ; beq.b */
        /* 0x08F772 (no capture reaches it yet, not counted) */
        d0 = 4u;
    }
    if (flags & 0x04u) {                                /* 0x08F774..0x08F77A btst.b #$2, $2fe1(a5) ; beq.b */
        /* 0x08F77C (no capture reaches it yet, not counted) */
        d0 = 1u;
    }
    if (flags & 0x08u) {                                /* 0x08F77E..0x08F784 btst.b #$3, $2fe1(a5) ; beq.b */
        /* 0x08F786 (no capture reaches it yet, not counted) */
        d0 = 2u;
    }
    if (flags & 0x10u) {                                /* 0x08F78A..0x08F790 btst.b #$4, $2fe1(a5) ; beq.b */
        /* 0x08F792 (no capture reaches it yet, not counted) */
        d1 = 1u;
    }

    r->d[0] = d0;
    r->d[1] = d1;

    push_word(m, r, 0x0000u);                           /* 0x08F794 */
    push_word(m, r, 0x014Cu);                           /* 0x08F798 */
    push_word(m, r, 0x00A8u);                           /* 0x08F79C */
    push_word(m, r, 0x00BCu);                           /* 0x08F7A0 */
    push_word(m, r, 0x0000u);                           /* 0x08F7A4 */
    push_long(m, r, rd32(m, 0x0008F7E2u + (uint32_t)((int16_t)d0 * 4))); /* 0x08F7A8 */
    push_long(m, r, 0x0008F7B6u);                       /* 0x08F7B0 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08F7B6 lea.l $e(a7), a7 */

    d1 = r->d[1];
    push_word(m, r, 0x0000u);                           /* 0x08F7BA */
    push_word(m, r, 0x014Cu);                           /* 0x08F7BE */
    push_word(m, r, 0x00B8u);                           /* 0x08F7C2 */
    push_word(m, r, 0x00ECu);                           /* 0x08F7C6 */
    push_word(m, r, 0x0000u);                           /* 0x08F7CA */
    push_long(m, r, rd32(m, 0x0008F7F6u + (uint32_t)((int16_t)d1 * 4))); /* 0x08F7CE */
    push_long(m, r, 0x0008F7DCu);                       /* 0x08F7D6 jsr $2a70.l */
    if (Pb_002A70(m, r) != 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08F7DC lea.l $e(a7), a7 */
    r->a[7] += 4u;                                      /* 0x08F7E0 rts */
    return 0;
}
