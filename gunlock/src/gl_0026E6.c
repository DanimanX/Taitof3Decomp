/* ROM 0x0026E6: clear 0x2000 bytes of tile RAM at 0x614000 (long fill), paint
 * the 256-column strip at 0x62A400 with the word #$3F, then the strip at
 * 0x624400 with 0, both via 0x27DE. */
#include "gl_auto.h"

/* 0x002914: fill ((D1>>1)+1) words of D0 at (A0)+, leaves D1 low = $FFFF. */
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

int Gl_0026E6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x614000u;                        /* 0x0026E6 lea $614000.l,a0 */
    r->d[1] = 0x2000u;                          /* 0x0026EC move.l #$2000,d1 */
    fill_word_2914(m, r, 0x26F6u);              /* 0x0026F2 jsr $2914.w */
    r->d[0] = set_word(r->d[0], 0x3Fu);         /* 0x0026F6 move.w #$3f,d0 */
    r->a[0] = 0x62A400u;                        /* 0x0026FA lea $62a400.l,a0 */
    push_long(m, r, 0x2704u);                   /* 0x002700 jsr $27de(pc) */
    Gl_0027DE(m, r);
    r->d[0] = 0u;                               /* 0x002704 moveq #$0,d0 */
    r->a[0] = 0x624400u;                        /* 0x002706 lea $624400.l,a0 */
    return Gl_0027DE(m, r);                     /* 0x00270C jmp $27de(pc) */
}
