/* ROM 0x130F60: continuation of the 0x130F24 display-script step (entered
 * from the 0x130F56 word-argument call to 0x2F3A). It discards the word arg at
 * SP, reads the sprite pair of the 0x34EA selector from the 4-byte table at
 * 0x13101C, replaces the first word with (0x34E8<<4)+0x80 when the selector is
 * 1, and queues up to three 0x12-byte sprite records through A5+0x1D00 /
 * A5+0x1CF0. The capture stops at its shared rts (0x131008). */
#include "ea_auto.h"

/* One queue block: eight word pushes and the leading long constant. */
static uint32_t h_block(const f3mem_t *m, uint32_t a0, uint16_t value,
                        uint16_t sym, uint32_t tail)
{
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x0104u);                /* move.w #$104,-(a0) */
    a0 -= 2u; wr16(m, a0, value);                  /* move.w Dn,-(a0) */
    a0 -= 2u; wr16(m, a0, sym);                    /* move.w #sym,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, tail);                   /* move.l #tail,-(a0) */
    return a0;
}

int Ea_130F60(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp0 = r->a[7];
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint16_t d0, d1;

    r->a[7] = sp0 + 2u;                                 /* 0x130F60 addq.l #2,a7 */
    d0 = rd16(m, a5 + 0x34EAu);                         /* 0x130F62 */
    a1 = 0x0013101Cu + (uint32_t)(int32_t)(int16_t)d0 * 4u; /* 0x130F66 lea */
    r->a[1] = a1;
    d0 = rd16(m, a1);                                   /* 0x130F6E */
    r->d[0] = set_word(r->d[0], d0);
    r->a[1] = a1 + 2u;
    d1 = rd16(m, a1 + 2u);                              /* 0x130F70 */
    r->d[1] = set_word(r->d[1], d1);
    r->a[1] = a1 + 4u;
    if (rd16(m, a5 + 0x34EAu) == 1u) {                  /* 0x130F72 bne */
        d0 = (uint16_t)((uint16_t)rd16(m, a5 + 0x34E8u) << 4); /* 0x130F7C */
        d0 = (uint16_t)(d0 + 0x80u);                    /* 0x130F82 */
        r->d[0] = set_word(r->d[0], d0);
    }

    a0 = rd32(m, a5 + 0x1D00u);
    if (rd16(m, a5 + 0x1CF0u) != 0u) {                  /* 0x130F86 beq */
        a0 = h_block(m, a0, d0, 0x0030u, 0x0002342Au);  /* 0x130F8C */
        r->a[0] = a0;
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
    }
    if (rd16(m, a5 + 0x1CF0u) != 0u) {                  /* 0x130FB0 beq */
        a0 = h_block(m, a0, d1, 0x0000u, 0x00022F76u);  /* 0x130FB6 */
        r->a[0] = a0;
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
    }
    d0 = (uint16_t)(d0 - 0x0070u);                      /* 0x130FDA subi.w */
    r->d[0] = set_word(r->d[0], d0);
    if (rd16(m, a5 + 0x1CF0u) != 0u) {                  /* 0x130FDE beq */
        a0 = h_block(m, a0, d0, 0x0060u, 0x00023626u);  /* 0x130FE4 */
        r->a[0] = a0;
        wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
        wr32(m, a5 + 0x1D00u, a0);
    }
    /* 0x131008 rts: the ABORT capture stops here, SP has the word arg removed */
    r->a[7] = sp0 + 2u;
    return 0;
}
