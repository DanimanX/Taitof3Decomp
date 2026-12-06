/* ROM 0x0EA81C: refresh the level of sound channel D7 = 8 from the sound
 * "volume" selector, redraw that level on the debug text line, and re-queue the
 * selected sound's channel levels when it is still waiting for its command.
 *
 *   0EA81C  moveq #8,D7 ; bra.w 0EA822
 *   0EA822  D0.b = byte (A5-0x7918) ; lsr.b #2 ; andi.w #$3        (0..3)
 *   0EA82C  D0.b = (s8)byte [0EA98C + D0.w]  (table 00 FF 01 00) ; ext.w
 *   0EA834  D6 = word (A5-0x7E80, D7.w*2 = A5-0x7E80+0x10 = 0x400190)
 *   0EA83A  D6 += D0 ; if D6 < 0 -> 0 ; if D6 > 0x7F -> 0x7F ; store back
 *   0EA850  bsr.w 0EA8AE   ; Line-A $A00D/$A00E text cursor, see h_0EA8AE
 *   0EA854  bsr.w 0EC888   ; Z clear unless bit 4 AND bit 7 of A5-0x791A set
 *   0EA858  beq.b 0EA870
 *   0EA85A  D0 = word (A5-0x7E82) ; A0 = ((long *)(A5-0x7348))[D0.w]
 *   0EA866  if (s8)(A0) < 2 -> bsr.w 0EA872
 *   0EA870  rts
 *
 * The two d16(A5,D7.w*2) operands are assembled as 0x8180 but a d16 index
 * displacement is SIGNED, so they address A5-0x7E80+2*D7 (the eight channel
 * levels at 0x400182..0x400190), not A5+0x8180.
 *
 * Fixed (full-register check): the pushed return address of the 0x0EA8AE and
 * 0x0EC888 calls is popped in the caller (SP was ending 4 low).
 * Fixed stack: model the 0x0EA2BC Line-A dispatcher frame (SR 0x2700, return
 * PC, vector 0x0028, link A6, d0/a0 save, jsr 0x0EA2DA) plus 0x0EE83C's
 * move.l d1,-(a7)/bsr 0x0EE84E and 0x0EE478's link #-0x10, 10-register movem
 * and bsr 0x0EE498 frames. */
#include "bb_auto.h"

/* ROM 0x0EC830: D0.w = word[P1+8] + word[P2+8], D1.w = word[P1+0xA] +
 * word[P2+0xA], where P1 = long[A6+8] and P2 = long[A6-0xA] (a moving object
 * and the object it is measured against).  Only D0.w/D1.w change. */
static void h_0EC830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint16_t d0, d1;

    push_long(m, r, r->a[0]);                   /* 0x0EC830 move.l a0,-(a7) */
    a0 = rd32(m, r->a[6] + 0x8u);               /* 0x0EC832 movea.l $8(a6),a0 */
    d0 = rd16(m, a0 + 0x8u);                    /* 0x0EC836 move.w $8(a0),d0 */
    d1 = rd16(m, a0 + 0xAu);                    /* 0x0EC83A move.w $a(a0),d1 */
    a0 = rd32(m, r->a[6] - 0xAu);               /* 0x0EC83E movea.l -$a(a6),a0 */
    d0 = (uint16_t)(d0 + rd16(m, a0 + 0x8u));   /* 0x0EC842 add.w $8(a0),d0 */
    d1 = (uint16_t)(d1 + rd16(m, a0 + 0xAu));   /* 0x0EC846 add.w $a(a0),d1 */
    r->a[0] = rd32(m, r->a[7]);                 /* 0x0EC84A movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                              /* 0x0EC84C rts */
}

/* ROM 0x0EE83C: Line-A 0xA00D handler.  It reads back the two words the caller
 * pushed below the trap frame -- $C(A6) = the last one (D1.w) and $E(A6) = the
 * one before it (D0.w) -- and 0x0EE84E turns them into the text cursor at
 * A5-0x78A8:
 *
 *   0EE83C  move.l D1,-(A7) ; 0EE83E D1.w = $C(A6) ; 0EE842 D0.w = $E(A6)
 *   0EE846  bsr 0EE84E (0EE84E lea.l $61C000,A0 ; andi #$3F,D1/D0 ;
 *                      lea (A0,D0.w*2),A0 ; lsl.w #7,D1 ; adda.w D1,A0 ;
 *                      move.l A0,-$78A8(A5) ; rts)
 *   0EE84A  move.l (A7)+,D1 ; rts
 *
 * D0/D1/A0 are restored (the dispatcher at 0x0EA2BC also saves D0/A0), so only
 * the pointer at A5-0x78A8 is visible. */
