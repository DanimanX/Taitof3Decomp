/* ROM 0x0312BC: fighter AI distance/flag dispatch: branch to 0x030FBC or yield via 0x000A86 through 0x02AA3C (D2<0x68), 0x02AB66 (0x68<=D2<=0xB0), or 0x02A8A2 (D2>0xB0 with D6 bit 26 set). */
#include "kk_auto.h"

int Kk_0312BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d2w = (uint16_t)r->d[2];

    if (r->pc != 0x000312BCu) {
        return -1;
    }

    if (d2w > 0x00B0u) {                                           /* 0x0312BC..0x0312C0 cmpi.w #$b0, d2 ; bhi.w $312f8 */
        goto L_0312F8;
    }
    if (d2w < 0x0068u) {                                           /* 0x0312C4..0x0312C8 cmpi.w #$68, d2 ; bcs.b $312cc */
        r->d[0] = set_word(r->d[0], 0x0006u);                      /* 0x0312CC move.w #$6, d0 */
        push_long(m, r, 0x000312D6u);                              /* 0x0312D0 jsr $2aa3c.l */
        /* Inline ROM 0x02AA3C -> 0x02AA22 -> 0x02A8A2 -> 0x000A86 */
        push_long(m, r, 0x0002AA40u);                              /* 0x02AA3C jsr $2aa22(pc) */
        wr16(m, a2 + 0x58u, (uint16_t)r->d[0]);                    /* 0x02AA22 move.w d0, $58(a2) */
        r->d[1] = 0x00000007u;                                     /* 0x02AA26..0x02AA28 moveq #8, d1 ; subq.w #1, d1 */
        push_long(m, r, 0x0002AA32u);                              /* 0x02AA2E jsr $2a8a2(pc) */
        push_word(m, r, 0x0001u);                                  /* 0x02A8A2 move.w #$1, -(a7) */
        push_long(m, r, 0x0002A8AAu);                              /* 0x02A8A6 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x0312DA clr.w $58(a2) */
    r->d[0] = set_word(r->d[0], 0x0008u);                          /* 0x0312DE move.w #$8, d0 */
    push_long(m, r, 0x000312E8u);                                  /* 0x0312E2 jsr $2ab66.l */
    /* Inline ROM 0x02AB66 -> 0x02A8A2 -> 0x000A86 */
    wr16(m, a2 + 0x58u, 0x0002u);                                  /* 0x02AB66 move.w #$2, $58(a2) */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                /* 0x02AB6C move.w d0, d1 */
    push_long(m, r, 0x0002AB7Cu);                                  /* 0x02AB78 jsr $2a8a2(pc) */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_0312F8:
    if ((r->d[6] & (1u << 26)) == 0u) {                            /* 0x0312F8..0x0312FC btst.b #$1a, d6 ; beq.w $30fbc */
        r->pc = 0x00030FBCu;
        return 0;
    }
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x031300 clr.w $58(a2) */
    push_long(m, r, 0x0003130Au);                                  /* 0x031304 jsr $2a8a2.l */
    /* Inline ROM 0x02A8A2 -> 0x000A86 */
    push_word(m, r, 0x0001u);                                      /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
