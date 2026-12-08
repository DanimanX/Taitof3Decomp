/* ROM 0x0A8FF6: set up the six overlay sprite lists at 0xC6562..0xC65C2 (four
 * through 0x2EA7C with count $114, two through 0x2ED76 with D5 = 0), then bump
 * D2 and rebuild the last list. */
#include "gl_auto.h"

int Gl_0A8FF6(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0u;                               /* 0x0A8FF6 moveq #$0,d0 */
    r->d[1] = 0u;                               /* 0x0A8FF8 moveq #$0,d1 */
    r->d[2] = set_word(r->d[2], 0x114u);        /* 0x0A8FFA move.w #$114,d2 */
    r->d[3] = set_word(r->d[3], 0x12Au);        /* 0x0A8FFE move.w #$12a,d3 */

    r->a[0] = 0x0C6562u;                        /* 0x0A9002 lea $c6562.l,a0 */
    push_long(m, r, 0x0A900Eu);                 /* 0x0A9008 jsr $2ea7c.l */
    if (Gl_02EA7C(m, r) < 0) return -1;
    r->a[0] = 0x0C6580u;                        /* 0x0A900E lea $c6580.l,a0 */
    push_long(m, r, 0x0A901Au);                 /* 0x0A9014 jsr $2ea7c.l */
    if (Gl_02EA7C(m, r) < 0) return -1;
    r->a[0] = 0x0C65C2u;                        /* 0x0A901A lea $c65c2.l,a0 */
    push_long(m, r, 0x0A9026u);                 /* 0x0A9020 jsr $2ea7c.l */
    if (Gl_02EA7C(m, r) < 0) return -1;

    r->a[0] = 0x0C6574u;                        /* 0x0A9026 lea $c6574.l,a0 */
    r->d[5] = set_word(r->d[5], 0u);            /* 0x0A902C move.w #$0,d5 */
    push_long(m, r, 0x0A9036u);                 /* 0x0A9030 jsr $2ed76.l */
    if (Gl_02ED76(m, r) < 0) return -1;
    r->a[0] = 0x0C6586u;                        /* 0x0A9036 lea $c6586.l,a0 */
    r->d[5] = set_word(r->d[5], 0u);            /* 0x0A903C move.w #$0,d5 */
    push_long(m, r, 0x0A9046u);                 /* 0x0A9040 jsr $2ed76.l */
    if (Gl_02ED76(m, r) < 0) return -1;

    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 2u)); /* 0x0A9046 addq.w #$2,d2 */
    r->a[0] = 0x0C6568u;                        /* 0x0A9048 lea $c6568.l,a0 */
    push_long(m, r, 0x0A9054u);                 /* 0x0A904E jsr $2ea7c.l */
    if (Gl_02EA7C(m, r) < 0) return -1;

    r->a[7] += 4u;                              /* 0x0A9054 rts */
    return 0;
}