static void h_a00d(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    const uint32_t a5 = r->a[5];
    uint32_t d1, d0, a0;

    push_long(m, r, r->d[1]);                   /* 0x0EE83C move.l d1,-(a7) */
    d1 = rd16(m, frame + 0x0Cu);                /* 0x0EE83E move.w $c(a6),d1 */
    d0 = rd16(m, frame + 0x0Eu);                /* 0x0EE842 move.w $e(a6),d0 */
    push_long(m, r, 0x000EE84Au);               /* 0x0EE846 bsr.w $ee84e */
    d1 &= 0x3Fu;                                /* 0x0EE854 andi.w #$3f,d1 */
    d0 &= 0x3Fu;                                /* 0x0EE858 andi.w #$3f,d0 */
    a0 = 0x0061C000u + d0 * 2u;                 /* 0x0EE84E lea.l $61c000.l,a0 */
    d1 = (d1 << 7) & 0xFFFFu;                   /* 0x0EE860 lsl.w #$7,d1 */
    a0 = (a0 + (uint32_t)(int32_t)(int16_t)d1) & 0xFFFFFFu; /* 0x0EE862 adda.w d1,a0 */
    wr32(m, a5 - 0x78A8u, a0);                  /* 0x0EE864 move.l a0,-$78a8(a5) */
    r->a[7] += 4u;                              /* 0x0EE84A move.l (a7)+,d1 ; 0x0EE868 rts */
    r->a[7] += 4u;                              /* 0x0EE84C rts */
}

/* ROM 0x0EE478: Line-A 0xA00E handler -- a tiny printf into the text cursor at
 * A5-0x78A8.  Full frame: link.w a6,#-0x10 (locals at a6-0x10..a6-1),
 * movem.l d0-d2/d6-d7/a0-a4,-(a7), a4 = (a6) (the dispatcher frame), the
 * format string is $C(a4), the arguments start at $10(a4), then bsr 0x0EE4A4.
 * 0x0EE4A4 copies until NUL, "%" starts a conversion; mode 2 (0x0EE4BA)
 * emits one word per character -- the attribute byte A5-0x789E, then the
 * character -- and advances A2 by 2.  The only formats this routine is ever
 * given are "--" (0x0EA988) and "%2.2x" (0x0EA982); the remaining printf
 * conversions of 0x0EE4C8 onward are not modelled. */
static void h_a00e(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    const uint32_t a5 = r->a[5];
    uint32_t a6, a4, fmt, a1, a2;
    const uint8_t attr = rd8(m, a5 - 0x789Eu);  /* 0x0EE4BC move.b -$789e(a5),d0 */
    uint8_t c;

    (void)frame;                                /* the handler reads a4 = (a6) */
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
    fmt = rd32(m, a4 + 0x0Cu);                  /* 0x0EE482 movea.l $c(a4),a0 */
    a1 = a4 + 0x10u;                            /* 0x0EE486 lea $10(a4),a1 */
    a2 = rd32(m, a5 - 0x78A8u);                 /* 0x0EE48A movea.l -$78a8(a5),a2 */
    wr8(m, a6 - 4u, 2u);                        /* 0x0EE48E move.b #$2,-$4(a6) */
    push_long(m, r, 0x000EE498u);               /* 0x0EE494 bsr.w $ee4a4 */
    while ((c = rd8(m, fmt)) != 0u) {           /* 0x0EE4A4 move.b (a0)+,d0 */
        fmt++;
        if (c == 0x25u) {                       /* 0x0EE4A8 cmpi.b #$25,d0 */
            uint32_t arg = rd32(m, a1);         /* 0x0EE590 move.l (a1)+,d0 */
            uint32_t prec = 0u;
            unsigned n = 0;
            uint8_t digits[8];

            a1 += 4u;
            while (rd8(m, fmt) >= 0x30u && rd8(m, fmt) <= 0x39u) /* width */
                fmt++;
            if (rd8(m, fmt) == 0x2Eu) {         /* 0x0EE4DE cmpi.b #$2e,d0 */
                fmt++;
                while (rd8(m, fmt) >= 0x30u && rd8(m, fmt) <= 0x39u) {
                    prec = prec * 10u + (uint32_t)(rd8(m, fmt) - 0x30u);
                    fmt++;
                }
            }
            if (rd8(m, fmt) == 0x78u) {         /* 0x0EE4EE cmpi.b #$78,d0 */
                do {
                    digits[n++] = (uint8_t)"0123456789abcdef"[arg & 0xFu];
                    arg >>= 4;
                } while (arg != 0u);
                while ((uint32_t)n < (prec != 0u ? prec : 1u))
                    digits[n++] = 0x30u;
            }
            fmt++;                              /* the conversion letter */
            while (n > 0u) {
                wr16(m, a2, (uint16_t)((uint32_t)attr << 8 | digits[--n])); /* 0x0EE4C2 */
                a2 += 2u;
            }
        } else {                                /* 0x0EE4B6..0x0EE4C2 move.w d0,(a2)+ */
            wr16(m, a2, (uint16_t)((uint32_t)attr << 8 | c));
            a2 += 2u;
        }
    }
    r->a[7] += 4u;                              /* 0x0EE4A4 rts */
    wr32(m, a5 - 0x78A8u, a2);                  /* 0x0EE498 move.l a2,-$78a8(a5) */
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
}

