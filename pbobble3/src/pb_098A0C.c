/* ROM 0x098A0C: initialize player-win state via 0x098B3A and set state handler A5-0x3DA to 0x098A1A. */
#include "pb_auto.h"

/* ROM 0x0976B8: clear stage-select work fields A5+0x30BC..A5+0x30C6. */
static int sub_0976B8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 + 0x30BCu, 0u);                      /* 0x0976B8 clr.l $30bc(a5) */
    wr32(m, a5 + 0x30C0u, 0u);                      /* 0x0976BC clr.l $30c0(a5) */
    wr16(m, a5 + 0x30C6u, 0u);                      /* 0x0976C0 clr.w $30c6(a5) */
    wr16(m, a5 + 0x30C4u, 0u);                      /* 0x0976C4 clr.w $30c4(a5) */
    r->a[7] += 4u;                                  /* 0x0976C8 rts */
    return 0;
}

/* ROM 0x098B3A: clear stage fields via 0x0976B8 and store 0-based active player index in A5+0x30D0. */
static int sub_098B3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t d0b;
    uint16_t d0w;
    int rc;

    push_long(m, r, 0x00098B40u);                   /* 0x098B3A jsr $976b8.l */
    if ((rc = sub_0976B8(m, r)) < 0) {
        return rc;
    }
    d0b = (uint8_t)(rd8(m, 0x0041F85Eu) - 1u);      /* 0x098B40..0x098B46 move.b $41f85e.l, d0 ; subq.b #$1, d0 */
    d0w = (uint16_t)(int16_t)(int8_t)d0b;           /* 0x098B48 ext.w d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 + 0x30D0u, d0w);                     /* 0x098B4A move.w d0, $30d0(a5) */
    r->a[7] += 4u;                                  /* 0x098B4E rts */
    return 0;
}

int Pb_098A0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x00098A10u);                   /* 0x098A0C bsr.w $98b3a */
    if ((rc = sub_098B3A(m, r)) < 0) {
        return rc;
    }
    wr32(m, a5 - 0x03DAu, 0x00098A1Au);             /* 0x098A10 move.l #$98a1a, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x098A18 rts */
    return 0;
}
