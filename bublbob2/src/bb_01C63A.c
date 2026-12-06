/* ROM 0x01C63A: clear the tile number of a 0xE0-word text row: Line-A 0xA038
 * (0x0EA2BC -> Bb_0EE180) returns the text RAM address of (column from the
 * 0x64D4 table indexed by A5-0x8000, row 0x200); every word there keeps only
 * its low byte and gets 0xA200. d0-d1/a0 are saved and restored.
 * Fixed (Codewhale, stack check): added the missing movem.l prologue save below SP (and the matching rts/stack accounting); Line-A frame: SR word and the PC the handler rewrites (0x0EA2CC) now match the ROM.
 */

#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038: the column is at A6+0xC, the row at
 * A6+0xE; the text RAM address comes back in D0 (and in the A6-8 slot). */
static int trap_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t args_sp)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, 0x2004u);          /* SR at the trap */
    wr32(m, r->a[7] + 2u, ret_pc + 2u);      /* 0x0EA2CC rewrites the PC */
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
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = args_sp;
    return 0;
}

static int s_01C63A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] + 0xCu, a5 = 0x408000u;
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0, args_sp;
    uint32_t d0w;

    /* 0x01C63A movem.l d0-d1/a0,-(a7) */
    r->a[7] = sp - 12u;
    /* 0x01C63E move.w #$df,d1 */
    d1 = (d1 & 0xFFFF0000u) | 0x00DFu;
    /* 0x01C642 move.w -$8000(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 - 0x8000u);
    d0w = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    /* 0x01C646 move.w $64d4(d0.w*2),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x64D4u + d0w * 2u);
    r->d[1] = d1;                              /* the dispatcher's callee 0x0EE180 saves D1 */
    /* 0x01C64E move.w #$200,-(a7) ; 0x01C652 move.w d0,-(a7) */
    push_word(m, r, 0x0200u);
    push_word(m, r, (uint16_t)d0);
    args_sp = r->a[7];
    /* 0x01C654 dc.w $a038 -> 0x0EA2BC Line-A handler */
    if (trap_a038(m, r, 0x0001C656u, args_sp) < 0)
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x01C658 adda.w #$4,a7 */
    a0 = r->d[0];                              /* 0x01C65C movea.l d0,a0 */
    for (;;) {
        /* 0x01C65E move.w (a0),d0 ; 0x01C660 andi.w #$ff,d0 ;
         * 0x01C664 ori.w #$a200,d0 ; 0x01C668 move.w d0,(a0)+ */
        d0 = (d0 & 0xFFFF0000u) | ((rd16(m, a0) & 0x00FFu) | 0xA200u);
        wr16(m, a0, (uint16_t)d0);
        a0 += 2u;
        /* 0x01C66A dbra d1,0x1C65E */
        d1 = ((d1 - 1u) & 0xFFFFu) | (d1 & 0xFFFF0000u);
        if ((d1 & 0xFFFFu) == 0xFFFFu)
            break;
    }
    /* 0x01C66E movem.l (a7)+,d0-d1/a0 ; 0x01C672 rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;
    return 0;
}

/* prologue/epilogue restore: the ROM saves d0-d1/a0 at entry (movem.l d0-d1/a0,-(a7))
 * and pops it before the rts; the body is s_01C63A (unchanged translation). */
int Bb_01C63A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    int rc;

    r->a[7] = sp0 - 0xCu;                    /* movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->a[0]);
    rc = s_01C63A(m, r);
    r->a[7] = sp0 + 4u;                     /* movem.l (a7)+ ; rts */
    return rc;
}
