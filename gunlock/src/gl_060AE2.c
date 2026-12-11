/* ROM 0x060AE2: clear part active list, reset 8 part flags, and stagger phase timers by difficulty. */
#include "gl_auto.h"

int Gl_060AE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a2 = a4 + 0x160u;                           /* 0x060AE2 lea.l $160(a4), a2 */
    uint32_t a1 = a4 + 0x100u;                           /* 0x060AE6 lea.l $100(a4), a1 */
    uint32_t d0, d1, d2;

    for (unsigned i = 0; i < 8u; i++) {                  /* 0x060AEA..0x060AF8 clr.l (a1)+ */
        wr32(m, a1, 0u);
        a1 += 4u;
    }
    for (unsigned i = 0; i < 8u; i++)                    /* 0x060AFA..0x060B16 st.b $10+0x20*i(a2) */
        wr8(m, a2 + 0x10u + i * 0x20u, 0xFFu);
    for (unsigned i = 0; i < 8u; i++)                    /* 0x060B1A..0x060B36 sf.b $11+0x20*i(a2) */
        wr8(m, a2 + 0x11u + i * 0x20u, 0u);

    d1 = 0x0000002Du;                                    /* 0x060B3A moveq #$2d, d1 */
    d0 = (uint32_t)rd16(m, a5 - 0x5CF0u) * 3u;           /* 0x060B3C..0x060B40 move.w -$5cf0(a5), d0 ; mulu.w #3, d0 */
    d1 = set_word(d1, (uint16_t)(d1 - d0));              /* 0x060B44 sub.w d0, d1 */
    d1 = set_word(d1, (uint16_t)((int16_t)d1 >> 1));     /* 0x060B46 asr.w #1, d1 */
    d1 = set_word(d1, (uint16_t)(d1 + 9u));              /* 0x060B48 addi.w #9, d1 */

    d0 = 0x00000068u;                                    /* 0x060B4C moveq #$68, d0 */
    wr16(m, a2 + 0x7Cu, (uint16_t)d0);                   /* 0x060B4E move.w d0, $7c(a2) */
    wr16(m, a2 + 0x9Cu, (uint16_t)d0);                   /* 0x060B52 move.w d0, $9c(a2) */
    d0 = set_word(d0, (uint16_t)(d0 + d1));              /* 0x060B56 add.w d1, d0 */
    wr16(m, a2 + 0x5Cu, (uint16_t)d0);                   /* 0x060B58 move.w d0, $5c(a2) */
    wr16(m, a2 + 0xBCu, (uint16_t)d0);                   /* 0x060B5C move.w d0, $bc(a2) */
    d0 = set_word(d0, (uint16_t)(d0 + d1));              /* 0x060B60 add.w d1, d0 */
    wr16(m, a2 + 0x3Cu, (uint16_t)d0);                   /* 0x060B62 move.w d0, $3c(a2) */
    wr16(m, a2 + 0xDCu, (uint16_t)d0);                   /* 0x060B66 move.w d0, $dc(a2) */
    d0 = set_word(d0, (uint16_t)(d0 + d1));              /* 0x060B6A add.w d1, d0 */
    wr16(m, a2 + 0x1Cu, (uint16_t)d0);                   /* 0x060B6C move.w d0, $1c(a2) */
    wr16(m, a2 + 0xFCu, (uint16_t)d0);                   /* 0x060B70 move.w d0, $fc(a2) */

    wr8(m, a4 + 0xF8u, 0u);                              /* 0x060B74 sf.b $f8(a4) */
    d0 = set_word(d0, (uint16_t)(d0 - 0x20u));           /* 0x060B78 subi.w #$20, d0 */
    d1 = set_word(d1, 0x0080u);                          /* 0x060B7C move.w #$80, d1 */
    d2 = set_word(r->d[2], 0x0080u);                     /* 0x060B80 move.w d1, d2 */
    d1 = set_word(d1, (uint16_t)(d1 + d2));              /* 0x060B82 add.w d2, d1 */
    d1 = set_word(d1, (uint16_t)(d1 + d2));              /* 0x060B84 add.w d2, d1 */
    d0 = set_word(d0, (uint16_t)(d0 + d1));              /* 0x060B86 add.w d1, d0 */
    d0 = set_word(d0, (uint16_t)(d0 + 0x10u));           /* 0x060B88 addi.w #$10, d0 */
    wr16(m, a4 + 0xB8u, (uint16_t)d0);                   /* 0x060B8C move.w d0, $b8(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                       /* 0x060B90 rts */
    return 0;
}
