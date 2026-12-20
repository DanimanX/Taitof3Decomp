/* ROM 0x02C032: AI task entry; pop actor A2, init via Kk_02A522, install callbacks, enter 0x02A596/0x02A8A2 and yield at 0x000A86 */
#include "kk_auto.h"

int Kk_02C032(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2;

    a2 = rd32(m, r->a[7]);                                      /* 0x02C032 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;

    push_long(m, r, 0x0002C03Au);                               /* 0x02C034 jsr $2a522.l */
    if (Kk_02A522(m, r) < 0) return -1;

    wr32(m, a2 + 0x0100u, 0x0002C5EEu);                         /* 0x02C03A move.l #$2c5ee, $100(a2) */
    wr32(m, a2 + 0x0104u, 0x0002C5A8u);                         /* 0x02C042 move.l #$2c5a8, $104(a2) */
    wr32(m, a2 + 0x0108u, 0x0002C41Eu);                         /* 0x02C04A move.l #$2c41e, $108(a2) */
    wr32(m, a2 + 0x010Cu, 0x0002C41Eu);                         /* 0x02C052 move.l #$2c41e, $10c(a2) */
    wr16(m, a2 + 0x011Eu, 0u);                                  /* 0x02C05A clr.w $11e(a2) */

    push_long(m, r, 0x0002C064u);                               /* 0x02C05E jsr $2a596.l */
    push_long(m, r, 0x0002A59Au);                               /* 0x02A596 jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                   /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                               /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
