/* ROM 0x08363C: map frame index D5 via 0x08363E and queue two sprite parts via 0x029B76. */
#include "gl_auto.h"

int Gl_08363C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    int16_t index = (int16_t)(uint16_t)r->d[5];
    uint16_t frame;
    uint32_t sp;

    r->d[5] = set_word(r->d[5], rd16(m, (uint32_t)(0x0008363Eu + (int32_t)index * 2))); /* 0x08363C bra.b $835d2 ; 0x0835D2 move.w $8363e(pc,d5.w*2),d5 */
    /* 0x0835D6 nop */
    r->a[0] = 0x000C0BB4u;                              /* 0x0835D8 lea.l $c0bb4.l,a0 */

    /* 0x0835DE movem.l d0-d2,-(a7) */
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000835E8u);                       /* 0x0835E2 jsr $29b76.l */
    if (Gl_029B76(m, r) < 0)
        return -1;

    /* 0x0835E8 movem.l (a7)+,d0-d2 */
    sp = r->a[7];
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;

    frame = (uint16_t)(rd16(m, a3 + 2u) + 1u);          /* 0x0835EC addq.w #$1,$2(a3) */
    wr16(m, a3 + 2u, frame);
    if (frame >= 10u) {                                 /* 0x0835F0 cmpi.w #$a,$2(a3) ; 0x0835F6 bcs.b $835fc */
        frame = 0u;
        wr16(m, a3 + 2u, frame);                        /* 0x0835F8 clr.w $2(a3) */
    }

    r->d[3] = set_word(r->d[3], 0x0030u);               /* 0x0835FC move.w #$30,d3 */
    r->d[5] = set_word(r->d[5], (uint16_t)(frame >> 1)); /* 0x083600 move.w $2(a3),d5 ; 0x083604 lsr.w #$1,d5 */
    r->a[0] = 0x000C0BF6u;                              /* 0x083606 lea.l $c0bf6.l,a0 */
    return Gl_029B76(m, r);                             /* 0x08360C jmp $29b76.l */
}
