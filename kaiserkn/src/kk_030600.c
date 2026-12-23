/* ROM 0x030606: also translated in this file (lines with its addresses) */
/* ROM 0x030600, 0x030606: CPU AI behaviour (pointer tables 0x030514, 0x0BE0EA..): while one of the opponent's
   projectiles (A3+0x2C / A3+0x30, word at +1 negative) is active, hold still (clear A2+0x58 when A2+1 has
   bits 0-1 set, A2+0x67 = 0xFF) and wait a frame in 0x02A8A2; when none is active go back to the AI
   dispatcher 0x02FDDE. Task segments: entry 0x030600 and the resume point 0x030630 after 0x02A8A2.
   0x030606 is Ghidra's bogus entry on the outer-displacement word of the tst.w ([$2c,a3],$1) at 0x030600
   (covered here). */
#include "kk_auto.h"

int Kk_030600(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3];
    uint8_t b;

    switch (r->pc) {
    case 0x030600u: goto L_030600;
    case 0x030630u: goto L_030600;                                 /* 0x030630 bra.b $30600 */
    default: return -1;
    }

L_030600:
    if ((rd16(m, rd32(m, a3 + 0x2Cu) + 1u) & 0x8000u) == 0u &&     /* 0x030600 tst.w ([$2c,a3],$1) ; 0x030608 bmi.b $30616 */
        (rd16(m, rd32(m, a3 + 0x30u) + 1u) & 0x8000u) == 0u) {     /* 0x03060A tst.w ([$30,a3],$1) ; 0x030612 bpl.w $2fdde */
        r->pc = 0x02FDDEu;
        return 0;
    }
    b = (uint8_t)(rd8(m, a2 + 1u) & 3u);                           /* 0x030616 move.b $1(a2),d0 ; 0x03061A andi.b #$3,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u)                                                   /* 0x03061E beq.b $30624 */
        wr16(m, a2 + 0x58u, 0u);                                   /* 0x030620 clr.w $58(a2) */
    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x030624 st.b $67(a2) */
    push_long(m, r, 0x00030630u);                                  /* 0x03062A jsr $2a8a2.l */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
