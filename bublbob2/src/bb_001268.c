/* ROM 0x001268: spawn the objects of one "wave/descriptor" set. The index in
 * A5-0x3276 picks a code pointer (0x12FC table), a count block (0x1A08C table)
 * and a byte parameter (0x1350 table); the pointer list at 0x130C holds one
 * (x,y) word pair per object group and ends with a null long. Each object is
 * an 0x20-byte record from A5-0x6BB8 (type 0x84, +4 = 0x1098, +0xE = the
 * parameter byte, +0x10/+0x12 = 0), one per count byte.
 *
 * The capture closes at the 0x1C87E call (0x0012D6); that tail is a timeout /
 * palette effect that yields through Line-A 0xA010, so it is not reached.
 *
 *   001268 jsr $1C93C (clear the two text rows, clears A5+0x344)
 *   00126E d0 = word A5-0x3276 ; a0 = *(long*)(0x12FC+d0*4) ; jsr $CFE6
 *   001280 a0 = 0x1A08C+d0*4 ; a1 = 0x130C ; a2 = A5-0x6BB8 ; d7 = byte 0x1350+d0
 *   00129A loop over the pointer list until a null long
 *
 * Fixed (full-register check): 0x001292 is move.b $1350(d0.w),d7 -- a byte move
 * that keeps bits 8-31 of D7 -- so D7 = (entry & 0xFFFFFF00) | param byte
 * (ended 0x00000028 instead of the capture's 0x0000FF28). */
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

/* ROM 0x01C93C: clear one text row pair through Line-A 0xA038 (rows 0x201 and
 * 0x202 of the column picked by the 0x64D4 table, index A5-0x8000): 0xE0
 * words of the first become 0xFFFF, the second keeps only bits 8-15. Then the
 * "message shown" byte A5+0x344 = 0. */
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
        wr16(m, a0, 0xFFFFu); a0 += 2u;                         /* 0x01C978 */
        wr16(m, a1, (uint16_t)(rd16(m, a1) & 0xFE00u)); a1 += 2u; /* 0x01C97C */
        d1 = (uint16_t)(d1 - 1u);                               /* 0x01C980 dbra d1 */
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    wr8(m, a5 + 0x344u, 0u);                                    /* 0x01C984 */
    r->a[7] += 4u;                                              /* 0x01C988 rts */
    return 0;
}

int Bb_001268(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2, a3;
    uint16_t d0, d1, d7;
    int d1_written = 0;

    push_long(m, r, 0x0000126Eu);               /* 0x001268 jsr $1c93c.l */
    if (sub_1C93C(m, r) < 0)
        return -1;

    d0 = rd16(m, a5 - 0x3276u);                 /* 0x00126E move.w -$3276(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a0 = rd32(m, 0x000012FCu + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x001272 */
    r->a[0] = a0;
    push_long(m, r, 0x00001280u);               /* 0x00127A jsr $cfe6.l */
    if (Bb_00CFE6(m, r) < 0)
        return -1;

    a0 = 0x0001A08Cu + (uint32_t)(int32_t)(int16_t)d0 * 4u; /* 0x001280 lea $1a08c(d0.w*4),a0 */
    r->a[0] = a0;
    a1 = 0x0000130Cu;                           /* 0x001288 movea.l #$130c,a1 */
    a2 = a5 - 0x6BB8u;                          /* 0x00128E lea -$6bb8(a5),a2 */
    d7 = (uint16_t)rd8(m, 0x00001350u + (uint32_t)(int32_t)(int16_t)d0);
    r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7;     /* 0x001292 move.b $1350(d0.w),d7 (byte op) */

    for (;;) {
        a3 = rd32(m, a1); a1 += 4u;             /* 0x00129A movea.l (a1)+,a3 */
        if (a3 == 0u)                           /* 0x00129C cmpa.l #0,a3 */
            break;
        d1 = 0u;                                /* 0x0012A4 moveq #0,d1 */
        r->d[1] = 0u;
        d1_written = 1;
        d1 = (uint16_t)((d1 & 0xFF00u) | rd8(m, a0)); a0 += 1u; /* 0x0012A6 move.b (a0)+,d1 */
        d1 = (uint16_t)((d1 & 0xFF00u) | (uint8_t)((d1 & 0xFFu) - 1u)); /* 0x0012A8 subq.b #1,d1 */
        for (;;) {
            wr8(m, a2, 0x84u);                  /* 0x0012AA move.b #$84,(a2) */
            wr16(m, a2 + 0x06u, rd16(m, a3)); a3 += 2u; /* 0x0012AE move.w (a3)+,$6(a2) */
            wr16(m, a2 + 0x0Au, rd16(m, a3)); a3 += 2u; /* 0x0012B2 move.w (a3)+,$a(a2) */
            wr16(m, a2 + 0x04u, 0x1098u);       /* 0x0012B6 */
            wr16(m, a2 + 0x10u, 0u);            /* 0x0012BC */
            wr16(m, a2 + 0x12u, 0u);            /* 0x0012C2 */
            wr8(m, a2 + 0x0Eu, (uint8_t)d7);    /* 0x0012C8 move.b d7,$e(a2) */
            a2 += 0x20u;                        /* 0x0012CC adda.w #$20,a2 */
            d1 = (uint16_t)(d1 - 1u);           /* 0x0012D0 dbra d1 */
            if (d1 == 0xFFFFu)
                break;
        }
    }
    if (d1_written)
        r->d[1] = (uint32_t)d1;                /* dbra ends at 0xFFFF */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[3] = a3;
    /* 0x0012D6 jsr $1C87E + 0x0012DC push $f0 + $A010 yield: the capture
     * closes here (that path yields across frames and is not translated). */
    return 0;
}