/* ROM 0x0EA2BC: the Line-A dispatcher frame.  The 68020 stacks SR (0x2700),
 * the opcode PC and the Line-A vector 0x0028; link.w a6,#0, movem.l d0/a0 and
 * jsr 0x0EA2DA follow; afterwards the stacked PC is advanced by 4 (opcode +
 * nop) and the rte pops the frame. */
static void line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                   void (*handler)(const f3mem_t *, f3regs_t *, uint32_t))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);             /* SR at the trap */
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = opc_pc + 4u;                      /* 0x0EA2C4-0x0EA2CC a0 = opcode PC + 4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    handler(m, r, frame);
    wr32(m, frame + 6u, opc_pc + 4u);           /* 0x0EA2CC stacked PC = opcode+4 */
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
}

/* ROM 0x0EA8AE: push D7, measure the current object (0x0EC830), hand
 * (D0.w+0xD) and D1.w to the Line-A $A00D text-cursor setter, then put the
 * sound-id string for A5-0x7E82 on that line: "--" when the selected sound's
 * command type is >= 2, else its channel level as "%2.2x".
 *
 *   0EA8AE  move.l D7,-(A7) ; 0EA8B0 bsr 0EC830 ; 0EA8B4 addi.w #$D,D0
 *   0EA8B8  move.w D0,-(A7) ; 0EA8BA move.w D1,-(A7) ; 0EA8BC dc.w $A00D
 *   0EA8C0  addq.l #4,A7 ; 0EA8C2 move.l (A7)+,D7
 *   0EA8C4  D0 = word (A5-0x7E82) ; A0 = ((long *)(A5-0x7348))[D0.w]
 *   0EA8D0  if (s8)(A0) >= 2 -> 0EA8D6 pea "--" ; $A00E ; addq.l #4,A7 ; rts
 *   0EA8E2  D6 = word (A5-0x7E80,D7.w*2) ; push D6 ; pea "%2.2x" ; $A00E ;
 *           addq.l #8,A7 ; rts
 *
 * The "%2.2x" branch at 0x0EA8E2 has no capture (the selected sound's command
 * byte, 0x0E8800, is >= 2), so it is not counted. */
static void h_0EA8AE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, r->d[7]);                   /* 0x0EA8AE move.l d7,-(a7) */
    push_long(m, r, 0x0EA8B4u);                 /* 0x0EA8B0 bsr.w $ec830 */
    h_0EC830(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u)
        | (uint16_t)((r->d[0] & 0xFFFFu) + 0x0Du); /* 0x0EA8B4 addi.w #$d,d0 */
    push_word(m, r, (uint16_t)r->d[0]);         /* 0x0EA8B8 move.w d0,-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);         /* 0x0EA8BA move.w d1,-(a7) */
    line_a(m, r, 0x0EA8BCu, 0xA00Du, h_a00d);   /* 0x0EA8BC dc.w $a00d */
    r->a[7] += 4u;                              /* 0x0EA8C0 addq.l #4,a7 */
    r->d[7] = rd32(m, r->a[7]);                 /* 0x0EA8C2 move.l (a7)+,d7 */
    r->a[7] += 4u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7E82u); /* 0x0EA8C4 move.w -$7e82(a5),d0 */
    r->a[0] = rd32(m, a5 - 0x7348u);            /* 0x0EA8C8 movea.l -$7348(a5),a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4)); /* 0x0EA8CC */
    if ((int8_t)rd8(m, r->a[0]) >= 2) {         /* 0x0EA8D0 cmpi.b #$2,(a0) ; 0x0EA8D4 blt */
        push_long(m, r, 0x0EA988u);             /* 0x0EA8D6 pea.l $ea988(pc) ("--") */
        line_a(m, r, 0x0EA8DAu, 0xA00Eu, h_a00e); /* 0x0EA8DA dc.w $a00e */
        r->a[7] += 4u;                          /* 0x0EA8DE addq.l #4,a7 */
    } else {                                    /* 0x0EA8E2 (no capture reaches it, not counted) */
        r->d[6] = (r->d[6] & 0xFFFF0000u)
            | rd16(m, a5 - 0x7E80u + (uint32_t)(uint16_t)r->d[7] * 2u); /* 0x0EA8E2 */
        push_long(m, r, r->d[6]);               /* 0x0EA8E8 move.l d6,-(a7) */
        push_long(m, r, 0x0EA982u);             /* 0x0EA8EA pea.l $ea982(pc) ("%2.2x") */
        line_a(m, r, 0x0EA8EEu, 0xA00Eu, h_a00e); /* 0x0EA8EE dc.w $a00e */
        r->a[7] += 8u;                          /* 0x0EA8F2 addq.l #8,a7 */
    }
    r->a[7] += 4u;                              /* 0x0EA8E0 / 0x0EA8F4 rts */
}

