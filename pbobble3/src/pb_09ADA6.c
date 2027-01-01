/* ROM 0x09ADA6: state tick drawing sprite 0x1FD52 via Pb_08A5E2 while A5+0x30FE == 0, decrementing D7 and advancing state A5-0x3DA to $9ADE8 (with A5-0x3F6 = 1) once D7 expires. */
#include "pb_auto.h"

int Pb_09ADA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7w;
    int rc;

    if (rd8(m, a5 + 0x30FEu) == 0u) {               /* 0x09ADA6..0x09ADAA tst.b $30fe(a5) ; bne.b $9add4 */
        push_word(m, r, 0x0002u);                   /* 0x09ADAC move.w #$2, -(a7) */
        push_word(m, r, 0x01A3u);                   /* 0x09ADB0 move.w #$1a3, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09ADB4 move.w #$0, -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x09ADB8 move.w #$0, -(a7) */
        push_word(m, r, 0x0040u);                   /* 0x09ADBC move.w #$40, -(a7) */
        push_word(m, r, 0x0018u);                   /* 0x09ADC0 move.w #$18, -(a7) */
        push_long(m, r, 0x0001FD52u);               /* 0x09ADC4 move.l #$1fd52, -(a7) */
        push_long(m, r, 0x0009ADD0u);               /* 0x09ADCA jsr $8a5e2.l */
        if ((rc = Pb_08A5E2(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 16u;                             /* 0x09ADD0 lea.l $10(a7), a7 */
    }

    d7w = (uint16_t)((uint16_t)r->d[7] - 1u);       /* 0x09ADD4 dbra d7, $9ad9c */
    r->d[7] = set_word(r->d[7], d7w);
    if (d7w != 0xFFFFu) {
        wr32(m, a5 - 0x03DAu, 0x0009ADA6u);         /* $9ad9c: re-arm state and return */
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x03F6u, 0x0001u);                 /* 0x09ADD8 move.w #$1, -$3f6(a5) */
    wr32(m, a5 - 0x03DAu, 0x0009ADE8u);             /* 0x09ADDE move.l #$9ade8, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09ADE6 rts */
    return 0;
}
