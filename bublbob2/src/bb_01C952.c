/* ROM 0x01C952: second half of the text-row clear 0x01C93C, entered right
 * after its first Line-A 0xA038. It resolves the second text row through
 * Line-A 0xA038 (0x0EA2BC -> Bb_0EE180), then for 0xE0 cells writes 0xFFFF
 * into the caller's buffer A0 = D0 (in) and clears the 0xFE00 attribute bits
 * of the text RAM cell, finally clearing the "row drawn" byte A5+0x344.
 * Fixed (Codewhale, stack check): A0 = D0 is published before the trap, the
 * stacked PC is 0x01C96E and the trap SR is 0x2704. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038 (model from bb_01C6F2.c): the 68020
 * format-0 exception frame is SR, PC, 0x0028, then link a6,#0; the dispatcher
 * saves D0/A0 at A6-8/A6-4, calls Bb_0EE180 and restores them, the cell
 * address coming back in D0 (and in the A6-8 slot). */
static int trap_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t args_sp, uint16_t sr)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, sr);                 /* SR at the trap */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000038u;                     /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr */
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = args_sp;
    return 0;
}

int Bb_01C952(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t a0, a1, args_sp;
    uint16_t d0;
    int i;

    r->a[7] = sp + 4u;                         /* 0x01C952 adda.w #$4,a7 */
    a0 = r->d[0];                              /* 0x01C956 movea.l d0,a0 */
    r->a[0] = a0;
    d0 = rd16(m, a5 - 0x8000u);                /* 0x01C958 move.w -$8000(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = rd16(m, 0x64D4u + (uint32_t)d0 * 2u); /* 0x01C95C move.w $64d4(d0.w*2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    push_word(m, r, 0x0202u);                  /* 0x01C964 move.w #$202,-(a7) */
    push_word(m, r, d0);                       /* 0x01C968 move.w d0,-(a7) */
    args_sp = r->a[7];
    /* the trap stacks the SR (S + mask 7) with the CCR of the move.w above */
    if (trap_a038(m, r, 0x0001C96Eu, args_sp,
                  (uint16_t)(0x2700u | (d0 == 0u ? 0x04u : 0u) | ((d0 & 0x8000u) ? 0x08u : 0u))) < 0)
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x01C96E adda.w #$4,a7 */
    a1 = r->d[0];                              /* 0x01C972 movea.l d0,a1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00DFu; /* 0x01C974 move.w #$df,d1 */
    for (i = 0; i < 0xE0; i++) {               /* 0x01C978-0x01C980 dbra d1 */
        wr16(m, a0, 0xFFFFu);                  /* 0x01C978 move.w #$ffff,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) & 0xFE00u)); /* 0x01C97C andi.w #$fe00,(a1)+ */
        a1 += 2u;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu; /* dbra ends with $FFFF */
    wr8(m, a5 + 0x344u, 0u);                   /* 0x01C984 clr.b $344(a5) */
    r->a[7] = sp + 4u;                         /* 0x01C988 rts (capture exits here) */
    return 0;
}
