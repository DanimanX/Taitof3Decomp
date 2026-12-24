/* ROM 0x0124EC: fighter air-state handler (state 5): run AI/input check 0x01243C when bit 7 of A2+0 is clear, test air-turn input at Y > 0x48, and tail-jump to 0x0058B8 or 0x01256C -> 0x005960. */
#include "kk_auto.h"

int Kk_0124EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int32_t d0l;

    if (r->pc == 0x0124F8u) goto L_0124F8;                           /* back from the call, which yielded */
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x0124EC..0x0124F2 btst.b #$7,$0(a2) ; bne.b $12504 */
        push_long(m, r, 0x000124F8u);                              /* 0x0124F4 jsr $1243c(pc) */
        if ((r->pc = 0x01243Cu, Kk_01243C(m, r)) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* yielded inside */
L_0124F8:
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x0124F8..0x0124FA tst.w d0 ; bpl.w $12384 */
            { r->pc = 0x012384u; return 0; }                                              /* exits to 0x012384 (stack untouched) */
        }
        wr16(m, a2 + 0x58u, 5u);                                   /* 0x0124FE move.w #$5,$58(a2) */
    }

    if ((int16_t)rd16(m, a2 + 8u) <= 0x0048) {                     /* 0x012504..0x01250A cmpi.w #$48,$8(a2) ; ble.b $12528 */
        return (r->pc = 0x0058B8u, Kk_0058B8(m, r));                                   /* 0x012528 jmp $58b8.w */
    }

    {
        uint8_t d0b = (uint8_t)(rd8(m, a2 + 1u) & 3u);             /* 0x01250C..0x012510 move.b $1(a2),d0 ; andi.b #$3,d0 */
        uint8_t d1b;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b == 0u) {                                           /* 0x012514 beq.b $12528 */
            return (r->pc = 0x0058B8u, Kk_0058B8(m, r));
        }
        d1b = (uint8_t)(((int8_t)(uint8_t)(~rd8(m, a2 + 0x67u)) >> 2) & 3); /* 0x012516..0x01251E */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b == 0u) {                                           /* 0x012522 beq.b $12528 */
            return (r->pc = 0x0058B8u, Kk_0058B8(m, r));
        }
        d1b &= d0b;                                                /* 0x012524 and.b d0,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
        if (d1b == 0u) {                                           /* 0x012526 bne.b $1256c */
            return (r->pc = 0x0058B8u, Kk_0058B8(m, r));
        }
    }

    wr16(m, a2 + 0x0Cu, rd16(m, a2 + 0x0Cu) ^ 0x0100u);            /* 0x01256C eori.w #$100,$c(a2) */
    if ((rd8(m, a2 + 3u) & 2u) != 0u) {                            /* 0x012572..0x012578 btst.b #$1,$3(a2) ; bne.b $125ec */
        return (r->pc = 0x005960u, Kk_005946(m, r));                                   /* 0x0125EC jmp $5960.w */
    }

    wr16(m, a2 + 0x58u, 0x0048u);                                  /* 0x01257A move.w #$48,$58(a2) */
    wr16(m, a2 + 0x5Au, 0x0063u);                                  /* 0x012580 move.w #$63,$5a(a2) */
    push_long(m, r, 0x0001258Au);                                  /* 0x012586 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01258A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01258E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x012592 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x012596 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01259A clr.w $62(a2) */

    while (rd8(m, r->a[4] + 6u) == 0u) {                           /* 0x01259E..0x0125A2 tst.b $6(a4) ; bne.b $125aa */
        push_long(m, r, 0x000125A8u);                              /* 0x0125A4 jsr $66de.w ; 0x0125A8 bra.b $1259e */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x0125A8 */
    }

    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x0125AA clr.w $a2(a2) */
    d0l = (int32_t)rd32(m, a2 + 0x48u);                            /* 0x0125AE move.l $48(a2),d0 */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x0125B2..0x0125B8 btst.b #$0,$c(a2) ; beq.b $125bc */
        d0l = -d0l;                                                /* 0x0125BA neg.l d0 */
    }
    r->d[0] = (uint32_t)d0l;
    wr32(m, a2 + 0x34u, (uint32_t)d0l);                            /* 0x0125BC move.l d0,$34(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x02u));           /* 0x0125C0 bset.b #$1,$3(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0125C6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                      /* 0x0125CA move.l $4c(a2),$3c(a2) */
    wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 1u));     /* 0x0125D0 subq.w #$1,$3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                      /* 0x0125D4 move.l $50(a2),$40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x0125DA move.w #$a,$10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x0125E0 move.w $20(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x0125E6 move.w #$30,$a8(a2) */
    return (r->pc = 0x005960u, Kk_005946(m, r));                                       /* 0x0125EC jmp $5960.w */
}
