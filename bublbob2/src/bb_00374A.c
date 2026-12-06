/* ROM 0x00374A: round-intro wait. When the "round pending" word A5-0x3272 is
 * set it stops the sound (A5+0x20C8 = -1 + 0x045B5C) unless the split-screen
 * state allows it, refreshes the object lists (0x0037FA), repaints the
 * message block (0x01C98A), then arms the 0x4B0-frame delay D7 = 0x4B0,
 * D6 = 0 and yields one frame through Line-A 0xA010. The captured segment
 * stops at that yield; the delay loop after 0x003784 (0x4B0 more yields) is
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4).
 * not captured and returns -1 below. */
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

int Bb_00374A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x3272u) == 0u)           /* 0x00374A tst.w ; 0x00374E beq.w */
        return -1;                             /* 0x0037CA path: no capture reaches it */
    if (rd8(m, a5 + 0x021Cu) != 0u) {          /* 0x003752 tst.b $21c(a5) */
        if (rd8(m, a5 - 0x326Bu) != 2u)        /* 0x003758 cmpi.b #2 ; bne */
            goto skip;
    }
    wr16(m, a5 + 0x20C8u, 0xFFFFu);            /* 0x003760 move.w #$ffff,$20c8(a5) */
    push_long(m, r, 0x0000376Cu);              /* 0x003766 jsr 0x045B5C */
    if (Bb_045B5C(m, r) < 0)
        return -1;
skip:
    push_long(m, r, 0x00003770u);              /* 0x00376C bsr.w 0x0037FA */
    Bb_0037FA(m, r);
    push_long(m, r, 0x00003776u);              /* 0x003770 jsr 0x01C98A */
    if (h_01C98A(m, r) < 0)
        return -1;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0x04B0u; /* 0x003776 move.w #$4b0,d7 */
    r->d[6] = 0x00000000u;                     /* 0x00377A moveq #$0,d6 */
    push_word(m, r, 1u);                       /* 0x00377C move.w #$1,-(a7) */
    /* 0x003780 dc.w $a010: task yield; the capture's post state is taken at
     * this instruction (0x003784 addq.l #$2,a7 resumes one frame later, then
     * the 0x4B0-frame delay loop yields again on every pass). */
    return 0;
}
