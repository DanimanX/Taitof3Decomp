/* ROM 0x005DA4: clear the text tilemap via 0x00273A and jump to reset at 0x000A7C. */
#include "gl_auto.h"

/* ROM 0x00273A: clear 0x2000 bytes of text tilemap RAM starting at 0x61C000. */
static void clear_text_tilemap(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061C000u;                              /* 0x00273A lea.l $61c000.l, a0 */
    r->d[1] = 0x00002000u;                              /* 0x002740 move.l #$2000, d1 */
    /* 0x002746 jmp $2914.w */
    /* ROM 0x002914: zero-fill D1 bytes (D1/2 words) at A0. */
    r->d[0] = set_word(r->d[0], 0u);                    /* 0x002914 clr.w d0 */
    r->d[1] >>= 1u;                                     /* 0x002916 lsr.l #$1, d1 */
    uint16_t count = (uint16_t)((uint16_t)r->d[1] - 1u); /* 0x002918 subq.w #$1, d1 */
    for (;;) {
        wr16(m, r->a[0], (uint16_t)r->d[0]);            /* 0x00291A move.w d0, (a0)+ */
        r->a[0] += 2u;
        if (count == 0u)                                /* 0x00291C dbra d1, $291a */
            break;
        count--;
    }
    r->d[1] = set_word(r->d[1], 0xFFFFu);
    r->a[7] += 4u;                                      /* 0x002920 rts */
}

int Gl_005DA4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00005DAAu);                       /* 0x005DA4 jsr $273a.l */
    clear_text_tilemap(m, r);
    r->pc = 0x00000A7Cu;                                /* 0x005DAA bra.w $a7c */
    return 0;
}
