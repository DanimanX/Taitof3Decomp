/* ROM 0x0B2592: play sound 0x14 once and step upward-floating effect slot at A0. */
#include "pb_auto.h"

int Pb_0B2592(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    if ((rd8(m, a0 + 1u) & 0x01u) == 0u) {          /* 0x0B2592..0x0B2598 btst.b #$0, $1(a0) ; bne.b $b25ae */
        push_word(m, r, 0x0014u);                   /* 0x0B259A move.w #$14, -(a7) */
        push_long(m, r, 0x000B25A4u);               /* 0x0B259E jsr $3c72.l */
        if (Pb_003C72(m, r) < 0) {
            return -1;
        }
        r->a[7] += 2u;                              /* 0x0B25A4 lea.l $2(a7), a7 */
        wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) | 0x01u)); /* 0x0B25A8 bset.b #$0, $1(a0) */
    }

    if ((rd8(m, 0x0041F84Cu) & 0x01u) != 0u) {      /* 0x0B25AE..0x0B25B6 btst.b #$0, $41f84c.l ; beq.b $b25ce */
        uint8_t t;
        wr16(m, a0 + 14u, (uint16_t)(rd16(m, a0 + 14u) - 1u)); /* 0x0B25B8 subi.w #$1, $e(a0) */
        t = (uint8_t)(rd8(m, a0 + 3u) + 1u);        /* 0x0B25BE addi.b #$1, $3(a0) */
        wr8(m, a0 + 3u, t);
        if (t >= 0x18u) {                           /* 0x0B25C4..0x0B25CA cmpi.b #$18, $3(a0) ; bcs.b $b25ce */
            wr8(m, a0 + 0u, 0u);                    /* 0x0B25CC clr.b (a0) */
        }
    }

    r->a[7] += 4u;                                  /* 0x0B25CE rts */
    return 0;
}
