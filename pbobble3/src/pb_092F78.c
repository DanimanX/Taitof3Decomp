/* ROM 0x092F78: decrement countdown at (A4) while non-zero (jumping to 092F6C), then initialize sprite/particle position, velocity, and duration in (A4) and advance state to 092FD8. */
#include "pb_auto.h"

/* ROM 0x000F1E: advance LCG PRNG seed at A5-0x250A (seed = seed * 7 + 5) and return swapped long in D0. */
static int sub_000F1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x250Au;
    uint32_t d0 = rd32(m, addr);                     /* 0x000F1E move.l -$250a(a5), d0 */

    d0 = (uint32_t)((int32_t)d0 * 7);               /* 0x000F22 muls.l #$7, d0 */
    d0 += 5u;                                       /* 0x000F2A addq.l #$5, d0 */
    wr32(m, addr, d0);                              /* 0x000F2C move.l d0, -$250a(a5) */
    r->d[0] = (d0 << 16) | (d0 >> 16);              /* 0x000F30 swap d0 */
    r->a[7] += 4u;                                  /* 0x000F32 rts */
    return 0;
}

int Pb_092F78(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w, d2w, d3w;

    r->d[0] = rd32(m, a4);                          /* 0x092F78 movem.l (a4), d0 */
    d0w = (uint16_t)((uint16_t)r->d[0] - 1u);       /* 0x092F7C dbra d0, $92f6c */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0xFFFFu) {
        r->pc = 0x00092F6Cu;
        return 0;
    }

    r->d[0] = 0xFFF00000u;                          /* 0x092F80 move.l #$fff00000, d0 */
    r->d[1] = 0x00D00000u;                          /* 0x092F86 move.l #$d00000, d1 */
    r->d[4] = 0u;                                   /* 0x092F8C moveq #$0, d4 */
    push_long(m, r, r->d[0]);                       /* 0x092F8E movem.l d0, -(a7) */
    push_long(m, r, 0x00092F98u);                   /* 0x092F92 jsr $f1e.l */
    sub_000F1E(m, r);

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((uint8_t)r->d[0] & 0xC0u); /* 0x092F98 andi.b #$c0, d0 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | (uint8_t)r->d[0];           /* 0x092F9C move.b d0, d2 */
    d2w = (uint16_t)(int16_t)(int8_t)r->d[2];       /* 0x092F9E ext.w d2 */
    d2w = (uint16_t)(d2w + d2w);                    /* 0x092FA0 add.w d2, d2 */
    d2w = (uint16_t)(d2w + d2w);                    /* 0x092FA2 add.w d2, d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d3w = d2w;                                      /* 0x092FA4 move.w d2, d3 */
    d3w = (uint16_t)(d3w - 0x0100u);                /* 0x092FA6 subi.w #$100, d3 */
    r->a[0] = 0x0000A65Cu;                          /* 0x092FAA lea.l $a65c.l, a0 */
    r->d[3] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d3w); /* 0x092FB0 move.l (a0, d3.w), d3 */
    r->d[2] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2w); /* 0x092FB4 move.l (a0, d2.w), d2 */

    push_long(m, r, 0x00092FBEu);                   /* 0x092FB8 jsr $f1e.l */
    sub_000F1E(m, r);

    d0w = (uint16_t)r->d[0] & 0x007Fu;              /* 0x092FBE andi.w #$7f, d0 */
    d0w = (uint16_t)(d0w + 0x001Eu);                /* 0x092FC2 addi.w #$1e, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[7] = set_word(r->d[7], d0w);               /* 0x092FC6 move.w d0, d7 */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x092FC8 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a4 + 0u, r->d[0]);                      /* 0x092FCC movem.l d0-d4/d7, (a4) */
    wr32(m, a4 + 4u, r->d[1]);
    wr32(m, a4 + 8u, r->d[2]);
    wr32(m, a4 + 12u, r->d[3]);
    wr32(m, a4 + 16u, r->d[4]);
    wr32(m, a4 + 20u, r->d[7]);

    wr32(m, r->a[6], 0x00092FD8u);                  /* 0x092FD0 move.l #$92fd8, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x092FD6 rts */
    r->a[7] += 4u;
    return 0;
}
