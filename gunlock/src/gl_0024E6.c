/* ROM 0x0024E6: print the hex digits of D0 (1 nibble at entry 0x24E6, 4 at
 * 0x24F0, 8 at 0x24FA) into the tilemap cursor A0 through the glyph routine
 * 0x252A, restoring D2 and leaving A0 past the last glyph. */
#include "gl_auto.h"

static uint32_t rol32l(uint32_t v, unsigned n)
{
    return (v << n) | (v >> (32u - n));
}

static uint32_t ror32l(uint32_t v, unsigned n)
{
    return (v >> n) | (v << (32u - n));
}

int Gl_0024E6(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    push_word(m, r, (uint16_t)r->d[2]);         /* 0x0024E6 move.w d2,-(a7) */
    push_word(m, r, 0u);                        /* 0x0024E8 move.w #$0,-(a7) */
    r->d[0] = ror32l(r->d[0], 4u);              /* 0x0024EC ror.l #$4,d0 */
    /* 0x0024EE bra.s 0x2500 */

    for (;;) {                                  /* 0x002500 rol.l #$4,d0 */
        r->d[0] = rol32l(r->d[0], 4u);
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]); /* 0x002502 move.w d0,d2 */
        r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] & 0xFu)); /* 0x002504 andi.w #$f,d2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, 0x251Au + (r->d[2] & 0xFFFFu)); /* 0x002508 */
        push_long(m, r, 0x2510u);               /* 0x00250C jsr 0x252A */
        if (Gl_00252A(m, r) < 0)
            return -1;
        cnt = (uint16_t)(rd16(m, r->a[7]) - 1u); /* 0x002510 subq.w #$1,(a7) */
        wr16(m, r->a[7], cnt);
        if ((int16_t)cnt < 0)                   /* 0x002512 bpl.s 0x2500 */
            break;
    }
    r->a[7] += 2u;                              /* 0x002514 addq.w #$2,a7 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x002516 move.w (a7)+,d2 */
    r->a[7] += 2u;
    r->a[7] += 4u;                              /* 0x002518 rts */
    return 0;
}
