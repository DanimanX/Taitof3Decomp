/* ROM 0x0EAA8A: sound-volume HUD tick. A pending flush byte A5-0x7E80 is
 * cleared through 0xF4580; the mode bits 0-1 of A5-0x7918 select the service:
 * 3 only flushes, otherwise the "SOUND CODE" line is printed (Line-A 0xA00D
 * cursor + 0xA00E formatted print, through 0xEAB76), and either the debug
 * flags byte A5-0x791A (bit 4 or bit 7 set) sends the current volume
 * A5-0x7E82 to 0xF42E6, or the volume is nudged by the table at 0x0EAAFE
 * indexed by bits 2-3 of A5-0x7918 and clamped to 1..0xD0. */
/* Fixed stack: Line-A frames stack the trap SR (0x2700 | CCR), set A0 =
 * opcode PC + 4 and advance the stacked PC; 0x0EE478 is inlined with its real
 * link/movem frame and bsr return 0x0EE498 so the full 0x0EE4A4 printf chain
 * (0x0EE596/0x0EE760/0x0EE764) lands on the stack. */
#include "bb_auto.h"

/* Line-A dispatcher 0x0EA2BC (index = low 7 bits of the dc.w $A0xx): build the
 * exception frame with the caller's arguments above it, save D0/A0 in the
 * frame at A6-8/A6-4, set A0 = stacked PC + 4, run the handler, advance the
 * stacked PC to opcode + 4 and reload D0/A0 after the rte. */
static int sLineA(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  uint16_t sr, int (*handler)(const f3mem_t *, f3regs_t *))
{
    uint32_t frame;

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);                        /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                   /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = opc_pc + 4u;                           /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                    /* 0x0EA2D4 jsr handler */
    if (handler(m, r) < 0)
        return -1;
    wr32(m, frame + 6u, opc_pc + 4u);                /* 0x0EA2CC stacked PC */
    r->d[0] = rd32(m, frame - 8u);                   /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                        /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0EC888: Z flag clear when bit 4 or bit 7 of A5-0x791A is set. D0/D1
 * are saved and restored; returns the flag as a plain int. */
static int s_0EC888(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint8_t b = rd8(m, r->a[5] - 0x791Au);
    uint8_t f0 = (b & 0x10u) != 0u ? 0xFFu : 0u;    /* 0x0EC88C sne.b d0 */
    uint8_t f1 = (b & 0x80u) != 0u ? 0xFFu : 0u;    /* 0x0EC894 sne.b d1 */
    int nz = (uint8_t)(f0 | f1) != 0u;               /* 0x0EC89C or.b ; 0x0EC89E tst.b */

    wr32(m, sp - 8u, r->d[0]);                       /* 0x0EC888 movem.l d0-d1,-(a7) */
    wr32(m, sp - 4u, r->d[1]);
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | f0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | f1;
    r->d[0] = rd32(m, sp - 8u);                      /* 0x0EC8A0 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                               /* 0x0EC8A4 rts */
    return nz;
}

/* ROM 0x0EE478: Line-A 0xA00E handler (local copy: the src copy pushes bsr
 * return 0x0EE494 instead of 0x0EE498).  link.w a6,#-0x10 reserves 16 local
 * bytes, movem.l d0-d2/d6-d7/a0-a4 saves 40, then bsr 0x0EE4A4 (return
 * 0x0EE498) runs the full printf (Bb_0EE4A4 is BIT-EXACT). */
static int h_a00e(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a6, a4;

    push_long(m, r, r->a[6]);                   /* 0x0EE478 link.w a6,#-$10 */
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 0x10u;                           /* the link displacement */
    r->a[7] -= 40u;                             /* 0x0EE47C movem.l d0-d2/d6-d7/a0-a4,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[6]);
    wr32(m, r->a[7] + 16u, r->d[7]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[3]);
    wr32(m, r->a[7] + 36u, r->a[4]);
    a4 = rd32(m, a6);                           /* 0x0EE480 movea.l (a6),a4 */
    r->a[0] = rd32(m, a4 + 0x0Cu);              /* 0x0EE482 movea.l $c(a4),a0 */
    r->a[1] = a4 + 0x10u;                       /* 0x0EE486 lea $10(a4),a1 */
    r->a[2] = rd32(m, a5 - 0x78A8u);            /* 0x0EE48A movea.l -$78a8(a5),a2 */
    wr8(m, a6 - 4u, 2u);                        /* 0x0EE48E move.b #$2,-$4(a6) */
    push_long(m, r, 0x000EE498u);               /* 0x0EE494 bsr.w $ee4a4 */
    if (Bb_0EE4A4(m, r) < 0)
        return -1;
    wr32(m, a5 - 0x78A8u, r->a[2]);             /* 0x0EE498 move.l a2,-$78a8(a5) */
    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0EE49C movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[6] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] += 40u;
    r->a[6] = rd32(m, r->a[7]);                 /* 0x0EE4A0 unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0EE4A2 rts */
    return 0;
}

/* ROM 0x0EAB9A: sound-code detail line. Not reached in the capture (ROM
 * 0x324 is zero, so it returns at once): 0x0EAB9A (no capture reaches it yet). */
static int s_0EAB9A(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 4u;                                   /* 0x0EABDE rts */
    return rd32(m, 0x00000324u) == 0u ? 0 : -1;      /* 0x0EAB9A tst.l $324.w */
}

