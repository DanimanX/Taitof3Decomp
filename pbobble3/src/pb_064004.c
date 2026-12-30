/* ROM 0x064004: pop an entry from the pool stack at A5-0x60D0 (< 0x401F94), zero 0x100 bytes at it via 0x064024, and return it in A4/D0 (or 0 if empty). */
#include "pb_auto.h"

/* ROM 0x064024: clear 0x80 words (0x100 bytes) starting at A4. */
static int sub_064024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[4];                          /* 0x064024 movea.l a4,a0 */
    uint16_t d2w = 0x007Fu;                         /* 0x064026 move.w #$7f,d2 */

    r->d[1] = 0u;                                   /* 0x06402A moveq #$0,d1 */
    for (;;) {                                      /* 0x06402C..0x06402E */
        wr16(m, a0, 0u);                            /* 0x06402C move.w d1,(a0)+ */
        a0 += 2u;
        if (d2w == 0u) break;
        d2w--;
    }
    r->a[0] = a0;
    r->d[2] = set_word(r->d[2], 0xFFFFu);
    r->a[7] += 4u;                                  /* 0x064032 rts */
    return 0;
}

int Pb_064004(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x60D0u);            /* 0x064004 movea.l -$60d0(a5),a0 */

    r->a[0] = a0;
    if (a0 < 0x00401F94u) {                         /* 0x064008..0x06400E cmpa.l #$401f94,a0 ; bcc.b $64020 */
        uint32_t a4 = rd32(m, a0);                  /* 0x064010 movea.l (a0),a4 */
        r->a[4] = a4;
        r->d[0] = a4;                               /* 0x064012 move.l a4,d0 */
        wr32(m, a0, 0u);                            /* 0x064014 clr.l (a0)+ */
        a0 += 4u;
        r->a[0] = a0;
        wr32(m, a5 - 0x60D0u, a0);                  /* 0x064016 move.l a0,-$60d0(a5) */
        push_long(m, r, 0x0006401Eu);               /* 0x06401A bsr.w $64024 */
        sub_064024(m, r);
    } else {
        r->d[0] = 0u;                               /* 0x064020 moveq #$0,d0 */
    }
    r->a[7] += 4u;                                  /* 0x064022 rts */
    return 0;
}
