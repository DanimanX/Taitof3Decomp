/* ROM 0x015B7A: fighter special/normal move transition handler; checks input motions via 0x007864/0x00786A, plays SFX 0xAE, checks distance via 0x007722, and enters 0x015E06 (<=0x58) or 0x015D30 (>0x58). */
#include "kk_auto.h"

static int s_play_sfx_015B7A(const f3mem_t *m, f3regs_t *r, uint16_t sfx, uint32_t ret_pc)
{
    push_long(m, r, r->d[0]);                                      /* movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], sfx);                              /* move.w #sfx, d0 */
    push_long(m, r, ret_pc);                                       /* jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* movem.l (a7)+, d0 */
    r->a[7] += 4u;
    return 0;
}

int Kk_015B7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x015E7Cu) goto L_015E42;                         /* back from the wait in 0x015E78 ; 0x015E7C bra.b $15e42 */

    r->d[0] = set_word(r->d[0], 0x0046u);                          /* 0x015B7A move.w #$46, d0 */
    push_long(m, r, 0x00015B82u);                                  /* 0x015B7E jsr $7864.w */
    if (Kk_007864(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015B82..0x015B84 tst.w d0 ; bpl.w $169a6 */
        r->pc = 0x0169A6u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0064u);                          /* 0x015B88 move.w #$64, d0 */
    push_long(m, r, 0x00015B90u);                                  /* 0x015B8C jsr $786a.w */
    if (Kk_00786A(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015B90..0x015B92 tst.w d0 ; bpl.w $16802 */
        r->pc = 0x016802u;
        return 0;
    }

    if (s_play_sfx_015B7A(m, r, 0x00AEu, 0x00015BA4u) < 0) {       /* 0x015B96..0x015BA4 */
        return -1;
    }
    push_long(m, r, 0x00015BACu);                                  /* 0x015BA8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x00015BB0u);                                  /* 0x015BAC jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0058) {                     /* 0x015BB0..0x015BB4 cmpi.w #$58, d0 ; ble.b $15bd2 */
        if (s_play_sfx_015B7A(m, r, 0x0029u, 0x00015BC4u) < 0) {   /* 0x015BB6..0x015BC4 */
            return -1;
        }
        wr16(m, a2 + 0x5Au, 0x0028u);                              /* 0x015BC8 move.w #$28, $5a(a2) */
        r->pc = 0x00015D30u;                                       /* 0x015BCE bra.w $15d30 (the shared run of these attacks) */
        return 0;
    }

    if (s_play_sfx_015B7A(m, r, 0x002Au, 0x00015BE0u) < 0) {       /* 0x015BD2..0x015BE0 */
        return -1;
    }
    wr16(m, a2 + 0x5Au, 0x001Eu);                                  /* 0x015BE4 move.w #$1e, $5a(a2) */
    r->d[7] = 0x00050000u;                                         /* 0x015BEA move.l #$50000, d7 */

    /* 0x015BF0 bra.w $15e06 */
    push_long(m, r, 0x00015E0Au);                                  /* 0x015E06 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr16(m, a2 + 0x08u, 0x0001u);                                  /* 0x015E0A move.w #$1, $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x015E10 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x015E14 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, r->d[7]);                                  /* 0x015E18 move.l d7, $3c(a2) */
    wr32(m, a2 + 0x40u, 0xFFFFC000u);                              /* 0x015E1C move.l #$ffffc000, $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x015E24 move.w #$b, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x015E2A move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x015E30 move.w #$30, $a8(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x015E36 clr.w $62(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x015E3A clr.w $54(a2) */
    push_long(m, r, 0x00015E42u);                                  /* 0x015E3E jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

L_015E42:
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x015E42..0x015E46 tst.w $5e(a2) ; bne.b $15e7e */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x015E7E clr.w $5e(a2) */
        r->pc = 0x000153A4u;                                       /* 0x015E82 bra.w $153a4 */
        return 0;
    }

    if ((int32_t)rd32(m, a2 + 8u) <= 0) {                          /* 0x015E48 tst.l $8(a2) ; 0x015E4C bgt.b $15e78 */
        r->a[4] += 0x10u;                                          /* 0x015E4E lea.l $10(a4), a4 */
        wr16(m, a2 + 0x62u, 0u);                                   /* 0x015E52 clr.w $62(a2) */
        wr32(m, a2 + 0x34u, 0u);                                   /* 0x015E56 clr.l $34(a2) */
        wr32(m, a2 + 0x3Cu, 0u);                                   /* 0x015E5A clr.l $3c(a2) */
        wr32(m, a2 + 0x40u, 0u);                                   /* 0x015E5E clr.l $40(a2) */
        wr16(m, a2 + 0xA8u, 0u);                                   /* 0x015E62 clr.w $a8(a2) */
        if (s_play_sfx_015B7A(m, r, 0x0096u, 0x00015E74u) < 0) {   /* 0x015E66 movem.l d0, -(a7) ; 0x015E6A move.w #$96, d0 ; 0x015E6E jsr $7c16.l ; 0x015E74 movem.l (a7)+, d0 */
            return -1;
        }
    }
    push_long(m, r, 0x00015E7Cu);                                  /* 0x015E78 jsr $66de.w */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    goto L_015E42;
}
