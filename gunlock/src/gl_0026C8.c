/* ROM 0x0026C8: clear 0x2000 bytes of tile RAM at 0x612000 (long fill), then
 * paint the 0x200-byte column at 0x62A200 with the word #$3F via 0x27DE. */
#include "gl_auto.h"

/* 0x002914: fill (D1>>1)+1 words of D0 at (A0)+, leaves D1 low = $FFFF. */
static void fill_word_2914(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint16_t c;

    push_long(m, r, ret);                       /* jsr return address */
    r->d[0] &= 0xFFFF0000u;                     /* 0x002914 clr.w d0 */
    r->d[1] >>= 1;                              /* 0x002916 lsr.l #$1,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x002918 subq.w #$1,d1 */
    c = (uint16_t)r->d[1];
    do {
        wr16(m, r->a[0], (uint16_t)r->d[0]);    /* 0x00291A move.w d0,(a0)+ */
        r->a[0] += 2u;
        c = (uint16_t)(c - 1u);                 /* 0x00291C dbra d1,$291a */
    } while (c != 0xFFFFu);
    r->d[1] = set_word(r->d[1], c);
    r->a[7] += 4u;                              /* 0x002920 rts */
}

int Gl_0026C8(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x612000u;                        /* 0x0026C8 lea $612000.l,a0 */
    r->d[1] = 0x2000u;                          /* 0x0026CE move.l #$2000,d1 */
    fill_word_2914(m, r, 0x26D8u);              /* 0x0026D4 jsr $2914.w */
    r->d[0] = set_word(r->d[0], 0x3Fu);         /* 0x0026D8 move.w #$3f,d0 */
    r->a[0] = 0x62A200u;                        /* 0x0026DC lea $62a200.l,a0 */
    return Gl_0027DE(m, r);                     /* 0x0026E2 jmp 0x27DE */
}
