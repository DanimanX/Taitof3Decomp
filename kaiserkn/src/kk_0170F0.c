/* ROM 0x0170F0: if bit 7 of (A2) is clear branch to 0x016E24; else play SFX 0xAD via Kk_007C16, set A2+0x5A to 0x35 (if A2+0x34==0) or 0x3F (otherwise), and jump to 0x005CB4. */
#include "kk_auto.h"

int Kk_0170F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x0170F0 tst.b (a2) / 0x0170F2 bpl.w $16e24 */
        r->pc = 0x016E24u;
        return 0;                                                  /* 0x016E24 (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x0170F6 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x0170FA move.w #$ad, d0 */
    push_long(m, r, 0x00017104u);                                  /* 0x0170FE jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x017104 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x017108 tst.l $34(a2) / 0x01710C bne.b $17118 */
        wr16(m, a2 + 0x5Au, 0x0035u);                              /* 0x01710E move.w #$35, $5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x003Fu);                              /* 0x017118 move.w #$3f, $5a(a2) */
    }
    { r->pc = 0x005CB4u; return 0; }                                                      /* 0x017114 / 0x01711E jmp $5cb4.w (stack untouched) */
}
