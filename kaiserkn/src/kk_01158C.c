/* ROM 0x01158C: tick fighter animation via Kk_0066DE, shift X-history buffer A2+0xC4..0xCE, and on completion clear state and exit to 0x0103D4. */
#include "kk_auto.h"

int Kk_01158C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;

    if (r->pc == 0x01159Au) goto L_01159A;                           /* back from the call, which yielded */
    wr8(m, a2 + 0x67u, 0xFFu);                                     /* 0x01158C move.b #$ff,$67(a2) */
    push_long(m, r, r->d[6]);                                      /* 0x011592 movem.l d6,-(a7) */
    push_long(m, r, 0x0001159Au);                                  /* 0x011596 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x01159A */

L_01159A:
    r->d[6] = rd32(m, r->a[7]);                                    /* 0x01159A movem.l (a7)+,d6 */
    r->a[7] += 4u;

    wr16(m, a2 + 0xCEu, rd16(m, a2 + 0xCCu));                      /* 0x01159E move.w $cc(a2),$ce(a2) */
    wr16(m, a2 + 0xCCu, rd16(m, a2 + 0xCAu));                      /* 0x0115A4 move.w $ca(a2),$cc(a2) */
    wr16(m, a2 + 0xCAu, rd16(m, a2 + 0xC8u));                      /* 0x0115AA move.w $c8(a2),$ca(a2) */
    wr16(m, a2 + 0xC8u, rd16(m, a2 + 0xC6u));                      /* 0x0115B0 move.w $c6(a2),$c8(a2) */
    wr16(m, a2 + 0xC6u, rd16(m, a2 + 0xC4u));                      /* 0x0115B6 move.w $c4(a2),$c6(a2) */
    wr16(m, a2 + 0xC4u, rd16(m, a2 + 4u));                         /* 0x0115BC move.w $4(a2),$c4(a2) */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] + 1u));         /* 0x0115C2 addq.w #$1,d6 */

    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x0115C4->0x0114F4..0x0114F8 tst.w $5e(a2) ; bne.w $115c8 */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x0115C8 clr.w $5e(a2) */
        wr16(m, a2 + 0xC4u, 0u);                                   /* 0x0115CC clr.w $c4(a2) */
        wr16(m, a2 + 0xC6u, 0u);                                   /* 0x0115D0 clr.w $c6(a2) */
        wr16(m, a2 + 0xC8u, 0u);                                   /* 0x0115D4 clr.w $c8(a2) */
        wr16(m, a2 + 0xCAu, 0u);                                   /* 0x0115D8 clr.w $ca(a2) */
        wr16(m, a2 + 0xCCu, 0u);                                   /* 0x0115DC clr.w $cc(a2) */
        wr16(m, a2 + 0xCEu, 0u);                                   /* 0x0115E0 clr.w $ce(a2) */
        a0 = rd32(m, a2 + 0xAAu);                                  /* 0x0115E4 movea.l $aa(a2),a0 */
        r->a[0] = a0;
        wr16(m, a0 + 0x0Au, 0u);                                   /* 0x0115E8 clr.w $a(a0) */
        { r->pc = 0x0103D4u; return 0; }                                                  /* 0x0115EC bra.w $103d4 (dispatcher, stack untouched) */
    }

    r->pc = (uint16_t)r->d[7] == 0u ? 0x011500u : 0x011516u;       /* 0x0114FC..0x0114FE tst.w d7 ; bne.b $11516 */
    return Kk_011500(m, r);                                        /* next frame of the rush: it comes back to 0x01158C */
}