/* ROM 0x0EAB76: print "SOUND CODE : %.2x" for the record count A5-0x7E82:
 * Line-A 0xA00D (0x0EE83C cursor) with the position of the two records A6+8
 * and A6-0xA from 0x0EC830, Line-A 0xA00E (0x0EE478) with the count, then the
 * 0x0EAB9A detail line. */
static int s_0EAB76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0000EAB7Au);                   /* 0x0EAB76 bsr.w $ec830 */
    Bb_0EC830(m, r);
    push_word(m, r, (uint16_t)r->d[0]);              /* 0x0EAB7A move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);              /* 0x0EAB7C move.w d1,-(a7) */
    if (sLineA(m, r, 0x0000EAB7Eu, 0xA00Du,
               (uint16_t)(0x2700u | (r->sr & 0x10u)
                          | (((r->d[1] & 0xFFFFu) == 0u) ? 0x04u : 0u)
                          | (((r->d[1] & 0x8000u) != 0u) ? 0x08u : 0u)),
               Bb_0EE83C) < 0)                       /* 0x0EAB7E dc.w $a00d */
        return -1;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7E82u); /* 0x0EAB82 */
    push_long(m, r, r->d[0]);                        /* 0x0EAB86 move.l d0,-(a7) */
    push_long(m, r, 0x000EAE3Cu);                    /* 0x0EAB88 pea.l $eae3c(pc) */
    if (sLineA(m, r, 0x0000EAB8Cu, 0xA00Eu,
               (uint16_t)(0x2700u | (r->sr & 0x10u)
                          | ((r->d[0] == 0u) ? 0x04u : 0u)
                          | ((r->d[0] & 0x80000000u) ? 0x08u : 0u)),
               h_a00e) < 0)                          /* 0x0EAB8C dc.w $a00e */
        return -1;
    r->a[7] += 0x0Cu;                                /* 0x0EAB90 adda.w #$c,a7 */
    push_long(m, r, 0x0000EAB98u);                   /* 0x0EAB94 bsr.w $eab9a */
    if (s_0EAB9A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                   /* 0x0EAB98 rts */
    return 0;
}

int Bb_0EAA8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1;

    if (rd8(m, a5 - 0x7E80u) != 0u) {                /* 0x0EAA8A tst.b ; beq */
        push_long(m, r, 0x0000EAA96u);               /* 0x0EAA90 jsr $f4580.l */
        if (Bb_0F4580(m, r) < 0)
            return -1;
        wr8(m, a5 - 0x7E80u, 0u);                    /* 0x0EAA96 clr.b */
    }
    if ((rd8(m, a5 - 0x7918u) & 3u) == 3u) {          /* 0x0EAA9A-0x0EAAA6 */
        push_long(m, r, 0x0000EAAFCu);               /* 0x0EAAF6 jsr $f4580.l */
        if (Bb_0F4580(m, r) < 0)
            return -1;
        r->a[7] += 4u;                               /* 0x0EAAFC rts */
        return 0;
    }
    r->d[0] = 1u;                                    /* 0x0EAAA8 moveq #$1,d0 */
    push_long(m, r, 0x0000EAAAEu);                   /* 0x0EAAAA bsr.w $eab76 */
    if (s_0EAB76(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000EAAB2u);                   /* 0x0EAAAE bsr.w $ec888 */
    if (s_0EC888(m, r)) {                            /* 0x0EAAB2 bne $eaae2 */
        push_long(m, r, 0x0000EAAE8u);               /* 0x0EAAE2 jsr $f4580.l */
        if (Bb_0F4580(m, r) < 0)
            return -1;
        push_word(m, r, rd16(m, a5 - 0x7E82u));      /* 0x0EAAE8 move.w -$7e82(a5),-(a7) */
        push_long(m, r, 0x0000EAAF2u);               /* 0x0EAAEC jsr $f42e6.l */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                               /* 0x0EAAF2 addq.l #$2,a7 */
        r->a[7] += 4u;                               /* 0x0EAAF4 rts */
        return 0;
    }
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7918u); /* 0x0EAAB4 move.b */
    {
        uint8_t b = (uint8_t)(r->d[0] & 0xFFu);      /* 0x0EAAB8 lsr.b #$2,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(b >> 2);
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFu) & 3u); /* 0x0EAABA andi.w #$3 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, 0x000EAAFEu + (r->d[0] & 0xFFu)); /* 0x0EAABE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(int16_t)(int8_t)(uint8_t)(r->d[0] & 0xFFu); /* 0x0EAAC2 ext.w d0 */
    d1 = rd16(m, a5 - 0x7E82u);                      /* 0x0EAAC4 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    d1 = (uint16_t)(d1 + (uint16_t)r->d[0]);         /* 0x0EAAC8 add.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if ((int16_t)d1 < 1) {                           /* 0x0EAACA-0x0EAAD0 cmpi.w #1 ; bge */
        d1 = 1u;
        r->d[1] = 1u;                                /* 0x0EAAD0 moveq #$1,d1 (whole long) */
    }
    if ((int16_t)d1 > 0xD0) {                        /* 0x0EAAD2-0x0EAAD8 cmpi.w #$d0 ; ble */
        d1 = 0x00D0u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    }
    wr16(m, a5 - 0x7E82u, d1);                       /* 0x0EAADC move.w d1,-$7e82(a5) */
    r->a[7] += 4u;                                   /* 0x0EAAE0 rts */
    return 0;
}
