/* ROM 0x0EB59A: drafted by Strata (scripts/strata_game.py), bit-exact on its capture. */
/* ROM 0xEB59A: draw sprite/text slot 5: D6 = 0x14 (column), D7 = 5 (row), A0 = ROM 0x0EB702
 *
 * The callee 0x0EB87E is inlined (see the note in the file header): its
 * 0x0EB898 operand is the 68020 memory-indirect form ([$a,a0,d0.l*4]), so the
 * long at the descriptor's string table entry is pushed, not the entry's
 * address -- bublbob2/src/bb_0EB87E.c pushes the address instead.
 *
 *   0EB59A  moveq #$14,d6 ; moveq #$5,d7 ; lea.l $eb702(pc),a0 ; 0EB5A2 bsr.w $eb87e ; 0EB5A6 rts */
#include "bb_auto.h"


/* 0x0EA2BC Line-A frame (see bb_0004F6.c): SR, PC, 0x0028, then link A6 on it;
 * the pushed arguments start at A6+0xC. */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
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

static int h_spr87e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0];
    uint32_t d0, d1, d2, d3;
    uint16_t cnt;
    uint32_t frame;

    d0 = ((uint32_t)rd16(m, a5 - 0x7E4Cu) << 16)   /* 0x0EB87E move.w -$7e4c(a5),d0 */
         | rd16(m, a5 - 0x7E56u);               /* 0x0EB882 swap ; 0x0EB884 move.w -$7e56(a5),d0 */
    r->d[0] = d0;
    cnt = rd16(m, a0);                          /* 0x0EB888 move.w (a0),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | cnt;
    d0 >>= (cnt & 0x3Fu);                       /* 0x0EB88A lsr.l d1,d0 */
    d0 &= rd32(m, a0 + 6u);                     /* 0x0EB88C and.l 6(a0),d0 */
    r->d[0] = d0;

    push_word(m, r, (uint16_t)r->d[6]);         /* 0x0EB890 move.w d6,-(a7) */
    push_word(m, r, (uint16_t)r->d[7]);         /* 0x0EB892 move.w d7,-(a7) */
    push_word(m, r, 0x0000u);                   /* 0x0EB894 move.w #$0,-(a7) */
    push_long(m, r, rd32(m, a0 + 0x0Au + d0 * 4u)); /* 0x0EB898 pea (0xa,a0,d0.l*4) */

    line_a_frame(m, r, 0x0EB8A0u, &frame);      /* 0x0EB89E dc.w $a008 */
    if (Bb_0EE97E(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    d0 = r->d[0];                               /* the dispatcher restores d0/a0 */
    a0 = r->a[0];
    /* 0x0EB8A0 nop */
    r->a[7] += 0x0Au;                           /* 0x0EB8A2 lea $a(a7),a7 */

    {
        uint8_t d5 = rd8(m, a5 - 0x7918u);      /* 0x0EB8A6 move.b -$7918(a5),d5 */
        d5 = (uint8_t)(d5 >> 2);                /* 0x0EB8AA lsr.b #$2,d5 */
        r->d[5] = (uint32_t)d5 & 0x03u;         /* 0x0EB8AC andi.w #$3,d5 */
        r->d[5] = rd32(m, 0x0EB8F2u + r->d[5] * 4u); /* 0x0EB8B0 move.l (tbl,PC,d5.l*4),d5 */
    }
    /* 0x0EB8B4 / 0x0EB8B6 nop */
    d0 = (uint32_t)((int32_t)d0 + (int32_t)r->d[5]); /* 0x0EB8B8 add.l d5,d0 */
    if ((int32_t)d0 < 0)                        /* 0x0EB8BA bpl 0x0EB8BE */
        d0 = 0u;                                /* 0x0EB8BC moveq #$0,d0 */
    r->d[0] = d0;
    if (d0 > rd32(m, a0 + 2u))                  /* 0x0EB8BE cmp.l 2(a0),d0 ; bls 0x0EB8CC */
        d0 = rd32(m, a0 + 2u);                  /* 0x0EB8C4 move.l 2(a0),d0 */
    /* 0x0EB8C8 bra 0x0EB8CC */
    r->d[0] = d0;

    d1 = ((uint32_t)rd16(m, a5 - 0x7E4Cu) << 16)   /* 0x0EB8CC move.w -$7e4c(a5),d1 */
         | rd16(m, a5 - 0x7E56u);               /* 0x0EB8D0 swap ; 0x0EB8D2 move.w -$7e56(a5),d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a0); /* 0x0EB8D6 move.w (a0),d2 */
    d2 = r->d[1] & 0xFFFFu;
    /* 0x0EB8D8 ror.l d2,d1 */
    {
        uint32_t n = d2 & 0x3Fu;
        d1 = n ? ((d1 >> n) | (d1 << (32u - n))) : d1;
    }
    d3 = ~rd32(m, a0 + 6u);                     /* 0x0EB8DA move.l 6(a0),d3 ; 0x0EB8DE not.l */
    d1 &= d3;                                   /* 0x0EB8E0 and.l d3,d1 */
    d1 |= d0;                                   /* 0x0EB8E2 or.l d0,d1 */
    /* 0x0EB8E4 rol.l d2,d1 */
    {
        uint32_t n = d2 & 0x3Fu;
        d1 = n ? ((d1 << n) | (d1 >> (32u - n))) : d1;
    }
    wr16(m, a5 - 0x7E56u, (uint16_t)d1);        /* 0x0EB8E6 move.w d1,-$7e56(a5) */
    r->d[1] = (d1 << 16) | (d1 >> 16);          /* 0x0EB8EA swap d1 */
    wr16(m, a5 - 0x7E4Cu, (uint16_t)r->d[1]);   /* 0x0EB8EC move.w d1,-$7e4c(a5) */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;     /* 0x0EB8D6 move.w (a0),d2 */
    r->d[3] = d3;

    r->a[7] += 4u;                              /* 0x0EB8F0 rts */
    return 0;
}

int Bb_0EB59A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x000EB702u;                  /* lea.l $+..(pc),a0 */
    r->d[6] = 0x14u;                       /* moveq #$14,d6 */
    r->d[7] = 0x5u;                     /* moveq #$5,d7 */
    push_long(m, r, 0x000EB5A6u);          /* bsr.w $eb87e */
    if (h_spr87e(m, r) < 0)
        return -1;
    r->a[7] += 4u;                         /* rts */
    return 0;
}
