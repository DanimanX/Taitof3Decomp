/* ROM 0x01C724: fill a text row from a word script: Line-A 0xA038 (0x0EA2BC
 * -> Bb_0EE180) returns the text RAM address of (column from the 0x64D4 table
 * indexed by A5-0x8000, row *(SP+0x1C)); then words are copied from *(SP+0x18)
 * to the row: each run is (count, value...) with count 0 ending the copy.
 * d0-d2/a0-a1 are saved and restored. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038: the column is at A6+0xC, the row at
 * A6+0xE; the text RAM address comes back in D0 (and in the A6-8 slot). */
static int trap_a038(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t args_sp)
{
    uint32_t sv_a6 = r->a[6], frame;

    r->a[7] -= 8u;                             /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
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
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = args_sp;
    return 0;
}

int Bb_01C724(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = 0x408000u;
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], a0, a1, args_sp;
    uint32_t d0w;

    /* 0x01C724 movem.l d0-d2/a0-a1,-(a7) */
    r->a[7] = sp - 20u;
    /* 0x01C728 move.w -$8000(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a5 - 0x8000u);
    d0w = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;
    /* 0x01C72C move.w $64d4(d0.w*2),d0 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, 0x64D4u + d0w * 2u);
    /* 0x01C734 movea.l $18(a7),a1 ; 0x01C738 move.w $1c(a7),d1 */
    a1 = rd32(m, sp + 4u);
    d1 = (d1 & 0xFFFF0000u) | rd16(m, sp + 8u);
    /* 0x01C73C move.w d1,-(a7) ; 0x01C73E move.w d0,-(a7) */
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d0);
    args_sp = r->a[7];
    /* 0x01C740 dc.w $a038 -> 0x0EA2BC Line-A handler */
    if (trap_a038(m, r, 0x0001C742u, args_sp) < 0)
        return -1;
    r->a[7] = args_sp + 4u;                    /* 0x01C744 adda.w #$4,a7 */
    a0 = r->d[0];                              /* 0x01C748 movea.l d0,a0 */
    for (;;) {
        /* 0x01C74A move.w (a1)+,d1 ; 0x01C74C beq.b 0x1C75A */
        d1 = rd16(m, a1);
        a1 += 2u;
        if ((d1 & 0xFFFFu) == 0u)
            break;
        /* 0x01C74E subq.w #$1,d1 ; 0x01C750 move.w (a1)+,d2 */
        d1 = (d1 - 1u) & 0xFFFFu;
        d2 = rd16(m, a1);
        a1 += 2u;
        for (;;) {
            /* 0x01C752 move.w d2,(a0)+ */
            wr16(m, a0, (uint16_t)d2);
            a0 += 2u;
            /* 0x01C754 dbra d1,0x1C752 */
            d1 = (d1 - 1u) & 0xFFFFu;
            if (d1 == 0xFFFFu)
                break;
        }
        /* 0x01C758 bra.b 0x1C74A */
    }
    /* 0x01C75A movem.l (a7)+,d0-d2/a0-a1 ; 0x01C75E rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;
    return 0;
}
