/* ROM 0x004A2C: Synthetic entry in the JSR operand. Restore the display frame and yield. */
#include "gl_auto.h"

int Gl_004A2C(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc != 0x004A3Eu) {
        r->d[0] |= 0x50u;                    /* 0x004A2C */
        r->d[0] = rd32(m, r->a[7]);          /* 0x004A30 */
        r->d[1] = rd32(m, r->a[7]+4);
        r->a[0] = rd32(m, r->a[7]+8);
        r->a[1] = rd32(m, r->a[7]+12);
        r->a[7] += 16u;
        push_word(m, r, 1u);                 /* 0x004A34 */
        push_long(m, r, 0x004A3Eu);          /* 0x004A38 */
        r->pc = 0x0014F2u;
        return 0;
    }
    /* Resume after the scheduler (no capture reaches it yet, not counted). */
    r->a[7] += 2u;                           /* 0x004A3E */
    r->d[7] = set_word(r->d[7], r->d[7]-2u); /* 0x004A40 */
    if ((int16_t)r->d[7] >= -4) {            /* 0x004A42, 0x004A46 */
        r->pc = 0x004912u;
    } else {
        wr8(m, r->a[5]-0x5DA0u, 0);          /* 0x004A4A */
        wr8(m, r->a[5]-0x5CE6u, 0);          /* 0x004A4E */
        r->d[1] = set_word(r->d[1], 0x4400u); /* 0x004A52 */
        r->a[0] = 0x61C602u;                 /* 0x004A56 */
        push_long(m, r, 0x004A62u);          /* 0x004A5C */
        r->pc = 0x001D58u;
    }
    return 0;
}
