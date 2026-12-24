/* ROM 0x01C226: branch to 0x01BF96 if A2 bit 7 is clear (grounded), else play sounds 0x6A and 0xAE via 0x007C16, set anim 0x3B or 0x45 from A2+0x34, and tail-jump to 0x005CC0. */
#include "kk_auto.h"

int Kk_01C226(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) {                                 /* 0x01C226..0x01C228 tst.b (a2) ; bpl.w $1bf96 */
        { r->pc = 0x01BF96u; return 0; }                                                  /* 0x01C228 -> 0x01BF96 (stack untouched) */
    }

    push_long(m, r, r->d[0]);                                      /* 0x01C22C movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x006Au);                          /* 0x01C230 move.w #$6a,d0 */
    push_long(m, r, 0x0001C23Au);                                  /* 0x01C234 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01C23A movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x01C23E movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x01C242 move.w #$ae,d0 */
    push_long(m, r, 0x0001C24Cu);                                  /* 0x01C246 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01C24C movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x01C250..0x01C254 tst.l $34(a2) ; bne.b $1c260 */
        wr16(m, a2 + 0x5Au, 0x003Bu);                              /* 0x01C256 move.w #$3b,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0045u);                              /* 0x01C260 move.w #$45,$5a(a2) */
    }

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x01C25C/0x01C266 jmp $5cc0.w -> 0x005CC0 btst.b #$7,$0(a2) */
        /* 0x005CC6 (not counted: impossible, bit 7 of (A2) was tested as set at the entry and nothing clears it) */
        return -1;
    }
    return (r->pc = 0x005CD6u, Kk_005CD6(m, r));                                       /* 0x005CCA bra.b $5cd6 */
}
