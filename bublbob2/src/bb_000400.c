/* ROM 0x000400: boot/attract-task step: queue the four "LineFx" row blits of
 * Fixed (stack pass 2): Line-A 0xA002 frame: SR 0x2700 and resume PC after the opcode word + nop.
 * Bb_000464, then run the Line-A 0xA002 system service (dispatcher 0x0EA2BC,
 * handler 0x0EEA46 = clear the 8 KiB character map at 0x61C000) and continue at
 * 0x000408. The capture's post state is taken at 0x000408, so the service's
 * effect on text RAM is part of the pair. 0x000408 onwards (jsr $edd60.l,
 * 0x000656, 0x0004F6 ...) is not covered. */
#include "bb_auto.h"

/* Line-A 0xA002 (0x0EA2BC -> 0x0EEA46): the 68020 raises a Line-A frame (SR,
 * return PC, format word) and 0x0EA2BC links A6 on it, saves D0/A0, reads the
 * opcode word at the return PC (& 0x7F selects the handler at 0x0EA2E4), calls
 * it, then reloads D0/A0 and rtes to the word after the opcode. */
static int h_a002(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;

    y = r->a[7];
    r->a[7] -= 8u;                             /* dc.w $a002 (0x0EA2BC) */
    wr16(m, r->a[7] + 0u, 0x2700u);            /* Line-A frame SR: supervisor, IPL 7 (as the ROM runs it) */
    wr32(m, r->a[7] + 2u, ret_pc + 4u);        /* resume PC after the opcode word + nop */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000002u;                     /* 0x0EA2D0 andi.w #$7f (the $A002 word) */
    push_long(m, r, 0x0000EA2DAu);             /* 0x0EA2D4 jsr 0x0EEA46 */
    if (Bb_0EEA46(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;                               /* the rte pops the Line-A frame */
    return 0;
}

int Bb_000400(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00000404u);              /* 0x000400 bsr.w $464 */
    if (Bb_000464(m, r) < 0)
        return -1;
    if (h_a002(m, r, 0x00000404u) < 0)         /* 0x000404 dc.w $a002 */
        return -1;
    /* 0x000406 nop ; the rte resumes at 0x000408, the capture's post state. */
    return 0;
}
