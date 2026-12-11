/* ROM 0x03E952: load the +0x60(A4) frame byte into D6.b, run 0x03F2B2 and then
 * continue in 0x03F4EA (tail jump):
 *
 *   03E952  moveq #$0, d6 ; move.b $60(a4), d6
 *   03E958  jsr   $3f2b2(pc)
 *   03E95C  jmp   $3f4ea(pc)
 */
#include "gl_auto.h"

int Gl_03E952(const f3mem_t *m, f3regs_t *r)
{
    /* 0x03E952 moveq #$0, d6 */
    r->d[6] = 0u;
    /* 0x03E954 move.b $60(a4), d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, r->a[4] + 0x0060u);
    /* 0x03E958 jsr $3f2b2(pc) */
    push_long(m, r, 0x0003E95Cu);
    Gl_03F2B2(m, r);
    /* 0x03E95C jmp $3f4ea(pc): its rts returns to our caller */
    return Gl_03F4EA(m, r);
}
