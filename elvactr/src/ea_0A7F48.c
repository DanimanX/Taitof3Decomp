/* ROM 0x0A7F48: switch an object's AI record to its "aim/attack" entry — set
 * the A4+0x5E flags 14 and 11, store the state word 2 at A4+0x5A, clear flags
 * 0/1/2/12 and the A4+0x8C/0x90/0x94 words, stash the next mind function
 * (0x000A8D8A, or one of the 0x000A8D66/0x000A8D78 variants) in A4+0x1C and
 * tail-jump to 0x003F92, which finishes the mind setup and returns. */
#include "ea_auto.h"

/* 0x004D70: install the four sub-state entry points and clear the A4+0x70..0x78
 * counters. Leaf: no stack use. */
static void s_0004d70(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x0Cu, 0x00003FD8u);               /* 0x004D70 */
    wr32(m, a4 + 0x10u, 0x00003FDEu);               /* 0x004D78 */
    wr32(m, a4 + 0x14u, 0x00003FE4u);               /* 0x004D80 */
    wr32(m, a4 + 0x18u, 0x00003FEAu);               /* 0x004D88 */
    wr16(m, a4 + 0x70u, 0u);                        /* 0x004D90 */
    wr16(m, a4 + 0x72u, 0u);                        /* 0x004D94 */
    wr16(m, a4 + 0x74u, 0u);                        /* 0x004D98 */
    wr16(m, a4 + 0x76u, 0u);                        /* 0x004D9C */
    wr16(m, a4 + 0x78u, 0u);                        /* 0x004DA0 */
}

/* 0x003F92: mind-setup tail. Advance the A5-0x60D6/-0x60D4 walk counters (the
 * first also yields D2.w = -0x60D6 - -0x60D4 while A4+0x5C is non-negative),
 * install the 0x004D70 sub-states, A0 = the A4+0x34 work area and A6 = 0x3FBE,
 * and store that mind pointer at (A4). Entered by jmp, so its rts returns to
 * our caller: leave A7 for the caller of 0x0A7F48 to pop. */
static void s_003f92(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a4 + 0x5Cu) >= 0) {        /* 0x003F92 tst.w/blt */
        uint16_t w = (uint16_t)(rd16(m, a5 - 0x60D6u) - rd16(m, a5 - 0x60D4u));
        r->d[2] = set_word(r->d[2], w);             /* 0x003F98/0x003F9C */
    } else {
        wr16(m, a5 - 0x60D4u,                      /* 0x003FA2 addq.w #1 */
             (uint16_t)(rd16(m, a5 - 0x60D4u) + 1u));
    }
    wr16(m, a5 - 0x60D6u, (uint16_t)(rd16(m, a5 - 0x60D6u) + 1u)); /* 0x003FA6 */

    push_long(m, r, 0x00003FAEu);                   /* 0x003FAA jsr $4d70.w */
    s_0004d70(m, r);
    r->a[7] += 4u;

    r->a[0] = a4 + 0x34u;                           /* 0x003FAE lea 0x34(a4),a0 */
    wr32(m, a4 + 0x20u, a4 + 0x34u);                /* 0x003FB2 */
    r->a[6] = 0x00003FBEu;                          /* 0x003FB6 lea $3fbe(pc),a6 */
    wr32(m, a4, 0x00003FBEu);                       /* 0x003FBA move.l a6,(a4) */
}

int Ea_0A7F48(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0;

    /* 0x0A7F48 bfset $5e(a4){14:1} ; 0x0A7F4E bfset $5e(a4){11:1} */
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x02u));
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x10u));
    wr16(m, a4 + 0x5Au, 2u);                        /* 0x0A7F54 move.w #2 */

    /* 0x0A7F5A..0x0A7F6C bfclr {1:1} {0:1} {2:1} {12:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x40u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x80u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x20u));
    wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) & ~0x08u));

    wr16(m, a4 + 0x8Cu, 0u);                        /* 0x0A7F72 */
    wr16(m, a4 + 0x90u, 0u);                        /* 0x0A7F76 */
    wr16(m, a4 + 0x94u, 0u);                        /* 0x0A7F7A */

    /* 0x0A7F7E bftst $5e(a4){11:1} ; 0x0A7F84 bne */
    if ((rd8(m, a4 + 0x5Fu) & 0x10u) == 0u) {
        push_long(m, r, 0x0A7F8Cu);                 /* 0x0A7F86 jsr $1338.l */
        Ea_001338(m, r);
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x000Fu)); /* 0x0A7F8C */
        if ((uint16_t)r->d[0] != 0u) {              /* 0x0A7F90 beq */
            uint16_t w = (uint16_t)(rd16(m, a5 - 0x0AD2u) + 1u); /* 0x0A7F92 */
            w = (uint16_t)(w & 0x000Fu);            /* 0x0A7F96 */
            wr16(m, a5 - 0x0AD2u, w);
            if (w != 0u)                            /* 0x0A7F9C bne */
                goto l_a7fa4;
        }
        wr8(m, a4 + 0x5Fu, (uint8_t)(rd8(m, a4 + 0x5Fu) | 0x02u)); /* 0x0A7F9E */
    }

l_a7fa4:
    wr16(m, a4 + 0x56u, 0xFFFFu);                   /* 0x0A7FA4 move.w #$ffff */

    /* 0x0A7FAA bftst $5e(a4){11:1} ; 0x0A7FB0 beq */
    if ((rd8(m, a4 + 0x5Fu) & 0x10u) != 0u) {
        d0 = 0x000A8D8Au;                           /* 0x0A7FB2 */
    } else {
        wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) - 0x10u)); /* 0x0A7FBA */
        d0 = 0x000A8D66u;                           /* 0x0A7FC0 */
        if ((rd8(m, a4 + 0x5Fu) & 0x02u) != 0u)     /* 0x0A7FC6 bftst {14:1} */
            d0 = 0x000A8D78u;                       /* 0x0A7FCE */
    }

    wr32(m, a4 + 0x1Cu, d0);                        /* 0x0A7FD4 move.l d0,$1c(a4) */
    r->d[0] = d0;

    s_003f92(m, r);                                 /* 0x0A7FD8 jmp $3f92.l */

    r->a[7] += 4u;                                  /* 0x003FBC rts */
    return 0;
}
