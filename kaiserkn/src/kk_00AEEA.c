/* ROM 0x00AEEA: write inline string "   A MOMENT   " to text plane 0x61CE52 via 0x0022B2, branch to
 * 0x00AF3A, push frame wait count 1, and yield to 0x000A86. */
#include "kk_auto.h"

/* ROM 0x0022B2: copy inline NUL-terminated byte string at return address to -(A0) as words
 * (preserving D6 bits 31..8), leaving A1 at the next even address past the NUL terminator. */
static void sKk_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                 /* 0x0022B2 movea.l (a7), a1 */
    for (;;) {
        uint8_t ch = rd8(m, a1++);                  /* 0x0022B4 move.b (a1)+, d6 */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | ch;
        if (ch == 0u) break;                        /* 0x0022B6 beq.b $22bc */
        r->a[0] -= 2u;                              /* 0x0022B8 move.w d6, -(a0) */
        wr16(m, r->a[0], (uint16_t)r->d[6]);        /* 0x0022BA bra.b $22b4 */
    }
    a1 = (a1 + 1u) & ~1u;                           /* 0x0022BC..0x0022C4 exg/addq/bclr/move.l (a7) */
    wr32(m, r->a[7], a1);
    r->a[1] = a1;                                   /* 0x0022C6 exg.l d6, a1 */
    r->a[7] += 4u;                                  /* 0x0022C8 rts */
}

int Kk_00AEEA(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x0061CE52u;                          /* 0x00AEEA lea.l $61ce52.l, a0 */
    push_long(m, r, 0x0000AEF4u);                   /* 0x00AEF0 jsr $22b2.w */
    sKk_0022B2(m, r);
    push_word(m, r, 0x0001u);                       /* 0x00AF04 bra.b $af3a ; 0x00AF3A move.w #$1, -(a7) */
    push_long(m, r, 0x0000AF42u);                   /* 0x00AF3E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
