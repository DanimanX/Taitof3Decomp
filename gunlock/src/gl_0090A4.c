/* ROM 0x0090A4: cooperative ending/credits palette sequence task; spawns 0x949C, uploads initial palette 0x8FE2 via Gl_002C50, and yields via Gl_0014F2 */
#include "gl_auto.h"

int Gl_0090A4(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0090A4..0x0090B4: spawn companion task 0x949C */
    push_long(m, r, 0x0000949Cu);                           /* 0x0090A4 move.l #$949c, -(a7) */
    push_word(m, r, 1u);                                    /* 0x0090AA move.w #$1, -(a7) */
    push_long(m, r, 0x000090B4u);                           /* 0x0090AE jsr $16aa.l */
    if (Gl_0016AA(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                          /* 0x0090B4 addq.l #$6, a7 */

    /* 0x0090B6..0x0090BC: link frame and load script table */
    push_long(m, r, r->a[6]);                               /* 0x0090B6 link.w a6, #$ffc0 */
    r->a[6] = r->a[7];
    r->a[7] -= 0x40u;
    r->a[4] = 0x00009312u;                                  /* 0x0090BA lea.l $9312(pc), a4 */

    /* 0x0090BE..0x0090CE: upload initial palette */
    r->d[1] = 0x0000000Eu;                                  /* 0x0090BE moveq #$e, d1 */
    r->a[0] = 0x00008FE2u;                                  /* 0x0090C0 lea.l $8fe2(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0404u);                   /* 0x0090C4 move.w #$404, d0 */
    push_long(m, r, 0x000090CEu);                           /* 0x0090C8 jsr $2c50.l */
    if (Gl_002C50(m, r) < 0)
        return -1;

    /* 0x0090CE..0x0090D8: yield 1 frame */
    push_word(m, r, 1u);                                    /* 0x0090CE move.w #$1, -(a7) */
    push_long(m, r, 0x000090D8u);                           /* 0x0090D2 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000090D8u)
        return 0;

    /* 0x0090D8.. (no capture reaches past yield, not counted) */
    return -1;
}
