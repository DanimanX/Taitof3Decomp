/* ROM 0x000F96: repaint half of the 0x000F80 message-task body. 0x000F8C /
 * 0x000F92 fall through here when the second phase is armed (the long at
 * 0x00000340 != 0):
 *
 *   000F96  jsr $64fa.l                full-screen repaint
 *   000F9C  cmpi.l #$13c680,-$72b0(a5) A5-0x72B0 = 0x400D50, the frame counter
 *                                      incremented at 0x0007FA
 *   000FA4  bmi.w $a5c                 below 0x13C680 -> scheduler body 0x0A5C
 *   000FA8  clr.l -$72b0(a5)
 *   000FAC  bsr.w $1544                second-phase repaint body
 *   000FB0  bra.w $a5c
 *   000FB4  onwards is the next task body (not part of this chunk's flow).
 *
 * PREFIX ONLY: 0x0064FA ends in the Line-A $A010 task yield at 0x00CE3A (inside
 * 0x00CE12, the last call of the chain 0x0064FA -> 0x006554 / 0x01C63A /
 * 0x006480 / 0x01B3FE / 0x01B40A / 0x045DD2 / 0x00CE12), so the task is
 * suspended inside the jsr and the capture's post state is taken at that trap
 * in the same frame. 0x000F9C onwards (the counter check, 0x1544 and both jumps
 * into the endless scheduler body 0x0A5C) runs only after a later resume: no
 * capture reaches it yet, not counted. This chunk is therefore observationally
 * just "jsr $64fa" and the capture proves the repaint chain, not the tail.
 *
 * Capture: inj.py 000F96 P_play2500 01B6E0 N=3 MAXF=200 F3_NOIRQ=1
 * F3_EXIT=00CE3A F3_EXITPC=1 F3_INJECT_ABORT=1 -> 3/3 pairs, frame advance 0
 * for every pair, post PC 0x00CE3A, post SP 10 below the entry SP. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038: the column is at A6+0xC, the row at
 * A6+0xE; 0x0EE180 returns the text RAM address in D0 and in the A6-8 slot
 * (same model as bb_01C63A.c). */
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

/* 0x0EA2BC dispatcher for 0xA039: 0x0EE11C fills a line-RAM column from the
 * caller's frame (A6+0xC count, +0xE start line, +0x10 value, +0x12 section)
 * and does not touch the A6-8 slot, so D0 comes back unchanged. */
static int trap_a039(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t args_sp)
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
    r->d[0] = 0x00000039u;                     /* trap code 0x39 */
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0EE11C(m, r) < 0)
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

/* ROM 0x0EE1D4: fill the eight 0x100-word sections of 0x620000 with the
 * attribute word of the 0xEE298 table (section, value: 0xEE170 control bits
 * indexed by section) and draw the top/bottom lines of each section through
 * Line-A 0xA039 (0x0EE11C). */
static int sub_EE1D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x000EE298u, a1 = 0x00620000u;                /* 0x0EE1D4-0x0EE1D8 */
    uint16_t d0 = 7u, d1, d2, d3, d4;
    uint32_t args_sp;
    int i;

    for (;;) {
        d1 = rd16(m, a0); a0 += 2u;                             /* 0x0EE1E0 move.w (a0)+,d1 */
        d2 = rd16(m, a0); a0 += 2u;                             /* 0x0EE1E2 move.w (a0)+,d2 */
        d3 = rd16(m, 0x000EE170u + (uint32_t)(int32_t)(int16_t)d1 * 2u); /* 0x0EE1E4 */
        d3 = (uint16_t)(d3 | d2);                               /* 0x0EE1E8 or.w d2,d3 */
        d3 = (uint16_t)(d3 | 0x000Fu);                          /* 0x0EE1EA ori.w #$f,d3 */
        d4 = 0x00FFu;                                           /* 0x0EE1EE */
        for (i = 0; i < 0x100; i++) {                           /* 0x0EE1F2-0x0EE1F4 */
            wr16(m, a1, d3); a1 += 2u;
            d4 = (uint16_t)(d4 - 1u);
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
        r->a[0] = a0;
        r->a[1] = a1;

        push_word(m, r, d1);                                    /* 0x0EE1F8 */
        push_word(m, r, 0x000Fu);                               /* 0x0EE1FA */
        push_word(m, r, 0u);                                    /* 0x0EE1FE */
        push_word(m, r, 1u);                                    /* 0x0EE202 */
        args_sp = r->a[7];
        if (trap_a039(m, r, 0x0000EE20Au, args_sp) < 0)          /* 0x0EE206 */
            return -1;
        r->a[7] = args_sp + 8u;                                 /* 0x0EE20A addq.l #8,a7 */

        push_word(m, r, d1);                                    /* 0x0EE20C */
        push_word(m, r, d2);                                    /* 0x0EE20E */
        push_word(m, r, 1u);                                    /* 0x0EE210 */
        push_word(m, r, 0x00DFu);                               /* 0x0EE214 */
        args_sp = r->a[7];
        if (trap_a039(m, r, 0x0000EE21Cu, args_sp) < 0)          /* 0x0EE218 */
            return -1;
        r->a[7] = args_sp + 8u;                                 /* 0x0EE21C addq.l #8,a7 */

        d0 = (uint16_t)(d0 - 1u);                               /* 0x0EE21E dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                              /* 0x0EE222 rts */
    return 0;
}

/* ROM 0x00385A: clear 0x4000 longs at 0x630000 (above the gfx window).
 * d0-d1/a0 are saved and restored by the movem. */
static void sub_385A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0 = 0x00630000u;                    /* 0x00385A movem.l */
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0];
    uint16_t d0 = 0x3FFFu;
    int i;

    wr32(m, sp - 12u, sv_d0); wr32(m, sp - 8u, sv_d1); wr32(m, sp - 4u, sv_a0);
    for (i = 0; i < 0x4000; i++) {                              /* 0x003868-0x00386C */
        wr32(m, a0, 0u); a0 += 4u;                             /* 0x00386A move.l d1,(a0)+ */
        d0 = (uint16_t)(d0 - 1u);
    }
    r->d[0] = sv_d0;                                           /* 0x003870 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                                         /* 0x003874 rts */
}

