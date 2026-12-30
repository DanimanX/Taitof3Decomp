/* ROM 0x090530: tail of 0x0904C2 — when Z is clear on entry, draw optional third sub-layer sprite from A0[flag] at (D0 + A3[0x14], D1 + A3[0x16]). */
#include "pb_auto.h"

int Pb_090530(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];

    if ((r->sr & 0x0004u) != 0u) {                      /* 0x090530 beq.b $90566 */
        r->a[7] += 4u;                                  /* 0x090566 rts */
        return 0;
    }

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a3 + 0x14u))); /* 0x090532 add.w $14(a3), d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a3 + 0x16u))); /* 0x090536 add.w $16(a3), d1 */
    d2 = set_word(d2, rd16(m, a5 + 0x3010u));           /* 0x09053A move.w $3010(a5), d2 */
    d2 = set_word(d2, (uint16_t)(d2 & 8u));             /* 0x09053E andi.w #$8, d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 >> 1));   /* 0x090542 lsr.w #$1, d2 */
    d2 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d2); /* 0x090544 move.l (a0, d2.w), d2 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    if (d2 != 0u) {                                     /* 0x090548 beq.b $90566 */
        push_word(m, r, 0x0000u);                       /* 0x09054A move.w #$0, -(a7) */
        push_word(m, r, 0x01A1u);                       /* 0x09054E move.w #$1a1, -(a7) */
        push_word(m, r, (uint16_t)d1);                  /* 0x090552 move.w d1, -(a7) */
        push_word(m, r, (uint16_t)d0);                  /* 0x090554 move.w d0, -(a7) */
        push_word(m, r, 0x0000u);                       /* 0x090556 move.w #$0, -(a7) */
        push_long(m, r, d2);                            /* 0x09055A move.l d2, -(a7) */
        push_long(m, r, 0x00090562u);                   /* 0x09055C jsr $2a70.l */
        Pb_002A70(m, r);
        r->a[7] += 0x0Eu;                               /* 0x090562 lea.l $e(a7), a7 */
    }

    r->a[7] += 4u;                                      /* 0x090566 rts */
    return 0;
}
