/* ROM 0x059514: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x002E32 jumps mid-routine inside Pb_002E0E skipping link/movem and corrupting stack at 0x002E54 unlk a6): compute palette enqueue offsets and call 0x002E32. */
#include "pb_auto.h"

int Pb_059514(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint32_t a0 = r->a[0];

    r->a[7] = save_sp;                              /* 0x059514 movem.l d0-d3/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);

    d2w = (uint16_t)(d2w << 6);                     /* 0x059518 lsl.w #$6, d2 */
    d3w = (uint16_t)(d3w << 2);                     /* 0x05951A lsl.w #$2, d3 */
    d2w = (uint16_t)(d2w + d3w);                    /* 0x05951C add.w d3, d2 */
    d2w &= 0xFFFFu;                                 /* 0x05951E andi.w #$ffff, d2 */
    d0w = (uint16_t)(d0w << 2);                     /* 0x059522 lsl.w #$2, d0 */
    a0 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x059524 adda.w d0, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a0;

    push_word(m, r, d1w);                           /* 0x059526 move.w d1, -(a7) */
    push_word(m, r, 0u);                            /* 0x059528 clr.w -(a7) */
    push_long(m, r, r->d[2]);                       /* 0x05952A move.l d2, -(a7) */
    push_long(m, r, a0);                            /* 0x05952C move.l a0, -(a7) */
    push_long(m, r, 0x00059534u);                   /* 0x05952E jsr $2e32.l (mid-routine of Pb_002E0E, skips link/movem) */
    r->pc = 0x00002E32u;
    return 0;

    r->a[7] += 12u;                                 /* 0x059534 lea.l $c(a7), a7 */
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x059538 movem.l (a7)+, d0-d3/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x05953C rts */
    return 0;
}
