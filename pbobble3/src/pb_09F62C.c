/* ROM 0x09F62C: wait for A5-0x3F6 >= 0, then initialize falling character fields at A4 and advance (A6) to $9F678. */
#include "pb_auto.h"

/* partial 0x09A862: look up sprite palette/priority word from ROM 0x09A8F0[D0.w]. */
static int sub_09A862(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a0 = 0x0009A8F0u;

    r->a[7] = save_sp;
    wr32(m, save_sp, r->a[0]);

    d0w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0w * 2u);
    r->d[0] = set_word(r->d[0], d0w);

    r->a[0] = rd32(m, save_sp);
    r->a[7] = sp + 4u;
    return 0;
}

int Pb_09F62C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint16_t d0w;
    int rc;

    if ((int16_t)rd16(m, a5 - 0x03F6u) < 0) {       /* 0x09F62C cmpi.w #$0, -$3f6(a5) ; 0x09F632 blt.b $9f624 */
        wr32(m, r->a[6], 0x0009F62Cu);              /* 0x09F624 move.l #$9f62c, (a6) */
        r->a[7] += 4u;                              /* 0x09F62A rts */
        return 0;
    }

    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x30FAu)); /* 0x09F634 move.w $30fa(a5), d0 */
    push_long(m, r, 0x0009F63Eu);                   /* 0x09F638 jsr $9a862.l */
    if ((rc = sub_09A862(m, r)) < 0) {
        return rc;
    }

    wr16(m, a4 + 0x22u, (uint16_t)r->d[0]);         /* 0x09F63E move.w d0, $22(a4) */
    d0w = 0x00A0u;                                  /* 0x09F642 move.w #$a0, d0 */
    if (rd16(m, a5 + 0x30FAu) != 0u) {              /* 0x09F646 tst.w $30fa(a5) ; 0x09F64A beq.b $9f64e */
        d0w = (uint16_t)(d0w + 1u);                 /* 0x09F64C addq.w #$1, d0 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4 + 8u, d0w);                          /* 0x09F64E move.w d0, $8(a4) */
    wr16(m, a4 + 0x0Cu, 0xFFC0u);                   /* 0x09F652 move.w #$ffc0, $c(a4) */
    wr16(m, a4 + 0x0Au, 0u);                        /* 0x09F658 clr.w $a(a4) */
    wr16(m, a4 + 0x0Eu, 0u);                        /* 0x09F65C clr.w $e(a4) */
    wr32(m, a4 + 0x14u, 0x00004000u);               /* 0x09F660 move.l #$4000, $14(a4) */
    wr32(m, a4 + 0x1Cu, 0x0001329Au);               /* 0x09F668 move.l #$1329a, $1c(a4) */
    wr32(m, r->a[6], 0x0009F678u);                  /* 0x09F670 move.l #$9f678, (a6) */
    r->a[7] += 4u;                                  /* 0x09F676 rts */
    return 0;
}
