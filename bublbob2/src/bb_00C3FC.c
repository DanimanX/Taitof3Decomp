/* ROM 0x00C3FC: clear the two text rows of the stage's message column
 * through 0x01C93C (0x201/0x202 of the column picked by the 0x64D4 table,
 * resolved with Line-A 0xA038), rebuild the stage's sprite/effect records
 * through 0x00C7A4, then yield the task for 2 frames through Line-A 0xA010
 * (0x0E9716). The capture closes at the trap (0x000C40A), with the two
 * argument words still on the stack. */
/* Fixed: D7 after the 0x00C7A4 call is 0x0000FFFF (moveq #3 + dbra d7). */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher for 0xA038: the column is at A6+0xC, the row at
 * A6+0xE; 0x0EE180 returns the text RAM address in D0 and in the A6-8 slot
 * (same model as bb_0012F4.c / bb_01C63A.c). */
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

int Bb_00C3FC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0000C402u);               /* 0x00C3FC jsr $1c93c.l */
    if (sub_1C93C(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000C406u);               /* 0x00C402 bsr.w $c7a4 */
    if (Bb_00C7A4(m, r) < 0)
        return -1;
    /* Bb_00C7A4's two moveq #3,d7 / dbra d7 loops leave D7 = 0x0000FFFF (the
     * moveq clears the high word); the src copy still ends them at 0xFFFFFFFF,
     * so state the value the ROM leaves here. */
    r->d[7] = 0x0000FFFFu;
    push_word(m, r, 2u);                        /* 0x00C406 move.w #$2,-(a7) */
    return 0;                                   /* 0x00C40A dc.w $a010: capture exit */
}
