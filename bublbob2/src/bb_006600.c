/* ROM 0x006600: seed a spawned effect/particle (object A6): clear +0x12,
 * draw two xorshift values 0x00657A into +0x14 (x velocity, *0x400) and
 * +0x18 (y velocity, *0x200), then set +0x1C.
 *
 *   006600  ori.b #$7C,d4 ; ori.b #$0E,d0   (leftovers of the shared entry)
 *   006608  move.w #0,$12(a6)
 *   00660E  bsr.w 0x00657A ; d0.w = high word of the state ; muls.w #$400,d0
 *   00661A  move.l d0,$14(a6)
 *   00661E  bsr.w 0x00657A ; d0.w = high word of the state ; muls.w #$200,d0
 *   00662A  move.l d0,$18(a6) ; move.l #$08000000,$1C(a6) ; rts
 * Fixed: 0x00657A is a bsr callee: its return-address push and movem.l d0-d2 frame are written. */
#include "bb_auto.h"

/* ROM 0x00657A: 32-bit xorshift on A5-0xAFA (seeded with 9 when zero):
 * s ^= s<<17 ; s ^= s>>15.  Every register is saved and restored. */
static void prng_00657A(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a5 = r->a[5], sp, s;

    push_long(m, r, ret);                       /* 0x00660E/0x00661E bsr.w 0x00657A */
    sp = r->a[7] - 12u;                         /* 0x00657A movem.l d0-d2,-(a7) */
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    s = rd32(m, a5 - 0x0AFAu);                  /* 0x00657E */
    if (s == 0u)                                /* 0x006582 bne */
        s = 9u;                                 /* 0x006584 moveq #9,d0 */
    s ^= s << 17;                               /* 0x006586 lsl.l d2,d1 */
    s ^= s >> 15;                               /* 0x006592 lsr.l d2,d1 ; eor.l */
    wr32(m, a5 - 0x0AFAu, s);                   /* 0x006596 */
    r->d[0] = rd32(m, sp + 0u);                 /* 0x00659A movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[7] = sp + 16u;                         /* 0x00659E rts */
}

int Bb_006600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t prod;

    r->d[4] = (r->d[4] & 0xFFFFFF00u) | ((r->d[4] | 0x7Cu) & 0xFFu); /* 0x006600 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | ((r->d[0] | 0x0Eu) & 0xFFu); /* 0x006604 */
    wr16(m, a6 + 0x12u, 0u);                    /* 0x006608 */

    prng_00657A(m, r, 0x00006612u);             /* 0x00660E bsr.w 0x00657A */
    prod = (uint32_t)((int32_t)(int16_t)rd16(m, a5 - 0x0AFAu) * 0x400); /* 0x006612-0x006616 */
    r->d[0] = prod;                             /* 0x006616 muls.w #$400,d0 */
    wr32(m, a6 + 0x14u, prod);                  /* 0x00661A */

    prng_00657A(m, r, 0x00006622u);             /* 0x00661E bsr.w 0x00657A */
    prod = (uint32_t)((int32_t)(int16_t)rd16(m, a5 - 0x0AFAu) * 0x200); /* 0x006622-0x006626 */
    r->d[0] = prod;                             /* 0x006626 muls.w #$200,d0 */
    wr32(m, a6 + 0x18u, prod);                  /* 0x00662A */

    wr32(m, a6 + 0x1Cu, 0x08000000u);           /* 0x00662E */
    r->a[7] += 4u;                              /* 0x006636 rts */
    return 0;
}
