/* ROM 0x03E960: hand A4+0x38 and the byte at A4+0x60 to 0x03A982, store the
 * result back at A4+0x38 and A4+0x62, run 0x03F262 and tail into 0x03F4EA. */
#include "gl_auto.h"

int Gl_03E960(const f3mem_t *m, f3regs_t *r)
{
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x60u);    /* 0x03E960 move.b $60(a4),d2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0100u;                    /* 0x03E964 move.w #$100,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x38u);   /* 0x03E968 move.w $38(a4),d0 */

    push_long(m, r, 0x03E972u);                                     /* 0x03E96C jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;

    wr16(m, r->a[4] + 0x38u, (uint16_t)r->d[0]);                    /* 0x03E972 move.w d0,$38(a4) */
    wr16(m, r->a[4] + 0x62u, (uint16_t)r->d[0]);                    /* 0x03E976 move.w d0,$62(a4) */

    push_long(m, r, 0x03E97Eu);                                     /* 0x03E97A jsr $3f262(pc) */
    if (Gl_03F262(m, r) < 0)
        return -1;

    if (Gl_03F4EA(m, r) < 0)                                        /* 0x03E97E jmp $3f4ea(pc) */
        return -1;
    return 0;
}
