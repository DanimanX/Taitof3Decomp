/* ROM 0x09C39C: queue sprite entry for object A4 using frame offset A4+0x18/0x19 and fallback 0x229EC via Pb_08A5E2. */
#include "pb_auto.h"

int Pb_09C39C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0;
    uint16_t d2;
    uint8_t d3b;

    if (rd8(m, a5 + 0x30FEu) != 0u) {               /* 0x09C39C..0x09C3A0 tst.b $30fe(a5) ; bne.w $9c400 */
        r->a[7] += 4u;                              /* 0x09C400 rts */
        return 0;
    }

    d0 = (uint32_t)rd8(m, a4 + 0x19u);              /* 0x09C3A4..0x09C3A6 moveq #$0, d0 ; move.b $19(a4), d0 */
    a0 = rd32(m, a4 + 0x1Cu);                       /* 0x09C3AA movea.l $1c(a4), a0 */
    d2 = rd16(m, a4 + 0x22u);                       /* 0x09C3AE move.w $22(a4), d2 */
    d3b = rd8(m, a4 + 0x18u);                       /* 0x09C3B2 move.b $18(a4), d3 */
    r->d[3] = (r->d[3] & 0xFFFFFF00u) | d3b;

    if (d3b != 0u && d3b != 3u) {                   /* 0x09C3B6..0x09C3BC beq.b $9c3c8 ; cmpi.b #$3, d3 ; beq.b $9c3c8 */
        a0 = 0x000229ECu;                           /* 0x09C3BE lea.l $229ec.l, a0 */
        d2 = 0x01A2u;                               /* 0x09C3C4 move.w #$1a2, d2 */
    }

    if ((d3b & 1u) != 0u) {                         /* 0x09C3C8..0x09C3CC btst.b #$0, d3 ; beq.b $9c3d6 */
        uint8_t neg0 = (uint8_t)(-(int8_t)(uint8_t)d0); /* 0x09C3CE neg.b d0 */
        if (neg0 == 0u) {                           /* 0x09C3D0 bne.b $9c3d6 */
            neg0 = 0xFFu;                           /* 0x09C3D2 move.b #$ff, d0 */
        }
        d0 = (d0 & 0xFFFFFF00u) | neg0;
    }

    d1 = (uint32_t)(uint16_t)d0 * 7u;               /* 0x09C3D6..0x09C3D8 move.w d0, d1 ; mulu.w #$7, d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 >> 6)); /* 0x09C3DC lsr.w #$6, d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x08u))); /* 0x09C3DE add.w $8(a4), d1 */

    push_word(m, r, 0x0000u);                       /* 0x09C3E2 move.w #$0, -(a7) */
    push_word(m, r, d2);                            /* 0x09C3E6 move.w d2, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09C3E8 move.w #$0, -(a7) */
    push_word(m, r, (uint16_t)d0);                  /* 0x09C3EC move.w d0, -(a7) */
    push_word(m, r, rd16(m, a4 + 0x0Cu));           /* 0x09C3EE move.w $c(a4), -(a7) */
    push_word(m, r, (uint16_t)d1);                  /* 0x09C3F2 move.w d1, -(a7) */
    push_long(m, r, a0);                            /* 0x09C3F4 move.l a0, -(a7) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2);
    r->a[0] = a0;

    push_long(m, r, 0x0009C3FCu);                   /* 0x09C3F6 jsr $8a5e2.l */
    if (Pb_08A5E2(m, r) != 0) {
        return -1;
    }
    r->a[7] += 0x10u;                               /* 0x09C3FC lea.l $10(a7), a7 */
    r->a[7] += 4u;                                  /* 0x09C400 rts */
    return 0;
}
