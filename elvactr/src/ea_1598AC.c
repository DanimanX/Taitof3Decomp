/* ROM 0x1598AC: derive two A4-relative values from the words at A4+0x46 and
 * A4+0x4A through the 0xBD6E0 / 0xBD7E6 helpers (result +0x10 -> A4+0xBE,
 * result -0x10 -> A4+0xC0), then tail-jump to 0x3AA0.
 *
 *   1598AC  d0.w = word[A4+0x46] ; d1.w = word[A4+0x4A] ; d2.w = d1.w
 *   1598B6  d1.w -= 0x14 ; d2.w -= 4
 *   1598BE  push d2.w, d1.w, d0.w ; jsr 0xBD6E0
 *   1598CA  d3.w = pop.w ; A1 = pop.l (the two words pushed above, as one long)
 *   1598CE  d3.w += 0x10 ; word[A4+0xBE] = d3.w
 *   1598D6  same three pushes ; jsr 0xBD7E6
 *   1598F4  d3.w = pop.w ; A1 = pop.l ; d3.w -= 0x10 ; word[A4+0xC0] = d3.w
 *   159900  jmp 0x3AA0   (tail call: 0x3AA0's rts pops this routine's return address)
 *
 * Note the original pops the three pushed words as one word + one long, so A1
 * ends up holding (d1.w << 16) | d2.w rather than a pointer. */
#include "ea_auto.h"

/* ROM 0x003AA0: movea.l $14(a4),a0 ; jmp (a0) -- enter the object's current
 * step routine, leaving A0 = the step pointer. A `jmp (An)` pushes nothing, so
 * the target starts with this routine's return address still on the stack and
 * its rts pops it; calling the translated step directly reproduces that.
 * (Ea_003AA0, the transformed dispatcher, has no case for 0x159A34.) */
static int ea_step_jump(const f3mem_t *m, f3regs_t *r)
{
    uint32_t target = rd32(m, r->a[4] + 0x14u);

    r->a[0] = target;                       /* 0x003AA0 movea.l $14(a4),a0 */
    if (target == 0x00159A34u)                /* 0x003AA4 jmp (a0) */
        return Ea_159A34(m, r);
    return -1;                               /* step routine not translated */
}

int Ea_1598AC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x1598AC..0x1598BA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)(uint16_t)(r->d[1] - 0x14u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)(uint16_t)(r->d[2] - 4u);

    /* 0x1598BE..0x1598C4 */
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x001598CAu);
    Ea_0BD6E0(m, r);

    /* 0x1598CA..0x1598D2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(uint16_t)(r->d[3] + 0x10u);
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[3]);

    /* 0x1598D6..0x1598E4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x46u);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)(uint16_t)(r->d[1] - 0x14u);
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint32_t)(uint16_t)(r->d[2] - 4u);

    /* 0x1598E8..0x1598EE */
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[1]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x001598F4u);
    Ea_0BD7E6(m, r);

    /* 0x1598F4..0x1598FC */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[7]);
    r->a[7] += 2u;
    r->a[1] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint32_t)(uint16_t)(r->d[3] - 0x10u);
    wr16(m, a4 + 0xC0u, (uint16_t)r->d[3]);

    /* 0x159900 jmp 0x3AA0: tail call, SP already holds this routine's return
     * address, which the callee's rts pops (leaving A7 = entry SP + 4). */
    return ea_step_jump(m, r);
}
