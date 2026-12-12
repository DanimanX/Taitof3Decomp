/* ROM 0x023830: Copy a byte from the injected entry and suspend the task for 32 ticks. */
#include "gl_auto.h"

int Gl_023830(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[3], rd8(m, r->a[0])); /* 0x023830 within preceding JSR operand */
    ++r->a[3];
    push_word(m, r, 0x20u); /* 0x023832 */
    push_long(m, r, 0x2383Cu); /* 0x023836 */
    return Gl_0014F2(m, r);
}
