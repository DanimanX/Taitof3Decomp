/* ROM 0x09C0E2: draw sprite 0x21DDA at offset from A4+8/A4+0x26/A4+0xC, decrement slide offset A4+8, and initialize script 0x9C480 when < 0. */
#include "pb_auto.h"

int Pb_09C0E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d1 = rd16(m, a4 + 0x08u);            /* 0x09C0E2 move.w $8(a4), d1 */
    uint32_t d3 = 1u;                               /* 0x09C0E6 moveq #$1, d3 */
    uint16_t d2;

    if (rd16(m, a5 + 0x30FAu) != 0u) {              /* 0x09C0E8..0x09C0EC tst.w $30fa(a5) ; beq.b $9c0f2 */
        d1 = (uint16_t)(-(int16_t)d1);              /* 0x09C0EE neg.w d1 */
        d3 = 0u;                                    /* 0x09C0F0 moveq #$0, d3 */
    }

    d1 = (uint16_t)(d1 + rd16(m, a4 + 0x26u));      /* 0x09C0F2 add.w $26(a4), d1 */
    d2 = rd16(m, a4 + 0x0Cu);                       /* 0x09C0F6 move.w $c(a4), d2 */
    d1 = (uint16_t)(d1 - 0x0018u);                  /* 0x09C0FA subi.w #$18, d1 */
    d2 = (uint16_t)(d2 - 0x0040u);                  /* 0x09C0FE subi.w #$40, d2 */

    push_word(m, r, 0x0002u);                       /* 0x09C102 move.w #$2, -(a7) */
    push_word(m, r, rd16(m, a4 + 0x22u));           /* 0x09C106 move.w $22(a4), -(a7) */
    push_word(m, r, (uint16_t)d3);                  /* 0x09C10A move.w d3, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09C10C move.w #$0, -(a7) */
    push_word(m, r, d2);                            /* 0x09C110 move.w d2, -(a7) */
    push_word(m, r, d1);                            /* 0x09C112 move.w d1, -(a7) */
    push_long(m, r, 0x00021DDAu);                   /* 0x09C114 move.l #$21dda, -(a7) */

    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = d3;

    push_long(m, r, 0x0009C120u);                   /* 0x09C11A jsr $8a5e2.l */
    if (Pb_08A5E2(m, r) != 0) {
        return -1;
    }
    r->a[7] += 0x10u;                               /* 0x09C120 lea.l $10(a7), a7 */

    d1 = (uint16_t)(rd16(m, a4 + 0x08u) - 4u);      /* 0x09C124 subq.w #$4, $8(a4) */
    wr16(m, a4 + 0x08u, d1);
    if ((int16_t)d1 >= 0) {                         /* 0x09C128 bpl.b $9c0da */
        r->pc = 0x0009C0DAu;
        return 0;
    }

    wr16(m, a4 + 0x08u, rd16(m, a4 + 0x26u));       /* 0x09C12A move.w $26(a4), $8(a4) */
    push_long(m, r, a4);                            /* 0x09C130 move.l a4, -(a7) */
    push_long(m, r, 0x0009C480u);                   /* 0x09C132 move.l #$9c480, -(a7) */
    push_long(m, r, 0x0009C13Eu);                   /* 0x09C138 jsr $8a414.l */
    if (Pb_08A414(m, r) != 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x09C13E addq.w #$8, a7 */
    wr32(m, a6, 0x0009C148u);                       /* 0x09C140 move.l #$9c148, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x09C146 rts */
    r->a[7] += 4u;
    return 0;
}
