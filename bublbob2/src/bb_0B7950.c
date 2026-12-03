/* ROM 0x0B7950: initialize enemy object A6 (type 0x12): set active/visible
 * flags, palette/draw priority, sprite 0xC27, Z depth (A5+0x6E1A - 1),
 * palette byte A5+0x6E20, size 0x1818, timer 0x50, and enter mode 4 via
 * 0x01BE54. */
#include "bb_auto.h"

int Bb_0B7950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x80u));       /* 0x0B7950 */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x40u));       /* 0x0B7956 */
    wr8(m, a6 + 3u, 0xC0u);                                    /* 0x0B795C */
    wr8(m, a6 + 0x0Fu, 1u);                                    /* 0x0B7962 */
    wr16(m, a6 + 4u, 0x0C27u);                                 /* 0x0B7968 */
    wr16(m, a6 + 0x10u, 0u);                                   /* 0x0B796E */
    wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a5 + 0x6E1Au) - 1u)); /* 0x0B7972-0x0B7978 */
    wr8(m, a6 + 0x0Eu, rd8(m, a5 + 0x6E20u));                  /* 0x0B797C */
    wr16(m, a6 + 0x18u, 0x1818u);                              /* 0x0B7982 */
    wr16(m, a6 + 0x60u, 0x0050u);                              /* 0x0B7988 */
    push_long(m, r, a6);                                       /* 0x0B798E pea (a6) */
    push_word(m, r, 4u);                                       /* 0x0B7990 move.w #4,-(a7) */
    push_long(m, r, 0x000B799Au);                              /* 0x0B7994 jsr 0x01BE54 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                             /* 0x0B799A adda.w #6,a7 */
    r->a[7] += 4u;                                             /* 0x0B799E rts */
    return 0;
}
