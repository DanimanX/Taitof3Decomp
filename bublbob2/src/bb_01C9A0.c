/* ROM 0x01C9A0: variant of the text-row clear 0x01C952, entered right after
 * a Line-A 0xA038. It resolves a text row through Line-A 0xA038 (0x0EA2BC ->
 * Bb_0EE180), then for 0xE0 cells writes 0xBBBB into the caller's buffer
 * A0 = D0 (in) and ORs 0x01FF into the text RAM cell word.
 * Round 2: a0 = d0 (0x01C9A4); the 0xA038 frame stores SR 0x2700|CCR (Z of
 * the column word) and the advanced PC (opcode+4). */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038 (model from bb_01C6F2.c): the 68020
 * format-0 exception frame is SR, PC, 0x0028, then link a6,#0; the dispatcher
 * saves D0/A0 at A6-8/A6-4, calls Bb_0EE180 and restores them, the cell
 * address coming back in D0 (and in the A6-8 slot). */
static int trap_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t args_sp,
                     uint16_t sr)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    wr32(m, r->a[7] + 2u, ret_pc + 2u);        /* 0x0EA2C4-0x0EA2CC: a0 = $6(a6) ; addq.l #2,a0 ; move.l a0,$6(a6) */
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

int Bb_01C9A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t a0, a1, args_sp;
    uint16_t d0, sr = 0x2700u;
    int i;

    r->a[7] = sp + 4u;                         /* 0x01C9A0 adda.w #$4,a7 */
    a0 = r->d[0];                              /* 0x01C9A4 movea.l d0,a0 */
    r->a[0] = a0;
    d0 = rd16(m, a5 - 0x8000u);                /* 0x01C9A6 move.w -$8000(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = rd16(m, 0x64D4u + (uint32_t)d0 * 2u); /* 0x01C9AA move.w $64d4(d0.w*2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    /* the SR the A038 trap stores: supervisor, mask 7 and the CCR of that
     * move.w (N from bit 15, Z when the word is zero, V/C cleared). */
    sr = (uint16_t)(0x2700u | (d0 == 0u ? 0x04u : 0u) | ((d0 & 0x8000u) ? 0x08u : 0u));
    push_word(m, r, 0x0202u);                  /* 0x01C9B2 move.w #$202,-(a7) */
    push_word(m, r, d0);                       /* 0x01C9B6 move.w d0,-(a7) */
    args_sp = r->a[7];
    if (trap_a038(m, r, 0x0001C9BAu, args_sp, sr) < 0) /* 0x01C9B8 dc.w $a038 */
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x01C9BC adda.w #$4,a7 */
    a1 = r->d[0];                              /* 0x01C9C0 movea.l d0,a1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00DFu; /* 0x01C9C2 move.w #$df,d1 */
    for (i = 0; i < 0xE0; i++) {               /* 0x01C9C6-0x01C9CE dbra d1 */
        wr16(m, a0, 0xBBBBu);                  /* 0x01C9C6 move.w #$bbbb,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) | 0x01FFu)); /* 0x01C9CA ori.w #$1ff,(a1)+ */
        a1 += 2u;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu; /* dbra ends with $FFFF */
    wr8(m, a5 + 0x344u, 0u);                   /* 0x01C9D2 clr.b $344(a5) */
    r->a[7] = sp + 4u;                         /* 0x01C9D6 rts (capture exits here) */
    return 0;
}
