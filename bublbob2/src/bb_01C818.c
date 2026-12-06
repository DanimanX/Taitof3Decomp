/* ROM 0x01C818: resume point of the 0x01C7D0 tile-block paint loop, taken one
 * frame after the loop body's Line-A 0xA010 yield (0x01C814). It drops the
 * yield's word argument, advances the row base D7 by 0xC and, while D7 is
 * still below 0x114, jumps back into the loop body at 0x01C7D8 (inside
 * Bb_01C7D0). When the loop is over it clears the two text rows through
 * 0x01C93C and the "message shown" byte A5+0x344, then returns.
 *
 *   01C818 548F       addq.l #$2,a7      (drop the $A010 word)
 *   01C81A 0647 000C  addi.w #$c,d7
 *   01C81E 0C47 0114  cmpi.w #$114,d7
 *   01C822 6B B4      bmi.b 0x01C7D8     (next row)
 *   01C824 6100 0116  bsr.w 0x01C93C
 *   01C828 422D 0344  clr.b 0x344(a5)
 *   01C82C 4E75       rts
 *
 * The bmi target 0x01C7D8 is inside Bb_01C7D0 (bb_auto.h), so the harness
 * cannot call it as a function: the taken case is expressed by leaving
 * r->pc = 0x01C7D8 (the ROM continues in Bb_01C7D0's loop there).
 *
 * Capture: F3_INJECT=01C818 F3_INJECT_AT=01B6E0 F3_INJECT_REGS=D7=00000108|
 * 00000100 F3_EXIT=01C7D8,01C82C F3_EXITPC=1 F3_INJECT_ABORT=1 F3_NOIRQ=1
 * F3_GFX=1 F3_SPR=1 F3_DPRAM=1, state P_play2500: 4/4 pairs, frame advance 0
 * (even pairs take the fall-through: text RAM + A5+0x344; odd pairs stop at
 * the bmi, which itself writes nothing, so those two pairs are weak).
 * Fix round 2: trap frame SR = 0x2700|CCR and stacked PC = opcode+4, and the
 * first row address reaches D0/A0 (movea.l d0,a0) for the 0x0EE180 movem save.
 * Fix (full-register check): the fall-through exit sits ON the 0x01C82C rts
 * (F3_EXITPC), so SP is entry + 2 and the rts pop is not modelled. */
#include "bb_auto.h"

/* 0x0EA2BC dispatcher for 0xA038: the column is at A6+0xC, the row at A6+0xE;
 * 0x0EE180 returns the text RAM address in D0 and in the A6-8 slot (same
 * model as bb_0012F4.c / bb_001268.c / bb_01C63A.c). */
static int trap_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t args_sp)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    /* trap SR: supervisor, IPL 7 as the F3 kernel runs its Line-A calls, with
     * the CCR the CPU has at the trap; the index word stores opcode+4 (the
     * dispatcher at 0x0EA2C8 has already rewritten the stacked PC). */
    wr16(m, r->a[7] + 0u, (uint16_t)(0x2700u | (r->sr & 0x00FFu)));
    wr32(m, r->a[7] + 2u, ret_pc + 2u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = 0x00000038u;                     /* trap code 0x38 */
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0EE180(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = args_sp;
    return 0;
}

/* ROM 0x01C93C: clear one text row pair: the 0x201 and 0x202 rows of the
 * column picked by the 0x64D4 table (index A5-0x8000, the screen mode) are
 * resolved through Line-A 0xA038; 0xE0 words of the first get 0xFFFF and the
 * second keeps only bits 8-15. Then the "message shown" byte A5+0x344 = 0. */
static int sub_1C93C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, a0, a1, args_sp;
    uint16_t d1;
    int i;

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x8000u);       /* 0x01C93C */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x0064D4u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x01C940 */
    r->d[0] = d0;
    push_word(m, r, 0x0201u);                                   /* 0x01C948 */
    push_word(m, r, (uint16_t)d0);                              /* 0x01C94C */
    args_sp = r->a[7];
    if (trap_a038(m, r, 0x0001C950u, args_sp) < 0)              /* 0x01C94E */
        return -1;
    r->a[7] = args_sp + 4u;                                     /* 0x01C952 adda.w #$4,a7 */
    a0 = r->d[0];                                               /* 0x01C956 movea.l d0,a0 */
    r->a[0] = a0;

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x8000u);       /* 0x01C958 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x0064D4u + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x01C95C */
    r->d[0] = d0;
    push_word(m, r, 0x0202u);                                   /* 0x01C964 */
    push_word(m, r, (uint16_t)d0);                              /* 0x01C968 */
    args_sp = r->a[7];
    if (trap_a038(m, r, 0x0001C96Cu, args_sp) < 0)              /* 0x01C96A */
        return -1;
    r->a[7] = args_sp + 4u;                                     /* 0x01C96E adda.w #$4,a7 */
    a1 = r->d[0];                                               /* 0x01C972 movea.l d0,a1 */

    d1 = 0x00DFu;                                               /* 0x01C974 move.w #$df,d1 */
    for (i = 0; i < 0xE0; i++) {
        wr16(m, a0, 0xFFFFu); a0 += 2u;                         /* 0x01C978 move.w #$ffff,(a0)+ */
        wr16(m, a1, (uint16_t)(rd16(m, a1) & 0xFE00u)); a1 += 2u; /* 0x01C97C andi.w #$fe00,(a1)+ */
        d1 = (uint16_t)(d1 - 1u);                               /* 0x01C980 dbra d1 */
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr8(m, a5 + 0x344u, 0u);                                    /* 0x01C984 clr.b $344(a5) */
    r->a[7] += 4u;                                              /* 0x01C988 rts */
    return 0;
}

int Bb_01C818(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d7;

    r->a[7] += 2u;                                     /* 0x01C818 addq.l #$2,a7 */
    d7 = (uint16_t)(r->d[7] + 0x0Cu);                  /* 0x01C81A addi.w #$c,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    if (((uint16_t)(d7 - 0x114u)) & 0x8000u) {         /* 0x01C81E cmpi.w #$114,d7
                                                          0x01C822 bmi.b 0x01C7D8 */
        /* Another row: the ROM jumps into Bb_01C7D0's loop body (0x01C7D8). */
        r->pc = 0x01C7D8u;
        return 0;
    }
    push_long(m, r, 0x0001C828u);                      /* 0x01C824 bsr.w 0x01C93C */
    if (sub_1C93C(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x344u, 0u);                           /* 0x01C828 clr.b $344(a5) */
    /* 0x01C82C rts: F3_EXITPC=1 stops the capture ON this rts, so its post SP is
     * entry + 2 (the addq only); the return-address pop is not modelled. */
    return 0;
}
