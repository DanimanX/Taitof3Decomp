/* ROM 0x172698: fill $18(a7) 16-bit tile words at destination $10(a7).  Each
 * word is the sign-extended base word $1c(a7) shifted left 9, plus 0x18 for
 * every whole 8-pixel unit of the amount $14(a7); the trailing cells that run
 * past that budget get 0x10 plus the low 3 bits of the amount (once only).
 * Returns the first byte past the run in D0 (and A0); A1 holds the run start.
 *
 *   172698  movem.l d2-d4,-(a7)          frame = SP-12, D2 at +0, D3 +4, D4 +8
 *   17269C  a0 = $10(a7) dest ; d0 = $14(a7) amount
 *   1726A4  bpl 0x1726A8 ; addq.l #7,d0  (only a negative amount rounds up)
 *   1726A8  asr.l #3,d0 ; d4 = d0        whole-8px cell budget
 *   1726AC  d3 = 7 & amount ; a1 = a0 ; d2 = 1
 *   1726B6  bra 0x1726E6                 count tested before the first cell
 *   1726E6  cmp.l $18(a7),d2 ; ble 0x1726B8     (d2 <= count, signed)
 *   1726B8  subq.l #1,d4 ; bmi 0x1726CE  (budget spent -> partial cell)
 *   1726BC      full:    d0 = sext.w $1c(a7)<<9 ; d1 = 9 ; addi.w #$18 ; (a0).w
 *   1726CC      bra 0x1726E2
 *   1726CE      partial: d0 = sext.w $1c(a7)<<9 ; d1 = 9 ; add.l d3,d0 ;
 *                        addi.w #$10 ; (a0).w ; d3 = 0
 *   1726E2  a0 += 2 ; d2++ ; loop
 *   1726EC  d0 = a0 ; movem.l (a7)+,d2-d4 ; rts
 *
 * D2-D4 are restored from the frame (unchanged), A1 = run start, D1 = 9 once a
 * cell has been written, D0 = A0 = first byte past the run.  The routine is a
 * leaf (no jsr/trap), so one segment (entry -> rts) covers all of it; the
 * capture is injected with F3_NOIRQ=1 so no VBlank lands mid-call. */
#include "ea_auto.h"

int Ea_172698(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                 /* entry SP: return address at (sp) */
    uint32_t frame = sp - 12u;             /* SP after the d2-d4 save */
    uint32_t a0, a1, d0, d1, d2, d3, d4;
    uint32_t amount, count, base;

    /* 0x172698 movem.l d2-d4,-(a7) */
    r->a[7] = frame;
    wr32(m, frame + 0u, r->d[2]);
    wr32(m, frame + 4u, r->d[3]);
    wr32(m, frame + 8u, r->d[4]);

    a0     = rd32(m, frame + 0x10u);       /* 0x17269C movea.l $10(a7),a0 (dest) */
    amount = rd32(m, frame + 0x14u);       /* 0x1726A0 move.l $14(a7),d0 */
    count  = rd32(m, frame + 0x18u);       /* 0x1726E6 cmp.l $18(a7),d2 */
    base   = rd16(m, frame + 0x1Cu);       /* 0x1726BC/0x1726CE move.w $1c(a7) (a word) */

    d0 = amount;
    if (d0 & 0x80000000u)                  /* 0x1726A4 bpl.b 0x1726A8 */
        d0 += 7u;                          /* 0x1726A6 addq.l #$7,d0 */
    d0 = (uint32_t)((int32_t)d0 >> 3);     /* 0x1726A8 asr.l #$3,d0 */
    d4 = d0;                               /* 0x1726AA move.l d0,d4 */
    d3 = 7u & amount;                      /* 0x1726AC moveq #7,d3 ; 0x1726AE and.l */
    a1 = a0;                               /* 0x1726B2 movea.l a0,a1 */
    d2 = 1u;                               /* 0x1726B4 moveq #$1,d2 */
    d1 = r->d[1];                          /* untouched until a cell is written */

    /* 0x1726B6 bra.b 0x1726E6: the count is tested before the first cell */
    while ((int32_t)d2 <= (int32_t)count) {          /* 0x1726E6 cmp.l ; 0x1726EA ble */
        d4 -= 1u;                                    /* 0x1726B8 subq.l #$1,d4 */
        d1 = 9u;                                     /* 0x1726C2 / 0x1726D4 moveq #$9,d1 */
        d0 = ((uint32_t)(int32_t)(int16_t)base) << 9; /* ext.l d0 + lsl.l d1,d0 */
        if (d4 & 0x80000000u) {                      /* 0x1726BA bmi.b 0x1726CE */
            /* 0x1726CE partial cell: tile<<9 + (amount & 7) + 0x10 */
            d0 += d3;                                /* 0x1726D8 add.l d3,d0 */
            d0 = (d0 & 0xFFFF0000u)                  /* 0x1726DA addi.w #$10,d0 */
               | ((d0 + 0x0010u) & 0xFFFFu);
            wr16(m, a0, (uint16_t)d0);               /* 0x1726DE move.w d0,(a0) */
            d3 = 0u;                                 /* 0x1726E0 moveq #$0,d3 */
        } else {
            /* 0x1726BC full 8-pixel cell: tile<<9 + 0x18 */
            d0 = (d0 & 0xFFFF0000u)                  /* 0x1726C6 addi.w #$18,d0 */
               | ((d0 + 0x0018u) & 0xFFFFu);
            wr16(m, a0, (uint16_t)d0);               /* 0x1726CA move.w d0,(a0) */
        }                                            /* 0x1726CC bra.b 0x1726E2 */
        a0 += 2u;                                    /* 0x1726E2 addq.l #$2,a0 */
        d2 += 1u;                                    /* 0x1726E4 addq.l #$1,d2 */
    }

    r->d[0] = a0;                          /* 0x1726EC move.l a0,d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;

    r->d[2] = rd32(m, frame + 0u);         /* 0x1726EE movem.l (a7)+,d2-d4 */
    r->d[3] = rd32(m, frame + 4u);
    r->d[4] = rd32(m, frame + 8u);
    r->pc = rd32(m, sp);                   /* 0x1726F2 rts pops the return PC */
    r->a[7] = sp + 4u;
    return 0;
}
