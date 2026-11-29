/* ROM 0x14EB32: append up to three 18-byte sprite-command records to the display
 * list whose write pointer is A5+0x1D08, as long as the budget word at A5+0x1CF4
 * is non-zero.  Each record, built downwards, is
 *   clr.w, clr.w, height-word from the 0x14EBEA table, 0x0020, Y constant
 *   (0x0010 / 0x0070 / 0x00D0), clr.w, clr.w, then the long pointer from the
 *   0x14EBEE / 0x14EC2E / 0x14EC6E table indexed by A5+0x3752 / 0x3758 / 0x375E
 * (the height word uses A5+0x3750 / 0x3756 / 0x375C); then 0x1CF4 -= 1.
 * The three a16 operands are (d16,PC,Xn) full-format: base = extension word. */
#include "ea_auto.h"

int Ea_14EB32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, d0, d1 = r->d[1];   /* d1 is not saved by the movem below */

    /* 0x14EB32 movem.l d0/a0,-(a7) : d0 at SP-8, a0 at SP-4 */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    /* --- record 0: 0x14EB36..0x14EB6C ------------------------------- */
    d0 = set_word(0u, rd16(m, a5 + 0x3752u));      /* 0x14EB36 move.w $3752(a5),d0 */
    d1 = set_word(d1, rd16(m, a5 + 0x3750u));      /* 0x14EB3A move.w $3750(a5),d1 */
    if (rd16(m, a5 + 0x1CF4u) != 0u) {             /* 0x14EB3E tst.w / 0x14EB42 beq */
        a0 = rd32(m, a5 + 0x1D08u);                /* 0x14EB44 movea.l $1d08(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB48 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB4A clr.w -(a0) */
        a0 -= 2u;                                  /* 0x14EB4C move.w (0x9c,PC,D1.w*2),-(a0) */
        wr16(m, a0, rd16(m, 0x14EBEAu + (uint32_t)((int32_t)(int16_t)d1 * 2)));
        /* 0x14EB52 nop */
        a0 -= 2u; wr16(m, a0, 0x0020u);            /* 0x14EB54 move.w #$20,-(a0) */
        a0 -= 2u; wr16(m, a0, 0x0010u);            /* 0x14EB58 move.w #$10,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB5C clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB5E clr.w -(a0) */
        a0 -= 4u;                                  /* 0x14EB60 move.l (0x8c,PC,D0.w*4),-(a0) */
        wr32(m, a0, rd32(m, 0x14EBEEu + (uint32_t)((int32_t)(int16_t)d0 * 4)));
        /* 0x14EB66 nop */
        wr16(m, a5 + 0x1CF4u,                     /* 0x14EB68 subq.w #1,$1cf4(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
        wr32(m, a5 + 0x1D08u, a0);                 /* 0x14EB6C move.l a0,$1d08(a5) */
    }

    /* --- record 1: 0x14EB70..0x14EBA6 ------------------------------- */
    d0 = set_word(0u, rd16(m, a5 + 0x3758u));      /* 0x14EB70 move.w $3758(a5),d0 */
    d1 = set_word(d1, rd16(m, a5 + 0x3756u));      /* 0x14EB74 move.w $3756(a5),d1 */
    if (rd16(m, a5 + 0x1CF4u) != 0u) {             /* 0x14EB78 tst.w / 0x14EB7C beq */
        a0 = rd32(m, a5 + 0x1D08u);                /* 0x14EB7E movea.l $1d08(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB82 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB84 clr.w -(a0) */
        a0 -= 2u;                                  /* 0x14EB86 move.w (0x62,PC,D1.w*2),-(a0) */
        wr16(m, a0, rd16(m, 0x14EBEAu + (uint32_t)((int32_t)(int16_t)d1 * 2)));
        /* 0x14EB8A nop ; 0x14EB8C nop */
        a0 -= 2u; wr16(m, a0, 0x0020u);            /* 0x14EB8E move.w #$20,-(a0) */
        a0 -= 2u; wr16(m, a0, 0x0070u);            /* 0x14EB92 move.w #$70,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB96 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EB98 clr.w -(a0) */
        a0 -= 4u;                                  /* 0x14EB9A move.l (0x92,PC,D0.w*4),-(a0) */
        wr32(m, a0, rd32(m, 0x14EC2Eu + (uint32_t)((int32_t)(int16_t)d0 * 4)));
        /* 0x14EBA0 nop */
        wr16(m, a5 + 0x1CF4u,                     /* 0x14EBA2 subq.w #1,$1cf4(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
        wr32(m, a5 + 0x1D08u, a0);                 /* 0x14EBA6 move.l a0,$1d08(a5) */
    }

    /* --- record 2: 0x14EBAA..0x14EBE0 ------------------------------- */
    d0 = set_word(0u, rd16(m, a5 + 0x375Eu));      /* 0x14EBAA move.w $375e(a5),d0 */
    d1 = set_word(d1, rd16(m, a5 + 0x375Cu));      /* 0x14EBAE move.w $375c(a5),d1 */
    if (rd16(m, a5 + 0x1CF4u) != 0u) {             /* 0x14EBB2 tst.w / 0x14EBB6 beq */
        a0 = rd32(m, a5 + 0x1D08u);                /* 0x14EBB8 movea.l $1d08(a5),a0 */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EBBC clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EBBE clr.w -(a0) */
        a0 -= 2u;                                  /* 0x14EBC0 move.w (0x28,PC,D1.w*2),-(a0) */
        wr16(m, a0, rd16(m, 0x14EBEAu + (uint32_t)((int32_t)(int16_t)d1 * 2)));
        /* 0x14EBC4 nop ; 0x14EBC6 nop */
        a0 -= 2u; wr16(m, a0, 0x0020u);            /* 0x14EBC8 move.w #$20,-(a0) */
        a0 -= 2u; wr16(m, a0, 0x00D0u);            /* 0x14EBCC move.w #$d0,-(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EBD0 clr.w -(a0) */
        a0 -= 2u; wr16(m, a0, 0u);                 /* 0x14EBD2 clr.w -(a0) */
        a0 -= 4u;                                  /* 0x14EBD4 move.l (0x98,PC,D0.w*4),-(a0) */
        wr32(m, a0, rd32(m, 0x14EC6Eu + (uint32_t)((int32_t)(int16_t)d0 * 4)));
        /* 0x14EBDA nop */
        wr16(m, a5 + 0x1CF4u,                     /* 0x14EBDC subq.w #1,$1cf4(a5) */
             (uint16_t)(rd16(m, a5 + 0x1CF4u) - 1u));
        wr32(m, a5 + 0x1D08u, a0);                 /* 0x14EBE0 move.l a0,$1d08(a5) */
    }

    /* 0x14EBE4 movem.l (a7)+,d0/a0 */
    r->d[1] = d1;                                  /* survived: only D0/A0 are restored */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                             /* 0x14EBE8 rts pops the return address */
    return 0;
}
