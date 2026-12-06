/* ROM 0x00B7E2: (round-start task body prefix) repaints the message block
 * (0x01C87E -> 0x01C98A through the $A038 text service), rebuilds the HUD
 * (0x00EDB8), clears the split-screen words A5+0x49C/0x49E and the flags
 * A5+0x1F6/0x1F7/0x1F8/0x18C/0x102/0x1FB, resets the round state (0x00D49A),
 * sets A5+0x272 = -1, runs 0x043378, then takes the round/level record
 * *(A5+0x154)+0xC: A5+0x1C8 = clamp(byte A5+0x6D46 + byte +0xE, 7),
 * A5+0x1CC = byte +0xD * 0x3C, and clears A5+0x1FE/0x1FF/0x1E0/0x1E4/
 * 0x28A/0x28E. The body ends at the $A010 task yield at 0x00B888 (the
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * capture's post state is taken at that instruction). */
#include "bb_auto.h"

/* One `move.w #code,-(a7) ; move.w d0,-(a7) ; dc.w $a038` text-RAM service
 * (Line-A 0x0EA2BC -> 0x0EE180): returns the line-RAM cell in D0 and leaves
 * the two pushed words for the caller's `adda.w #4,a7`. */
static uint32_t text_cell(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc,
                          uint32_t code, uint32_t row)
{
    uint32_t sv_a6 = r->a[6], frame, y, cell;

    push_word(m, r, (uint16_t)code);
    push_word(m, r, (uint16_t)row);
    y = r->a[7];
    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2704u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000038u;                      /* 0x0EA2D0 andi.w #$7f,d0 */
    r->a[0] = 0u;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0u - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);              /* 0x0EA2D4 jsr 0x0EE180 */
    Bb_0EE180(m, r);
    cell = rd32(m, frame - 8u);                 /* 0x0EA2DC the cell 0x0EE180 stored at A6-8 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;
    r->d[0] = cell;
    return cell;
}

/* ROM 0x01C98A: take the message 0x201 and 0x202 cells (row =
 * 16-word table 0x0064D4[A5-0x8000 word]) and fill 0xE0 words of the first
 * with 0xBBBB and OR 0x1FF into the second, then clear A5+0x344. */
static int h_01C98A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, a1, row;
    uint16_t d1;

    row = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C98A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)row;
    a0 = text_cell(m, r, 0x01C9A0u, 0x0201u, row);          /* 0x01C996 */
    r->a[7] += 4u;                               /* 0x01C9A0 adda.w #$4,a7 */
    r->a[0] = a0;
    row = rd16(m, 0x000064D4u + (uint32_t)rd16(m, a5 - 0x8000u) * 2u); /* 0x01C9A6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)row;
    a1 = text_cell(m, r, 0x01C9BCu, 0x0202u, row);          /* 0x01C9B2 */
    r->a[7] += 4u;                               /* 0x01C9BC adda.w #$4,a7 */
    r->a[1] = a1;
    d1 = 0x00DFu;                                /* 0x01C9C2 */
    do {                                         /* 0x01C9C6 dbra */
        wr16(m, a0, 0xBBBBu);                    /* 0x01C9C6 move.w #$bbbb,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) | 0x01FFu)); /* 0x01C9CA ori.w #$1ff,(a1)+ */
        a1 += 2u;
        d1 = (uint16_t)(d1 - 1u);
    } while (d1 != 0xFFFFu);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[0] = a0;
    r->a[1] = a1;
    wr8(m, a5 + 0x0344u, 0u);                    /* 0x01C9D2 clr.b $344(a5) */
    r->a[7] += 4u;                               /* 0x01C9D6 rts */
    return 0;
}

/* ROM 0x01C87E: repaint the message block. With A5+0x344 already set it
 * only refills the two lines (0x01C98A) and clears the flag; the other path
 * paints row by row and yields through $A010, so it cannot be captured in one
 * frame (no capture reaches it yet, not counted). */
