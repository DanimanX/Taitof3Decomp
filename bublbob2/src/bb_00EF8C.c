/* ROM 0x00EF8C: Line-A 0xA013 resume point of the 0x00EF84 pair — pop the
 * word that carried task 5, deactivate task slot 6 through 0x0EA2BC ->
 * 0x0E96A2, drop that argument and return:
 *
 *   00EF8C  addq.l #$2,a7
 *   00EF8E  move.w #$6,-(a7) ; dc.w $a013 ; nop ; addq.l #$2,a7
 *   00EF98  rts
 *
 * The capture (F3_INJECT_ABORT, exit 0x00EF98) takes its post state at the
 * rts, so the draft stops with the SP the ROM has there (entry + 2) and does
 * not model the rts pop.
 * Fixed (stack check): Line-A frame uses SR 0x2700 and the resume PC (retpc+2), and the dispatcher A0 is the frame PC; the remaining bytes are in 0x0E96A2's frame. */
#include "bb_auto.h"

/* One Line-A trap through the 0x0EA2BC dispatcher: the caller's argument word
 * sits at A6+0xC, the dispatcher keeps D0/A0 in the frame so the handler's D0
 * reaches the caller, and the rte resumes after the trap's extension word. */
static int h_trap(const f3mem_t *m, f3regs_t *r, uint8_t code, uint32_t retpc)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y = r->a[7], frame;

    r->a[7] -= 8u;                                 /* exception frame (SR, PC, SR) */
    wr16(m, r->a[7] + 0u, 0x2700u);   /* SR at the trap as the ROM runs it */
    wr32(m, r->a[7] + 2u, retpc + 2u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                        /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = retpc + 2u;                          /* dispatcher a0 = frame PC */
    r->d[0] = code;                                /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);                 /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    switch (code) {
    case 0x13u:                                    /* 0x0EA330 -> 0x0E96A2 */
        if (Bb_0E96A2(m, r) < 0)
            return -1;
        break;
    default:
        return -1;
    }
    r->d[0] = rd32(m, frame - 8u);                 /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                      /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;
    return 0;
}

int Bb_00EF8C(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x00EF8C addq.l #$2,a7 */
    push_word(m, r, 6u);                       /* 0x00EF8E move.w #$6,-(a7) */
    if (h_trap(m, r, 0x13u, 0x0000EF94u) < 0)  /* 0x00EF92 dc.w $a013 ; 0x00EF94 nop */
        return -1;
    r->a[7] += 2u;                             /* 0x00EF96 addq.l #$2,a7 */
    return 0;                                  /* 0x00EF98 rts (captured exit) */
}
