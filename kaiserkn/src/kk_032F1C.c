/* ROM 0x032F1C: task segment; while A2+0x138 != 0 and D6 bit 29 is set, call 0x02A770, clear A2+0x58, and yield via 0x02A8A2; otherwise jump to 0x030FBC (reset SP from A2+0x122 and yield via 0x02A8A2 when D7 bit 26/29/31 is set). */
#include "kk_auto.h"

int Kk_032F1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int rc;

    switch (r->pc) {
    case 0x00032F1Cu:
        goto L_032F1C;
    default:
        return -1;
    }

L_032F1C:
    if (rd16(m, a2 + 0x138u) != 0u &&                              /* 0x032F1C..0x032F20 tst.w $138(a2) ; beq.w $30fbc */
        (r->d[6] & 0x20000000u) != 0u) {                           /* 0x032F24..0x032F28 btst.b #$1d, d6 ; beq.w $30fbc */
        push_long(m, r, 0x00032F32u);                              /* 0x032F2C jsr $2a770.l */
        rc = Kk_02A770(m, r);
        if (rc < 0) {
            return rc;
        }
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x032F32 clr.w $58(a2) */
        push_long(m, r, 0x00032F3Cu);                              /* 0x032F36 jsr $2a8a2.l */
        /* 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w */
        push_word(m, r, 1u);
        push_long(m, r, 0x0002A8AAu);
        r->pc = 0x00000A86u;
        return 0;
    }

    /* 0x030FBC movea.l $122(a2), a7 ; 0x030FC0 bra.w $30fce */
    r->a[7] = rd32(m, a2 + 0x122u);
    if ((r->d[7] & 0xA4000000u) != 0u) {                           /* 0x030FCE..0x030FDE btst #$1a/#$1f/#$1d, d7 ; bne $30fc4 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x030FC4 clr.w $58(a2) */
        push_long(m, r, 0x00030FCEu);                              /* 0x030FC8 jsr $2a8a2.l */
        /* 0x02A8A2 move.w #$1, -(a7) ; 0x02A8A6 jsr $a86.w */
        push_word(m, r, 1u);
        push_long(m, r, 0x0002A8AAu);
        r->pc = 0x00000A86u;
        return 0;
    }

    /* 0x030FE0 (no capture reaches it yet, not counted) */
    return -1;
}
