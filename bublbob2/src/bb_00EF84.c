/* ROM 0x00EF84: deactivate task slots 5 and 6 (Line-A $A013 twice), then
 * return:
 *
 *   00EF84  move.w #$5,-(a7) ; dc.w $a013 ; nop ; addq.l #$2,a7
 *   00EF8E  move.w #$6,-(a7) ; dc.w $a013 ; nop ; addq.l #$2,a7
 *   00EF98  rts
 *
 * 0x00EF8C / 0x00EF96 are the trap handlers' resume points (addq after the
 * pushed argument); they are entries in functions.tsv but not separate code. */
#include "bb_auto.h"

/* One Line-A trap through the 0x0EA2BC dispatcher: the caller's argument word
 * sits at A6+0xC, the dispatcher keeps D0/A0 in the frame so the handler's D0
 * reaches the caller, and the rte resumes after the trap's extension word. */
static int h_trap(const f3mem_t *m, f3regs_t *r, uint8_t code, uint32_t retpc)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y = r->a[7], frame;
    uint16_t sr_trap = (uint16_t)(r->sr & 0xFF10u); /* move.w #5/6,-(a7) keeps X, clears N/Z/V/C */

    r->a[7] -= 8u;                                 /* exception frame (SR, PC, SR) */
    wr16(m, r->a[7] + 0u, sr_trap);
    wr32(m, r->a[7] + 2u, retpc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                        /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = retpc;                               /* 0x0EA2C4-CA */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | code;      /* 0x0EA2C8/D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);                 /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    switch (code) {
    case 0x13u:
        if (Bb_0E96A2(m, r) < 0)
            return -1;
        break;
    case 0x15u:
        if (Bb_0E96CE(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->d[0] = rd32(m, frame - 8u);                 /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                      /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->sr = sr_trap;
    r->a[7] = y;
    return 0;
}

int Bb_00EF84(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 5u);                           /* 0x00EF84 move.w #$5,-(a7) */
    if (h_trap(m, r, 0x13u, 0x0000EF8Cu) < 0)      /* 0x00EF88 dc.w $a013 */
        return -1;
    r->a[7] += 2u;                                 /* 0x00EF8C addq.l #$2,a7 */
    push_word(m, r, 6u);                           /* 0x00EF8E move.w #$6,-(a7) */
    if (h_trap(m, r, 0x13u, 0x0000EF96u) < 0)      /* 0x00EF92 dc.w $a013 */
        return -1;
    r->a[7] += 2u;                                 /* 0x00EF96 addq.l #$2,a7 */
    r->a[7] += 4u;                                 /* 0x00EF98 rts */
    return 0;
}
