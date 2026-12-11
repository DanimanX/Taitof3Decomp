/* ROM 0x0044B2: dispatch sprite-slot records 0x4F, 0x50 and 0x4E through
 * 0x0B57D2. */
#include "gl_auto.h"

int Gl_0044B2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x004Fu);                        /* 0x0044B2 move.w #$4f,-(a7) */
    push_long(m, r, 0x0044BCu);                      /* 0x0044B6 jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                   /* 0x0044BC addq.l #$2,a7 */

    push_word(m, r, 0x0050u);                        /* 0x0044BE move.w #$50,-(a7) */
    push_long(m, r, 0x0044C8u);                      /* 0x0044C2 jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                   /* 0x0044C8 addq.l #$2,a7 */

    push_word(m, r, 0x004Eu);                        /* 0x0044CA move.w #$4e,-(a7) */
    push_long(m, r, 0x0044D4u);                      /* 0x0044CE jsr $b57d2.l */
    if (Gl_0B57D2(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                   /* 0x0044D4 addq.l #$2,a7 */

    r->a[7] += 4u;                                   /* 0x0044D6 rts */
    return 0;
}
