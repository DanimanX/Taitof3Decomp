/* ROM 0x004808: initialize game-over/continue task state, clear tilemap, upload palettes, and yield. */
#include "gl_auto.h"

int Gl_004808(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d7w, d6w;

    r->a[7] += 2u;                                      /* 0x004808 addq.l #$2,a7 */
    wr16(m, a5 - 0x5CEEu, 1u);                          /* 0x00480A move.w #$1,-$5cee(a5) */
    if (rd16(m, a5 - 0x5CECu) != 0u)                    /* 0x004810..0x004814 tst.w -$5cec(a5) ; beq */
        wr16(m, a5 - 0x5CEEu, rd16(m, a5 - 0x5CECu));   /* 0x004816 */
    wr16(m, a5 - 0x5CFAu, 0u);                          /* 0x00481C */
    wr8(m, a5 - 0x5CF6u, 0u);                           /* 0x004820 sf.b */
    wr16(m, a5 - 0x5CF2u, 0u);                          /* 0x004824 */
    wr16(m, a5 - 0x5CE4u, 0u);                          /* 0x004828 */
    wr16(m, a5 - 0x5CE2u, 0u);                          /* 0x00482C */
    wr16(m, a5 - 0x5CF0u, 2u);                          /* 0x004830 */

    r->d[0] = set_word(r->d[0], 0x0802u);               /* 0x004836 move.w #$802,d0 */
    a0 = 0x0061D000u;                                   /* 0x00483A lea.l $61d000.l,a0 */
    for (d7w = 0x001Bu; d7w != 0xFFFFu; d7w--) {        /* 0x004840..0x00484E */
        for (d6w = 0x0027u; d6w != 0xFFFFu; d6w--) {    /* 0x004842..0x004846 */
            wr16(m, a0, 0x0802u);                       /* 0x004844 */
            a0 += 2u;
        }
        a0 += 0x30u;                                    /* 0x00484A lea.l $30(a0),a0 */
    }
    r->d[6] = set_word(r->d[6], 0xFFFFu);
    r->d[7] = set_word(r->d[7], 0xFFFFu);
    r->a[0] = a0;

    wr8(m, a5 - 0x5DA0u, 0xFFu);                        /* 0x004852 st.b */
    wr8(m, a5 - 0x5CE6u, 0xFFu);                        /* 0x004856 st.b */
    wr8(m, a5 - 0x5CE5u, 0x00u);                        /* 0x00485A sf.b */

    r->d[1] = 0x0000000Du;                              /* 0x00485E moveq #$d,d1 */
    r->a[0] = 0x000136CEu;                              /* 0x004860 lea.l $136ce.l,a0 */

    r->d[0] = set_word(r->d[0], 0x0848u);               /* 0x004866 */
    push_long(m, r, 0x0000486Eu);                       /* 0x00486A jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0888u);               /* 0x00486E */
    push_long(m, r, 0x00004876u);                       /* 0x004872 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x08C8u);               /* 0x004876 */
    push_long(m, r, 0x0000487Eu);                       /* 0x00487A jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0908u);               /* 0x00487E */
    push_long(m, r, 0x00004886u);                       /* 0x004882 jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

    r->d[0] = set_word(r->d[0], 0x0948u);               /* 0x004886 */
    push_long(m, r, 0x0000488Eu);                       /* 0x00488A jsr $2c50.w */
    if (Gl_002C50(m, r) < 0)
        return -1;

    push_word(m, r, 1u);                                /* 0x00488E move.w #$1,-(a7) */
    push_long(m, r, 0x00004898u);                       /* 0x004892 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x00004898u)                           /* yielded to scheduler */
        return 0;

    /* 0x004898..0x005480 (no capture reaches past yield, not counted) */
    return -1;
}
