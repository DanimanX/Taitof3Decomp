/* ROM 0x0013BC: pop the word argument of the $A042 release at 0x0013B8, then
 * release task slot 0x0C through Line-A $A042 (0x0EA2BC -> 0x0E975E):
 *
 *   0013BC  addq.l #$2,a7 ; move.w #$c,-(a7) ; dc.w $a042 ; nop
 *
 * $A042 stops that task slot: with bit 7 of its record (A5-0x7FE4 + 0x0C*0x10)
 * set, the record is deactivated through Line-A $A013 (0x0E96A2, clearing bit
 * 7) and every slot whose owner byte equals the index is released recursively
 * (0x0E9784).
 *
 * Fixed (stack check): Line-A frames use SR 0x2700 and the resume PC past
 * the opcode+nop; deeper 0x0E96A2 chain still under test.
 * Capture: injected call, exit PC 0x0013C6 (after the trap), slot 0x0C forced
 * armed (0x4080DC = 0x80): 6 pairs, post SP = entry SP (the argument word is
 * popped by 0x0013C6, a separate entry) and the post memory shows bit 7 of the
 * slot record cleared (0x80 -> 0x00). */
#include "bb_auto.h"

/* ROM 0x0E9784: for every task slot whose owner byte (slot+1) equals D0's low
 * byte, release it through Line-A 0xA042 (recursively). d1-d2 are saved. */
static int h_0E9784(const f3mem_t *m, f3regs_t *r, uint32_t a0);

/* ROM 0x0E975E: Line-A 0xA042 service (dispatched from 0x0EA2BC): release the
 * task slot A6+0xC when it is armed. */
static int h_0E975E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6], sp0 = r->a[7], sv_d1 = r->d[1];
    uint16_t d0, d1;

    push_long(m, r, sv_d1);                            /* 0x0E975E move.l d1,-(a7) */
    d0 = rd16(m, a6 + 0x0Cu);                          /* 0x0E9760 move.w $c(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d1 = (uint16_t)(d0 << 4);                          /* 0x0E9768-0x0E976A */
    r->a[0] = a5 - 0x7FE4u;                            /* 0x0E9764 lea.l -$7fe4(a5),a0 */
    if ((rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d1) & 0x80u) != 0u) { /* 0x0E976C btst.b #$7 */
        uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;

        push_word(m, r, d0);                           /* 0x0E9774 move.w d0,-(a7) */
        y = r->a[7];
        r->a[7] -= 8u;                                 /* 0x0E9776 dc.w $a013 -> 0x0E96A2 */
        wr16(m, r->a[7] + 0u, 0x2700u); /* SR at the trap as the ROM runs it */
        wr32(m, r->a[7] + 2u, 0x0000E977Au);
        wr16(m, r->a[7] + 6u, 0x0028u);
        push_long(m, r, sv_a6);                        /* 0x0EA2BC link.w a6,#0 */
        frame = r->a[7];
        r->a[6] = frame;
        r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, sv_a0);
        r->a[0] = 0x0000E977Au;                        /* 0x0EA2C4-0x0EA2CC dispatcher: a0 = frame PC */
        r->d[0] = 0x00000013u;                         /* 0x0EA2D0 andi.w #$7f,d0 */
        push_long(m, r, 0x0000EA2DAu);                 /* 0x0EA2D4 jsr 0x0E96A2 */
        if (Bb_0E96A2(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, frame - 8u);                 /* 0x0EA2DC movem.l (a7)+,d0/a0 */
        r->a[0] = rd32(m, frame - 4u);
        r->a[6] = rd32(m, frame);                      /* 0x0EA2E0 unlk a6 ; rte */
        r->a[7] = y + 2u;                              /* 0x0E977A addq.l #$2,a7 */
        push_long(m, r, 0x0000E9780u);                 /* 0x0E977C bsr.w $e9784 */
        if (h_0E9784(m, r, a5 - 0x7FE4u) < 0)
            return -1;
    }
    r->d[1] = sv_d1;                                   /* 0x0E9780 move.l (a7)+,d1 */
    r->a[7] = sp0 + 4u;                                /* 0x0E9782 rts */
    return 0;
}

