/* ROM 0x0A86D4: run the "2500" sound start-up pair twice (D7 = 1, dbra), i.e.
 * call 0x0A85FE, then 0x0A86BA, then 0x0014F2 with the word 1 as its stack
 * argument, and pop that argument again. */
#include "gl_auto.h"

int Gl_0A86D4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t w;

    r->d[7] = 1u;                               /* 0x0A86D4 moveq #$1,d7 */

    do {
        push_long(m, r, 0x0A86DCu);             /* 0x0A86D6 jsr $0A85FE */
        Gl_0A85FE(m, r);
        push_long(m, r, 0x0A86E2u);             /* 0x0A86DC jsr $0A86BA */
        Gl_0A86BA(m, r);
        push_word(m, r, 0x0001u);               /* 0x0A86E2 move.w #$1,-(a7) */
        push_long(m, r, 0x0A86ECu);             /* 0x0A86E6 jsr $0014F2 */
        Gl_0014F2(m, r);
        r->a[7] += 2u;                          /* 0x0A86EC addq.l #$2,a7 */
        w = (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x0A86EE dbra d7 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | w;
    } while (w != 0xFFFFu);

    r->a[7] += 4u;                              /* 0x0A86F2 rts */
    return 0;
}