static int h_01C87E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x0344u) == 0u)              /* 0x01C87E tst.b ; 0x01C882 bne */
        return -1;
    push_long(m, r, 0x0001C8F4u);                /* 0x01C8F0 bsr.w $1c98a */
    if (h_01C98A(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x0344u, 0u);                    /* 0x01C8F4 clr.b $344(a5) */
    r->a[7] += 4u;                               /* 0x01C8F8 rts */
    return 0;
}

int Bb_00B7E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0, d0;

    r->a[7] += 8u;                               /* 0x00B7E2 addq.l #$8,a7 */
    push_long(m, r, 0x0000B7EAu);                /* 0x00B7E4 jsr 0x01C87E */
    if (h_01C87E(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000B7EEu);                /* 0x00B7EA bsr.w 0x00EDB8 */
    Bb_00EDB8(m, r);

    wr16(m, a5 + 0x049Cu, 0x0708u);              /* 0x00B7EE */
    wr16(m, a5 + 0x049Eu, 0x0708u);              /* 0x00B7F4 */
    wr8(m, a5 + 0x01F6u, 0u);                    /* 0x00B7FA */
    wr8(m, a5 + 0x01F7u, 0u);                    /* 0x00B800 */
    wr8(m, a5 + 0x01F8u, 0u);                    /* 0x00B806 */
    wr16(m, a5 + 0x018Cu, 0u);                   /* 0x00B80C */
    wr16(m, a5 + 0x0102u, 0u);                   /* 0x00B812 */
    wr8(m, a5 + 0x01FBu, 0u);                    /* 0x00B818 clr.b */
    push_long(m, r, 0x0000B820u);                /* 0x00B81C bsr.w 0x00D49A */
    Bb_00D49A(m, r);
    wr32(m, a5 + 0x0272u, 0xFFFFFFFFu);          /* 0x00B820 */
    push_long(m, r, 0x0000B82Eu);                /* 0x00B828 jsr 0x043378 */
    Bb_043378(m, r);

    d0 = set_word(r->d[0], rd8(m, a5 + 0x6D46u)); /* 0x00B82E move.b $6d46(a5),d0 */
    a0 = rd32(m, a5 + 0x0154u);                  /* 0x00B832 movea.l $154(a5),a0 */
    a0 = rd32(m, a0 + 0x0Cu);                    /* 0x00B836 movea.l $c(a0),a0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd8(m, a0 + 0x0Eu))); /* 0x00B83A add.b */
    d0 = (uint32_t)(int32_t)(int16_t)(uint8_t)(d0 & 0xFFFFu);         /* 0x00B83E ext.w d0 */
    if ((int16_t)d0 >= 7)                        /* 0x00B840 cmpi.w #$7 ; bmi */
        d0 = set_word(d0, 7u);                   /* 0x00B846 */
    wr16(m, a5 + 0x01C8u, (uint16_t)d0);         /* 0x00B84A */
    d0 = 0u;                                     /* 0x00B84E moveq #$0,d0 */
    d0 = set_word(d0, rd8(m, a0 + 0x0Du));       /* 0x00B850 move.b $d(a0),d0 */
    d0 = set_word(d0, (uint16_t)(((uint16_t)d0 * 0x3Cu) & 0xFFFFu)); /* 0x00B854 mulu.w #$3c,d0 */
    wr16(m, a5 + 0x01CCu, (uint16_t)d0);         /* 0x00B858 */
    wr8(m, a5 + 0x01FEu, 0u);                    /* 0x00B85C */
    wr8(m, a5 + 0x01FFu, 0u);                    /* 0x00B862 */
    wr8(m, a5 + 0x01E0u, 0u);                    /* 0x00B868 */
    wr16(m, a5 + 0x01E4u, 0u);                   /* 0x00B86E */
    wr32(m, a5 + 0x028Au, 0u);                   /* 0x00B874 */
    wr32(m, a5 + 0x028Eu, 0u);                   /* 0x00B87C */
    push_word(m, r, 1u);                         /* 0x00B884 move.w #$1,-(a7) */
    /* 0x00B888 dc.w $a010: task yield; the capture's post state is taken at
     * this instruction. */
    r->d[0] = d0;
    return 0;
}
