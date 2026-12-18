/* ROM 0x054DB0: look up portrait/icon sprite coordinates from table 0x054E50 by A5+0x3222/0x322C/0x31D8 and submit via Kk_003E3C. */
#include "kk_auto.h"

int Kk_054DB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint32_t a0;
    int32_t off;
    uint16_t d0w, d5w;

    r->a[7] = sp - 24u;                                            /* 0x054DB0 movem.l d0-d5,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d4);
    wr32(m, r->a[7] + 20u, d5);

    off = (int32_t)(int16_t)rd16(m, a5 + 0x3222u) * 0x12;          /* 0x054DB4..0x054DB8 move.w $3222(a5),d0 ; muls.w #$12,d0 */
    a0 = 0x00054E50u + (uint32_t)(int32_t)(int16_t)off;            /* 0x054DBC..0x054DC2 lea.l $54e50.l,a0 ; adda.w d0,a0 */

    d0w = rd16(m, a0);                                             /* 0x054DC4 move.w (a0),d0 */
    if (d0w == 0u) {                                               /* 0x054DC6..0x054DC8 tst.w d0 ; bne.b $54dce */
        /* 0x054DCA move.w $31e4(a5),d0 */
        d0w = rd16(m, a5 + 0x31E4u);
    }

    a0 += 2u;                                                      /* 0x054DCE addq.w #$2,a0 */
    if ((int16_t)rd16(m, a5 + 0x322Cu) < 0) {                      /* 0x054DD0..0x054DD4 tst.w $322c(a5) ; bpl.b $54dd8 */
        a0 += 8u;                                                  /* 0x054DD6 addq.w #$8,a0 */
    }
    if ((rd8(m, a5 + 0x31D8u) & 1u) != 0u) {                       /* 0x054DD8..0x054DDE btst.b #$0,$31d8(a5) ; beq.b $54de2 */
        a0 += 4u;                                                  /* 0x054DE0 addq.w #$4,a0 */
    }

    r->a[0] = a0;
    r->d[0] = set_word((uint32_t)off, d0w);
    r->d[2] = set_word(d2, (uint16_t)rd8(m, a0));                  /* 0x054DE2..0x054DE6 clr.w d2 ; move.b (a0),d2 */
    r->d[3] = set_word(d3, (uint16_t)rd8(m, a0 + 1u));             /* 0x054DE4..0x054DE8 clr.w d3 ; move.b $1(a0),d3 */
    r->d[4] = 1u;                                                  /* 0x054DEC moveq #$1,d4 */
    d5w = (uint16_t)(rd16(m, a5 + 0x31D8u) + 0x0010u);             /* 0x054DEE..0x054DF2 move.w $31d8(a5),d5 ; addi.w #$10,d5 */
    r->d[5] = set_word(d5, d5w);

    push_long(m, r, 0x00054DFCu);                                  /* 0x054DF6 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x054DFC movem.l (a7)+,d0-d5 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;                                             /* 0x054E00 rts */
    return 0;
}
