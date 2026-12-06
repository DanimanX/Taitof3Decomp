/* ROM 0x0EE86A: draw the long at A6+0xC as text. The low word is converted to
 * 8 packed decimal digits with a divu.w #10 / ror.l #4 loop (D1 = the BCD-ish
 * mask, D3 = the position of the most significant digit), Line-A 0xA008
 * (0x0EE97E) then fills the 8-cell field with the blank run at 0x0EE8E0 and
 * Line-A 0xA001 (0x0EE9EA) stamps the significant digits from the "0123456789
 * ABCDEF" table at 0x0EEA36 backwards into that field. D1-D3 are saved.
 * Fixed: the Line-A frames now carry the CPU's SR (the supervisor word with
 * the CCR the routine leaves: Z set while the blank-field $A008 runs and, for
 * the $A001 stamp, the "value is zero" Z of the 0x0EE872 test). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: the 68020 Line-A exception frame is SR, PC, 0x0028 and the
 * pushed arguments start at A6+0xC; the dispatcher links A6 on that frame,
 * saves D0/A0 at A6-8/A6-4, calls the handler and restores them. */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr,
                         uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* link a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);               /* jsr ([$ea2e4,pc,d0.w*4]) */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

/* ROM 0x0EA2BC -> Bb_0EE97E: Line-A 0xA008, fill the text field with the
 * string at A6+0xC (tile word = A6+0x10 << 9 with the byte in the low half). */
static int line_a_a008(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, sr, &frame);
    if (Bb_0EE97E(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

/* ROM 0x0EA2BC -> Bb_0EE9EA: Line-A 0xA001, draw (A6+0x12)-1 & 7 hex tiles of
 * the mask at A6+0xC, at column A6+0x16 + A6+0x12, row A6+0x14. */
static int line_a_a001(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, sr, &frame);
    if (Bb_0EE9EA(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

int Bb_0EE86A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t sv_d1 = r->d[1], sv_d2 = r->d[2], sv_d3 = r->d[3];
    uint32_t d0, d1, d2, d3;
    uint32_t val;

    r->a[7] -= 12u;                              /* 0x0EE86A movem.l d1-d3,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d1);
    wr32(m, r->a[7] + 4u, sv_d2);
    wr32(m, r->a[7] + 8u, sv_d3);

    d0 = rd32(m, a6 + 0x0Cu);                    /* 0x0EE86E move.l $c(a6),d0 */
    d0 &= 0x0000FFFFu;                           /* 0x0EE872 andi.l #$ffff,d0 */
    val = d0;
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    if (d0 == 0u) {                              /* 0x0EE878 bne.b $ee882 */
        d1 = 0u;                                 /* 0x0EE87A moveq #$0,d1 */
        d3 = set_word(d3, 0x0007u);              /* 0x0EE87C move.w #$7,d3 */
    } else {
        d1 = 0u;                                 /* 0x0EE882 clr.l d1 */
        d3 = set_word(d3, 0x0000u);              /* 0x0EE884 clr.w d3 */
        d2 = 7u;                                 /* 0x0EE886 moveq #$7,d2 */
        for (;;) {
            /* 0x0EE888 divu.w #$a,d0: quotient low word, remainder high word */
            {
                uint32_t q = d0 / 10u, rem = d0 % 10u;
                if (q <= 0xFFFFu)                /* overflow: D0 unchanged */
                    d0 = (rem << 16) | q;
            }
            d0 = (d0 >> 16) | (d0 << 16);        /* 0x0EE88C swap d0 */
            if ((d0 & 0xFFFFu) != 0u) {          /* 0x0EE88E tst.w d0 ; beq */
                d3 = set_word(d3, (uint16_t)d2); /* 0x0EE892 move.w d2,d3 */
                d1 = (d1 & 0xFFFFFF00u) |        /* 0x0EE894 or.b d0,d1 */
                     (uint32_t)(uint8_t)((d0 & 0xFFu) | (d1 & 0xFFu));
            }
            d1 = (d1 >> 4) | (d1 << 28);         /* 0x0EE896 ror.l #$4,d1 */
            d0 &= 0xFFFF0000u;                   /* 0x0EE898 clr.w d0 */
            d0 = (d0 >> 16) | (d0 << 16);        /* 0x0EE89A swap d0 */
            d2 = set_word(d2, (uint16_t)((d2 & 0xFFFFu) - 1u)); /* 0x0EE89C dbra */
            if ((d2 & 0xFFFFu) == 0xFFFFu)
                break;
        }
    }

    r->d[0] = d0;                                /* the 0xA008 frame saves D0 */

    /* Line-A 0xA008: arguments are (low to high) string, $10, $12, $14. */
    push_word(m, r, rd16(m, a6 + 0x14u));        /* 0x0EE8A0 move.w $14(a6),-(a7) */
    push_word(m, r, rd16(m, a6 + 0x12u));        /* 0x0EE8A4 move.w $12(a6),-(a7) */
    push_word(m, r, rd16(m, a6 + 0x10u));        /* 0x0EE8A8 move.w $10(a6),-(a7) */
    push_long(m, r, 0x000EE8E0u);                /* 0x0EE8AC pea.l $ee8e0(pc) */
    if (line_a_a008(m, r, 0x000EE8B4u, 0x2704u) < 0) /* 0x0EE8B0 dc.w $a008 */
        return -1;
    r->a[7] += 10u;                              /* 0x0EE8B4 adda.w #$a,a7 */

    d2 = set_word(d2, 0x0008u);                  /* 0x0EE8B8 move.w #$8,d2 */
    d2 = set_word(d2, (uint16_t)((d2 & 0xFFFFu) - (d3 & 0xFFFFu))); /* 0x0EE8BC sub.w */
    d0 = set_word(d0, rd16(m, a6 + 0x14u));      /* 0x0EE8BE move.w $14(a6),d0 */
    d0 = set_word(d0, (uint16_t)((d0 & 0xFFFFu) + (d3 & 0xFFFFu))); /* 0x0EE8C2 add.w */
    r->d[0] = d0;                                /* 0xA001 saves/restores D0 */
    r->d[1] = d1;                                /* 0x0EE9EA saves d1-d3 on entry */
    r->d[2] = d2;
    r->d[3] = d3;

    /* Line-A 0xA001: (low to high) mask, $10, count, $12, column. */
    push_word(m, r, (uint16_t)d0);               /* 0x0EE8C4 move.w d0,-(a7) */
    push_word(m, r, rd16(m, a6 + 0x12u));        /* 0x0EE8C6 move.w $12(a6),-(a7) */
    push_word(m, r, (uint16_t)d2);               /* 0x0EE8CA move.w d2,-(a7) */
    push_word(m, r, rd16(m, a6 + 0x10u));        /* 0x0EE8CC move.w $10(a6),-(a7) */
    push_long(m, r, d1);                         /* 0x0EE8D0 move.l d1,-(a7) */
    if (line_a_a001(m, r, 0x000EE8D6u,
                    (uint16_t)(0x2700u | (val == 0u ? 4u : 0u))) < 0)
                                                 /* 0x0EE8D2 dc.w $a001 */
        return -1;
    r->a[7] += 12u;                              /* 0x0EE8D6 adda.w #$c,a7 */

    r->d[1] = rd32(m, r->a[7] + 0u);             /* 0x0EE8DA movem.l (a7)+,d1-d3 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                               /* 0x0EE8DE rts */
    return 0;
}
