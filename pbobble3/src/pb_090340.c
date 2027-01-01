/* ROM 0x090340: queue four consecutive 16-color palette fade-out slots starting at palette index D1 over 2^D2 steps from A0. */
#include "pb_auto.h"

int Pb_090340(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x0010u);                                   /* 0x090340 move.w #$10, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);                         /* 0x090344 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                         /* 0x090346 move.w d1, -(a7) */
    push_long(m, r, r->a[0]);                                   /* 0x090348 move.l a0, -(a7) */
    push_long(m, r, 0x00090350u);                               /* 0x09034A jsr $3020.l */
    Pb_003020(m, r);
    r->a[7] += 0x0Au;                                           /* 0x090350 lea.l $a(a7), a7 */
    r->a[0] += 0x40u;                                           /* 0x090354 adda.w #$40, a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u));      /* 0x090358 addq.w #$1, d1 */

    push_word(m, r, 0x0010u);                                   /* 0x09035A move.w #$10, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);                         /* 0x09035E move.w d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                         /* 0x090360 move.w d1, -(a7) */
    push_long(m, r, r->a[0]);                                   /* 0x090362 move.l a0, -(a7) */
    push_long(m, r, 0x0009036Au);                               /* 0x090364 jsr $3020.l */
    Pb_003020(m, r);
    r->a[7] += 0x0Au;                                           /* 0x09036A lea.l $a(a7), a7 */
    r->a[0] += 0x40u;                                           /* 0x09036E adda.w #$40, a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u));      /* 0x090372 addq.w #$1, d1 */

    push_word(m, r, 0x0010u);                                   /* 0x090374 move.w #$10, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);                         /* 0x090378 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                         /* 0x09037A move.w d1, -(a7) */
    push_long(m, r, r->a[0]);                                   /* 0x09037C move.l a0, -(a7) */
    push_long(m, r, 0x00090384u);                               /* 0x09037E jsr $3020.l */
    Pb_003020(m, r);
    r->a[7] += 0x0Au;                                           /* 0x090384 lea.l $a(a7), a7 */
    r->a[0] += 0x40u;                                           /* 0x090388 adda.w #$40, a0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u));      /* 0x09038C addq.w #$1, d1 */

    push_word(m, r, 0x0010u);                                   /* 0x09038E move.w #$10, -(a7) */
    push_word(m, r, (uint16_t)r->d[2]);                         /* 0x090392 move.w d2, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);                         /* 0x090394 move.w d1, -(a7) */
    push_long(m, r, r->a[0]);                                   /* 0x090396 move.l a0, -(a7) */
    push_long(m, r, 0x0009039Eu);                               /* 0x090398 jsr $3020.l */
    Pb_003020(m, r);
    r->a[7] += 0x0Au;                                           /* 0x09039E lea.l $a(a7), a7 */

    r->a[7] += 4u;                                              /* 0x0903A2 rts */
    return 0;
}
