/* ROM 0x0A859E: per-frame object step for an armed enemy — while the hold flag at
 * 0x401F4A is clear it loads the three shot-parameter words at 0x401F3A..0x401F40
 * from A4+0x5C/0x46/0x4A and calls 0x393C twice (ids 0x37 and 0x38), plus 0x3E90
 * (id 0x0A) when bit 14 of the field at A4+0x5E is set; when the flag is set it
 * picks a handler from the 4-entry PC-relative long table at 0x0A864C indexed by
 * the phase word at 0x401F36 and stores it at A4+0x1C, then rebuilds the A4+0x20
 * pointer to A4+0x34.  Both exits re-arm the object (A4+0xC = 0x3FD8, flag-clear
 * path only) and finish through the 0x3FD8 handler chain. */
#include "ea_auto.h"

/* 0x003FD8 / 0x003FDE / 0x003FE4: the object's handler dispatch, each slot a
 * plain `jmp ([d16,a4])`; a tail jump pushes no return address, so the final
 * body's rts pops the caller's PC. */
static int tail_dispatch(const f3mem_t *m, f3regs_t *r, uint32_t t)
{
    const uint32_t a4 = r->a[4];

    for (int hop = 0; hop < 8; ++hop) {
        switch (t) {
        case 0x00003FD8u:                           /* 0x003FD8 jmp ([$10,a4]) */
            t = rd32(m, a4 + 0x10u);
            break;
        case 0x00003FDEu:                           /* 0x003FDE jmp ([$14,a4]) */
            t = rd32(m, a4 + 0x14u);
            break;
        case 0x00003FE4u:                           /* 0x003FE4 jmp ([$18,a4]) */
            t = rd32(m, a4 + 0x18u);
            break;
        case 0x00003FEAu:
            return Ea_003FEA(m, r);                 /* 0x003FEA bsr $3ff4 ; bra $3fb6 */
        case 0x00003FF4u:
            return Ea_003FF4(m, r);                 /* the sprite/physics body */
        default:
            return -1;                              /* handler not decompiled */
        }
    }
    return -1;
}

int Ea_0A859E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    if (rd16(m, a5 - 0x60B6u) == 0u) {             /* 0x0A859E tst.w ; 0x0A85A2 bne.w */
        d0 = rd32(m, a4 + 0x04u);                  /* 0x0A85A6 move.l $4(a4),d0 */
        if (d0 != 0u) {                            /* 0x0A85AA beq.b */
            r->a[0] = d0;                          /* 0x0A85AC movea.l d0,a0 */
            wr16(m, r->a[0] + 0x10u, 0u);          /* 0x0A85AE clr.w $10(a0) */
        }

        wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x5Cu));             /* 0x0A85B2 */
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                | (uint16_t)(rd16(m, a4 + 0x46u) + 0x10u);       /* 0x0A85B8..0x0A85BC addi.w #$10 */
        wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);               /* 0x0A85C0 */
        wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));             /* 0x0A85C4 */
        wr16(m, a5 - 0x60C2u, 0x0037u);                         /* 0x0A85CA */

        push_long(m, r, 0x0A85D6u);                /* 0x0A85D0 jsr $393c.l */
        if (Ea_00393C(m, r) != 0) return -1;

        wr16(m, a5 - 0x60C0u, rd16(m, a4 + 0x5Cu));             /* 0x0A85D6 */
        r->d[0] = (r->d[0] & 0xFFFF0000u)
                | (uint16_t)(rd16(m, a4 + 0x46u) + 0x10u);       /* 0x0A85DC..0x0A85E0 */
        wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);               /* 0x0A85E4 */
        wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));             /* 0x0A85E8 */
        wr16(m, a5 - 0x60C2u, 0x0038u);                         /* 0x0A85EE */

        push_long(m, r, 0x0A85FAu);                /* 0x0A85F4 jsr $393c.l */
        if (Ea_00393C(m, r) != 0) return -1;

        /* 0x0A85FA bftst $5e(a4){14:1}: bit 14 counted from the MSB of the
         * first byte of the operand -> bit 6 of the byte at A4+0x5F. */
        if ((rd8(m, a4 + 0x5Fu) & 0x02u) != 0u) {  /* 0x0A8600 beq.b */
            r->d[0] = (r->d[0] & 0xFFFF0000u)
                    | (uint16_t)(rd16(m, a4 + 0x46u) + 0x10u);   /* 0x0A8602..0x0A8606 */
            wr16(m, a5 - 0x60C6u, (uint16_t)r->d[0]);            /* 0x0A860A */
            wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x4Au));          /* 0x0A860E */
            wr16(m, a5 - 0x60C2u, 0x000Au);                      /* 0x0A8614 */

            push_long(m, r, 0x0A8620u);            /* 0x0A861A jsr $3e90.l */
            if (Ea_003E90(m, r) != 0) return -1;
        }

        wr32(m, a4 + 0x0Cu, 0x00003FD8u);          /* 0x0A8620 move.l #$3fd8,$c(a4) */
        return tail_dispatch(m, r, 0x00003FD8u);   /* 0x0A8628 jmp $3fd8.w */
    }

    /* 0x0A862C: held — fetch the handler pointer for the current phase. */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 - 0x60CAu);   /* 0x0A862C */
    /* 0x0A8630 move.l $a864c(pc,d0.w),d0 : ext word at 0x0A8632 (disp 0x1A,
     * D0.w index sign-extended, scale 4) -> table base 0x0A864C. */
    d0 = rd32(m, 0x0A864Cu
                 + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4));

    wr32(m, a4 + 0x1Cu, d0);                       /* 0x0A8638 move.l d0,$1c(a4) */
    r->d[0] = d0;
    r->a[0] = a4 + 0x34u;                          /* 0x0A863C lea $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x0A8640 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                       /* 0x0A8644 clr.w $44(a4) */
    return tail_dispatch(m, r, 0x00003FD8u);       /* 0x0A8648 jmp $3fd8.w */
}
