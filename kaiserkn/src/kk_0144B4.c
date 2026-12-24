/* ROM 0x0144B4: branch to 0x014176 if A2 bit 7 is clear (grounded), else play sounds 0xAD and 0x21 via 0x007C16, set anim 0x3A or 0x44 from A2+0x34, and tail-jump to 0x005CB4. */
#include "kk_auto.h"

int Kk_0144B4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x0144B4..0x0144B6 tst.b (a2) ; bpl.w $14176 */
        { r->pc = 0x014176u; return 0; }                                                  /* 0x0144B6 -> 0x014176 (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x0144BA movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x0144BE move.w #$ad,d0 */
    push_long(m, r, 0x000144C8u);                                  /* 0x0144C2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0144C8 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x0144CC movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0021u);                          /* 0x0144D0 move.w #$21,d0 */
    push_long(m, r, 0x000144DAu);                                  /* 0x0144D4 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0144DA movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x0144DE..0x0144E2 tst.l $34(a2) ; bne.b $144ee */
        wr16(m, a2 + 0x5Au, 0x003Au);                              /* 0x0144E4 move.w #$3a,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0044u);                              /* 0x0144EE move.w #$44,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x0144EA/0x0144F4 jmp $5cb4.w -> 0x005CB4 btst.b #$7,$0(a2) */
        /* 0x005CBA (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CBE bra.b $5cd6 */
}