static int h_0E9784(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint32_t sp0 = r->a[7], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint16_t d0 = (uint16_t)r->d[0], d1 = 0x000Fu;
    uint16_t d2 = 0u;

    r->a[7] = sp0 - 8u;                                /* 0x0E9784 movem.l d1-d2,-(a7) */
    wr32(m, r->a[7], sv_d1);
    wr32(m, r->a[7] + 4u, sv_d2);
    for (;;) {
        if (rd8(m, a0 + 1u) == (uint8_t)d0) {          /* 0x0E978C cmp.b $1(a0),d0 */
            uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;

            push_word(m, r, d2);                       /* 0x0E9792 move.w d2,-(a7) */
            y = r->a[7];
            r->a[7] -= 8u;                             /* 0x0E9794 dc.w $a042 -> 0x0E975E */
            wr16(m, r->a[7] + 0u, 0x2700u); /* SR at the trap as the ROM runs it */
            wr32(m, r->a[7] + 2u, 0x0000E9798u);
            wr16(m, r->a[7] + 6u, 0x0028u);
            push_long(m, r, sv_a6);
            frame = r->a[7];
            r->a[6] = frame;
            r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, sv_a0);
            r->a[0] = 0x0000E9798u;                    /* 0x0EA2C4-0x0EA2CC dispatcher: a0 = frame PC */
            r->d[0] = 0x00000042u;                     /* 0x0EA2D0 andi.w #$7f,d0 */
            push_long(m, r, 0x0000EA2DAu);             /* 0x0EA2D4 jsr 0x0E975E */
            if (h_0E975E(m, r) < 0)
                return -1;
            r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
            r->a[0] = rd32(m, frame - 4u);
            r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
            r->a[7] = y + 2u;                          /* 0x0E9798 addq.l #$2,a7 */
        }
        d2 = (uint16_t)((d2 & 0xFF00u) | ((d2 + 1u) & 0xFFu)); /* 0x0E979A addq.b #$1,d2 */
        a0 += 0x10u;                                   /* 0x0E979C adda.w #$10,a0 */
        d1 = (uint16_t)(d1 - 1u);                      /* 0x0E97A0 dbra d1,$e978c */
        if (d1 == 0xFFFFu)
            break;
    }
    r->d[1] = sv_d1;                                   /* 0x0E97A4 movem.l (a7)+,d1-d2 */
    r->d[2] = sv_d2;
    r->a[7] = sp0 + 4u;                                /* 0x0E97A8 rts */
    return 0;
}

/* 0x0EA2BC dispatcher for Line-A $A042 (the word argument is already on the
 * stack); the handler's A6+0xC is that word. */
static int trap_a042(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y = r->a[7], frame;

    r->a[7] -= 8u;                                     /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u); /* SR at the trap as the ROM runs it */
    wr32(m, r->a[7] + 2u, ret_pc + 2u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = ret_pc + 2u;                             /* 0x0EA2C4-0x0EA2CC dispatcher: a0 = frame PC */
    r->d[0] = 0x00000042u;                             /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);                     /* 0x0EA2D4 jsr 0x0E975E */
    if (h_0E975E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                     /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                          /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = y;                                       /* back at the pushed argument */
    return 0;
}

int Bb_0013BC(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                             /* 0x0013BC addq.l #$2,a7 */
    push_word(m, r, 0x000Cu);                  /* 0x0013BE move.w #$c,-(a7) */
    if (trap_a042(m, r, 0x000013C4u) < 0)      /* 0x0013C2 dc.w $a042 */
        return -1;
    /* 0x0013C4 nop: end of the captured fragment; 0x0013C6 (a separate entry)
     * pops the argument word. */
    return 0;
}
