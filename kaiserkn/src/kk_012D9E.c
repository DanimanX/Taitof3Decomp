/* ROM 0x012D9E: fighter state handler; if (A2)<0 play SFX 0xB2 and 0x04, set move 0x3B (or 0x45 if A2+0x34!=0), tail-jump to 0x005CC0; else tail-jump to 0x012B32. */
#include "kk_auto.h"

int Kk_012D9E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x012D9E..0x012DA0 tst.b (a2) ; bpl.w $12b32 */
        /* 0x012B32 (not run in this copy, not counted here: validated in another file) */
        r->pc = 0x00012B32u;
        return 0;
    }

    push_long(m, r, r->d[0]);                                      /* 0x012DA4 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B2u);                          /* 0x012DA8 move.w #$b2,d0 */
    push_long(m, r, 0x00012DB2u);                                  /* 0x012DAC jsr $7c16.l */
    if (Kk_007C16(m, r) != 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x012DB2 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x012DB6 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0004u);                          /* 0x012DBA move.w #$4,d0 */
    push_long(m, r, 0x00012DC4u);                                  /* 0x012DBE jsr $7c16.l */
    if (Kk_007C16(m, r) != 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x012DC4 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x012DC8..0x012DCC tst.l $34(a2) ; bne.b $12dd8 */
        wr16(m, a2 + 0x5Au, 0x003Bu);                              /* 0x012DCE move.w #$3b,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0045u);                              /* 0x012DD8 move.w #$45,$5a(a2) */
    }

    r->pc = 0x00005CC0u;                                           /* 0x012DD4/0x012DDE jmp $5cc0.w */
    return 0;
}
