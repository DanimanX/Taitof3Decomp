/* ROM 0x0159AE: guard on fighter flag bit 7 (A2+0, else branch to 0x0156CC), play sound effects 0xAE and 0x2A via Kk_007C16, set move id A2+0x5A to 0x37 or 0x41 depending on A2+0x34, and tail-jump to 0x005CCC. */
#include "kk_auto.h"

int Kk_0159AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x0159AE..0x0159B0 tst.b (a2) ; bpl.w $156cc */
        { r->pc = 0x0156CCu; return 0; }                                                  /* exits to 0x0156CC (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x0159B4 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x0159B8 move.w #$ae,d0 */
    push_long(m, r, 0x000159C2u);                                  /* 0x0159BC jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0159C2 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x0159C6 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x002Au);                          /* 0x0159CA move.w #$2a,d0 */
    push_long(m, r, 0x000159D4u);                                  /* 0x0159CE jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0159D4 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x0159D8..0x0159DC tst.l $34(a2) ; bne.b $159e8 */
        wr16(m, a2 + 0x5Au, 0x0037u);                              /* 0x0159DE move.w #$37,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0041u);                              /* 0x0159E8 move.w #$41,$5a(a2) */
    }
    { r->pc = 0x005CCCu; return 0; }                                                      /* 0x0159E4/0x0159EE jmp $5ccc.w (stack untouched) */
}