/* ROM 0x01B416: clear 8 KiB of video RAM at 0x616000 (0x800 longs, the loop at
 * 0x01B420 shared with 0x01B3FE/0x01B40A). d0/a0 are saved and restored. */
static void sub_1B416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0 = 0x00616000u;                    /* 0x01B416 movem.l d0/a0 */
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];
    int i;

    wr32(m, sp - 8u, sv_d0); wr32(m, sp - 4u, sv_a0);
    for (i = 0; i < 0x800; i++) {                               /* 0x01B420-0x01B42A */
        wr32(m, a0, 0u); a0 += 4u;
    }
    r->d[0] = sv_d0;                                           /* 0x01B42E movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                                         /* 0x01B432 rts */
}

/* ROM 0x0064FA: full repaint of the text layers and the block map, up to the
 * $A010 yield at 0x00CE3A. */
static int sub_0064FA(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00006500u); if (sub_1C93C(m, r) < 0) return -1;      /* 0x0064FA */
    push_long(m, r, 0x00006506u); if (sub_EE1D4(m, r) < 0) return -1;      /* 0x006500 */
    push_long(m, r, 0x0000650Au); if (Bb_006554(m, r) < 0) return -1;      /* 0x006506 */
    push_long(m, r, 0x00006510u); if (Bb_01C63A(m, r) < 0) return -1;      /* 0x00650A */
    push_long(m, r, 0x00006514u); sub_385A(m, r);                          /* 0x006510 */
    push_long(m, r, 0x00006518u); if (Bb_006480(m, r) < 0) return -1;      /* 0x006514 */
    push_long(m, r, 0x0000651Eu); if (Bb_01B3FE(m, r) < 0) return -1;      /* 0x006518 */
    push_long(m, r, 0x00006524u); if (Bb_01B40A(m, r) < 0) return -1;      /* 0x00651E */
    push_long(m, r, 0x0000652Au); sub_1B416(m, r);                         /* 0x006524 */
    push_long(m, r, 0x00006530u); if (Bb_045DD2(m, r) < 0) return -1;      /* 0x00652A */
    push_long(m, r, 0x00006536u); if (Bb_00CE12(m, r) < 0) return -1;      /* 0x006530 */
    /* 0x006536 jsr $cf84.l (a bare rts) ; 0x00653C pea.l -$6bb8(a5) ;
     * 0x006540/0x006544 push 0x20, 0x28 ; 0x006548 jsr 0x1754C ;
     * 0x00654E adda.w #$8,a7 ; 0x006552 rts: no capture reaches them (the
     * $A010 inside 0x00CE12 suspends the task first). */
    return 0;
}

int Bb_000F96(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00000F9Cu);              /* 0x000F96 jsr $64fa.l */
    if (sub_0064FA(m, r) < 0)                  /* 0x0064FA repaint, up to 0x00CE3A */
        return -1;
    /* 0x000F9C cmpi.l #$13c680,-$72b0(a5) ; 0x000FA4 bmi.w $a5c ;
     * 0x000FA8 clr.l -$72b0(a5) ; 0x000FAC bsr.w $1544 ; 0x000FB0 bra.w $a5c:
     * no capture reaches them (the task suspends at 0x00CE3A first). */
    r->pc = 0x0000CE3Au;                       /* post PC of the capture */
    return 0;
}