/* ROM 0x0EC888: Z flag = (bit 4 and bit 7 of byte A5-0x791A are both set).
 * btst #4 / sne d0, btst #7 / sne d1, or.b d0,d1, tst.b d1; the movem.l keeps
 * D0 and D1 unchanged, so only the flag survives.  Returns "Z is clear". */
static int h_0EC888(const f3mem_t *m, f3regs_t *r)
{
    const uint8_t v = rd8(m, r->a[5] - 0x791Au);
    int z;

    r->a[7] -= 8u;                              /* 0x0EC888 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    z = ((v & 0x10u) == 0u) || ((v & 0x80u) == 0u); /* 0x0EC88C..0x0EC89E */
    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x0EC8A0 movem.l (a7)+,d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                              /* 0x0EC8A4 rts */
    return z;
}

int Bb_0EA81C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d6;
    int redraw;

    r->d[7] = 8u;                               /* 0x0EA81C moveq #$8,d7 */
    /* 0x0EA81E bra.w $ea822 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 - 0x7918u); /* 0x0EA822 move.b -$7918(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
        | (uint32_t)((r->d[0] & 0xFFu) >> 2);   /* 0x0EA826 lsr.b #$2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x3u); /* 0x0EA828 andi.w #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u)
        | rd8(m, 0x0EA98Cu + (r->d[0] & 0xFFFFu)); /* 0x0EA82C move.b $15e(a16,d0.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u)
        | (uint32_t)(uint16_t)(int16_t)(int8_t)(r->d[0] & 0xFFu); /* 0x0EA832 ext.w d0 */
    d6 = rd16(m, a5 - 0x7E80u + (uint32_t)(uint16_t)r->d[7] * 2u); /* 0x0EA834 move.w $8180(a5,d7.w*2),d6 */
    d6 = (uint16_t)(d6 + (uint16_t)r->d[0]);    /* 0x0EA83A add.w d0,d6 */
    if ((d6 & 0x8000u) != 0u)                    /* 0x0EA83C bpl.b $ea840 */
        d6 = 0u;                                /* 0x0EA83E clr.w d6 */
    if ((int16_t)d6 > 0x7F)                      /* 0x0EA840 cmpi.w #$7f,d6 ; 0x0EA844 ble */
        d6 = 0x7Fu;                             /* 0x0EA846 move.w #$7f,d6 */
    wr16(m, a5 - 0x7E80u + (uint32_t)(uint16_t)r->d[7] * 2u, d6); /* 0x0EA84A move.w d6,$8180(a5,d7.w*2) */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | d6;
    push_long(m, r, 0x0EA854u);                 /* 0x0EA850 bsr.w $ea8ae */
    h_0EA8AE(m, r);                             /* its rts pops the return address */
    push_long(m, r, 0x0EA858u);                 /* 0x0EA854 bsr.w $ec888 */
    redraw = h_0EC888(m, r);                    /* 0x0EA858 beq.b $ea870 */
    if (redraw) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x7E82u); /* 0x0EA85A move.w -$7e82(a5),d0 */
        r->a[0] = rd32(m, a5 - 0x7348u);        /* 0x0EA85E movea.l -$7348(a5),a0 */
        r->a[0] = rd32(m, r->a[0] + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4)); /* 0x0EA862 */
        if ((int8_t)rd8(m, r->a[0]) < 2) {      /* 0x0EA866 cmpi.b #$2,(a0) ; 0x0EA86A bge */
            push_long(m, r, 0x0EA870u);         /* 0x0EA86C bsr.w $ea872 */
            if (Bb_0EA872(m, r) < 0)
                return -1;
        }
    }
    r->a[7] += 4u;                              /* 0x0EA870 rts */
    return 0;
}
