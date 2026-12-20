/* ROM 0x04FA40: task-body segment yielding 1 frame via jsr $A86, then filling 96 words at 0x628000+disp with 0x0080 and at 0x62A000+disp with 0x003E before calling task exit 0x000CFE. */
#include "kk_auto.h"

int Kk_04FA40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d1w;

    switch (r->pc) {
    case 0x0004FA40u: goto L_04FA40;
    case 0x0004FA4Au: goto L_04FA4A;
    default: return -1;
    }

L_04FA40:
    r->a[7] += 2u;                                                 /* 0x04FA40 addq.l #$2, a7 */
    push_word(m, r, 0x0001u);                                      /* 0x04FA42 move.w #$1, -(a7) */
    push_long(m, r, 0x0004FA4Au);                                  /* 0x04FA46 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_04FA4A:
    r->a[7] += 2u;                                                 /* 0x04FA4A addq.l #$2, a7 */
    a0 = 0x00628000u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x04FA4C..0x04FA52 lea $628000, a0 ; adda.w -$7ef8(a5), a0 */
    d1w = 0x005Fu;                                                 /* 0x04FA56 moveq #$5f, d1 */
    r->d[0] = set_word(r->d[0], 0x0080u);                          /* 0x04FA58 move.w #$80, d0 */
    do {
        wr16(m, a0, 0x0080u);                                      /* 0x04FA5C move.w d0, (a0)+ */
        a0 += 2u;
    } while (d1w-- != 0u);                                         /* 0x04FA5E dbra d1, $4fa5c */

    a0 = 0x0062A000u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u); /* 0x04FA62..0x04FA68 lea $62a000, a0 ; adda.w -$7ef8(a5), a0 */
    r->d[0] = set_word(r->d[0], 0x003Eu);                          /* 0x04FA6C move.w #$3e, d0 */
    d1w = 0x005Fu;                                                 /* 0x04FA70 move.w #$5f, d1 */
    do {
        wr16(m, a0, 0x003Eu);                                      /* 0x04FA74 move.w d0, (a0)+ */
        a0 += 2u;
    } while (d1w-- != 0u);                                         /* 0x04FA76 dbra d1, $4fa74 */

    r->a[0] = a0;
    r->d[1] = 0x0000FFFFu;                                         /* d1 = 0x5f from moveq, dbra leaves 0xFFFF */
    push_long(m, r, 0x0004FA7Eu);                                  /* 0x04FA7A jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
