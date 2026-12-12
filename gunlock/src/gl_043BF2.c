/* ROM 0x043BF2: draw the boss shadows until the landing countdown expires. */
#include "gl_auto.h"

/* ROM 0x0444D4: run the movement callback before the common boss update. */
static int finish_boss(const f3mem_t *m, f3regs_t *r)
{
    uint32_t callback = rd32(m, r->a[4] + 0x7Cu);
    push_long(m, r, 0x0444DAu);                   /* 0x0444D4 jsr ([$7c,a4]) */
    int result;
    switch (callback) {
    case 0x04454Cu: result = Gl_04454C(m, r); break;
    case 0x044560u: result = Gl_044560(m, r); break;
    case 0x044580u: result = Gl_044580(m, r); break;
    case 0x0445BCu: result = Gl_0445BC(m, r); break;
    case 0x0445DAu: result = Gl_0445DA(m, r); break;
    default: return -1;
    }
    if (result < 0) return -1;
    return Gl_0445EA(m, r);                       /* 0x0444DA bra.w $445ea */
}

int Gl_043BF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t ticks = rd16(m, a4 + 0x62u) - 1u;    /* 0x043BF2 subq.w */
    wr16(m, a4 + 0x62u, ticks);
    if (ticks & 0x8000u) {                         /* 0x043BF6 bmi */
        wr32(m, a4 + 4u, 0x043C14u);              /* 0x043C00 */
        wr32(m, a4 + 0x7Cu, 0x044580u);           /* 0x043C08 */
        wr32(m, a4 + 0x20u, 0u);                  /* 0x043C10 */
        return Gl_043C14(m, r);                   /* 0x043C14 fall through */
    }
    push_long(m, r, 0x043BFCu);                   /* 0x043BF8 */
    if (Gl_04589A(m, r) < 0) return -1;
    return finish_boss(m, r);                     /* 0x043BFC */
}
