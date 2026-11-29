/* ROM 0x16BB16: snap this elevator rider onto the car when it is within 8 of
 * it. Skip when the object's +0x5E flags carry bit 2 or bit 4. The car edge
 * (A4+0xC2 - 8 when the A4+0xAC side is set, else A4+0xC0 + 8) becomes the new
 * A4+0x46, the four handler longs +0x0C..+0x18 are copied to +0xD4..+0xE0,
 * A3 is parked on the +0x20 stack, handler 0x16C38A is armed, the
 * A5-0x785E counter steps through 0x5C16 and +0x44 is cleared. */
#include "ea_auto.h"

/* 0x5C16: step the A5-0x785E counter with 0x1338 and copy its new word into
 * A4+0xEE. */
static void s_5c16(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x5C1Au);                      /* 0x5C16 jsr $1338.w */
    (void)Ea_001338(m, r);
    /* 0x5C1A move.w -$785e(a5),$ee(a4) */
    wr16(m, r->a[4] + 0x00EEu, rd16(m, r->a[5] - 0x785Eu));
    r->a[7] += 4u;                                 /* 0x5C20 rts */
}

int Ea_16BB16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint32_t a0;
    uint16_t f = rd16(m, a4 + 0x005Eu);

    if (f & 0x2000u) goto l_86;                    /* 0x16BB16 bftst $5e(a4){2:1} */
    if (f & 0x0800u) goto l_86;                    /* 0x16BB1E bftst $5e(a4){4:1} */

    if (rd16(m, a4 + 0x00ACu) == 0u) {             /* 0x16BB26 tst.w $ac(a4) ; beq.b */
        d1 = set_word(r->d[1], rd16(m, a4 + 0x00C0u)); /* 0x16BB3A move.w $c0(a4),d1 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 8u)); /* 0x16BB3E addq.w #$8,d1 */
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x16BB40 move.w $46(a4),d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x00C0u))); /* 0x16BB44 */
    } else {
        d0 = set_word(r->d[0], rd16(m, a4 + 0x00C2u)); /* 0x16BB2C move.w $c2(a4),d0 */
        d1 = set_word(r->d[1], (uint16_t)d0);      /* 0x16BB30 move.w d0,d1 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - 8u)); /* 0x16BB32 subq.w #$8,d1 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a4 + 0x0046u))); /* 0x16BB34 */
    }
    r->d[0] = d0;
    r->d[1] = d1;
    if ((int16_t)(uint16_t)d0 > 8) goto l_86;      /* 0x16BB48 cmpi.w #$8,d0 ; bgt.b */

    wr16(m, a4 + 0x0046u, (uint16_t)d1);           /* 0x16BB4E move.w d1,$46(a4) */
    wr32(m, a4 + 0x00D4u, rd32(m, a4 + 0x000Cu));  /* 0x16BB52 move.l $c(a4),$d4(a4) */
    wr32(m, a4 + 0x00D8u, rd32(m, a4 + 0x0010u));  /* 0x16BB58 */
    wr32(m, a4 + 0x00DCu, rd32(m, a4 + 0x0014u));  /* 0x16BB5E */
    wr32(m, a4 + 0x00E0u, rd32(m, a4 + 0x0018u));  /* 0x16BB64 */
    a0 = rd32(m, a4 + 0x0020u);                    /* 0x16BB6A movea.l $20(a4),a0 */
    a0 -= 4u;                                      /* 0x16BB6E move.l a3,-(a0) */
    wr32(m, a0, r->a[3]);
    r->a[0] = a0;
    wr32(m, a4 + 0x0020u, a0);                     /* 0x16BB70 move.l a0,$20(a4) */
    r->a[3] = 0x0016C38Au;                         /* 0x16BB74 movea.l #$16c38a,a3 */
    wr32(m, a4 + 0x001Cu, r->a[3]);                /* 0x16BB7A move.l a3,$1c(a4) */
    push_long(m, r, 0x16BB82u);                    /* 0x16BB7E jsr $5c16.w */
    s_5c16(m, r);
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x16BB82 clr.w $44(a4) */

l_86:
    r->a[7] += 4u;                                 /* 0x16BB86 rts */
    return 0;
}
