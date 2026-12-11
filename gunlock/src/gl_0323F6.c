/* ROM 0x0323F6: draw a counted list of sprite strips from (A1)+ using 0x032652 */
#include "gl_auto.h"

int Gl_0323F6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t count = rd16(m, r->a[1]);                  /* 0x0323F6 move.w (a1)+,-(a7) */
    r->a[1] += 2u;
    push_word(m, r, count);

    do {
        push_long(m, r, 0x000323FCu);                   /* 0x0323F8 jsr $32652(pc) */
        if (Gl_032652(m, r) < 0) {
            return -1;
        }
        count = (uint16_t)(rd16(m, r->a[7]) - 1u);      /* 0x0323FC subq.w #1,(a7) */
        wr16(m, r->a[7], count);
    } while ((int16_t)count >= 0);                      /* 0x0323FE bpl.b $323f8 */

    r->a[7] += 2u;                                      /* 0x032400 addq.l #2,a7 */
    r->a[7] += 4u;                                      /* 0x032402 rts */
    return 0;
}
