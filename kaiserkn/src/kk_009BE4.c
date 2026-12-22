/* ROM 0x009BE4: palette viewer of the test menu: choose the palette row (up/down 0x10, left/right 2; 0 to 0x1FE). */
#include "kk_auto.h"

int Kk_009BE4(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[5] + 0x301Du) & 8u) != 0u) goto L_009BF4;       /* 0x009BE4 btst.b #$3, $301d(a5) ; 0x009BEA bne.b $9bf4 */
    wr16(m, r->a[5] + 0x27F4u, rd16(m, r->a[5] + 0x27F4u) + 0x10u);  /* 0x009BEC addi.w #$10, $27f4(a5) */
    goto L_009C1C;                                                   /* 0x009BF2 bra.b $9c1c */
L_009BF4:
    if ((rd8(m, r->a[5] + 0x301Du) & 4u) != 0u) goto L_009C04;       /* 0x009BF4 btst.b #$2, $301d(a5) ; 0x009BFA bne.b $9c04 */
    wr16(m, r->a[5] + 0x27F4u, rd16(m, r->a[5] + 0x27F4u) - 0x10u);  /* 0x009BFC subi.w #$10, $27f4(a5) */
    goto L_009C1C;                                                   /* 0x009C02 bra.b $9c1c */
L_009C04:
    if ((rd8(m, r->a[5] + 0x301Du) & 1u) != 0u) goto L_009C10;       /* 0x009C04 btst.b #$0, $301d(a5) ; 0x009C0A bne.b $9c10 */
    wr16(m, r->a[5] + 0x27F4u, rd16(m, r->a[5] + 0x27F4u) + 2u);     /* 0x009C0C addq.w #$2, $27f4(a5) */
L_009C10:
    if ((rd8(m, r->a[5] + 0x301Du) & 2u) != 0u) goto L_009C1C;       /* 0x009C10 btst.b #$1, $301d(a5) ; 0x009C16 bne.b $9c1c */
    wr16(m, r->a[5] + 0x27F4u, rd16(m, r->a[5] + 0x27F4u) - 2u);     /* 0x009C18 subq.w #$2, $27f4(a5) */
L_009C1C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27F4u));         /* 0x009C1C move.w $27f4(a5), d0 */
    if ((int16_t)r->d[0] >= 0) goto L_009C26;                        /* 0x009C20 bpl.b $9c26 */
    r->d[0] = set_word(r->d[0], 0x1FEu);                             /* 0x009C22 move.w #$1fe, d0 */
L_009C26:
    if ((int16_t)r->d[0] <= 0x1FE) goto L_009C2E;                    /* 0x009C26 cmpi.w #$1fe, d0 ; 0x009C2A ble.b $9c2e */
    r->d[0] = set_word(r->d[0], 0u);                                 /* 0x009C2C clr.w d0 */
L_009C2E:
    wr16(m, r->a[5] + 0x27F4u, (uint16_t)r->d[0]);                   /* 0x009C2E move.w d0, $27f4(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009C32 rts */
    r->a[7] += 4u;
    return 0;
}
