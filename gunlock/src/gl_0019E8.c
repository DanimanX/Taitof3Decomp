/* ROM 0x0019E8: Load diagnostic font and print "TCB OVER" on the text tilemap */
#include "gl_auto.h"

/* ROM 0x001D58: print inline NUL-terminated string from return PC to tilemap A0 (stride 0x80). */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                          /* 0x001D58 movea.l (a7), a1 */
    for (;;) {
        uint8_t glyph = rd8(m, r->a[1]++);              /* 0x001D5A move.b (a1)+, d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        if (glyph == 0u) {                              /* 0x001D5C beq.b $1d66 */
            break;
        }
        wr16(m, r->a[0], (uint16_t)r->d[1]);           /* 0x001D5E move.w d1, (a0) */
        r->a[0] += 0x80u;                               /* 0x001D60 lea $80(a0), a0 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                    /* 0x001D66..0x001D6A move.l a1, d0; addq.l #1, d0; bclr #0, d0 */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E move.l d0, (a7) */
    r->a[7] += 4u;                                      /* 0x001D70 rts */
}

int Gl_0019E8(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0019EEu);                         /* 0x0019E8 jsr $824.l */
    Gl_000824(m, r);
    r->d[1] = set_word(r->d[1], 0x0200u);               /* 0x0019EE move.w #$200, d1 */
    r->a[0] = 0x61C534u;                                /* 0x0019F2 lea $61c534.l, a0 */
    push_long(m, r, 0x0019FEu);                         /* 0x0019F8 jsr $1d58.l */
    print_inline(m, r);
    r->a[7] += 4u;                                      /* 0x001A08 rts */
    return 0;
}
