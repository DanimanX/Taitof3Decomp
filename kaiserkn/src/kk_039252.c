/* ROM 0x039252: wait until the opponent is down (A3+0x5A = 0xF), go to its side and attack; back to 0x038EBA */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_039252(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x039264u: goto L_039264;
    case 0x039280u: goto L_039280;
    case 0x03929Au: goto L_03929A;
    case 0x0392AAu: goto L_0392AA;
    case 0x0392BAu: goto L_0392BA;
    case 0x0392D8u: goto L_0392D8;
    default: goto L_039252;
    }

L_039252:
    if (rd16(m, r->a[3] + 0x5Au) == 0xFu) goto L_039266;               /* 0x039252 cmpi.w #$f, $5a(a3); 0x039258 beq.b $39266 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03925A clr.w $58(a2) */
    push_long(m, r, 0x039264u);                                        /* 0x03925E jsr $2a8a2.l */
    return (r->pc = 0x02A8A2u, Kk_02A8A2(m, r));
L_039264:
    goto L_039252;                                                     /* 0x039264 bra.b $39252 */
L_039266:
    push_long(m, r, 0x03926Cu);                                        /* 0x039266 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_03929E;                        /* 0x03926C beq.b $3929e */
    if ((int16_t)r->d[2] >= 0x78) {                                    /* 0x03926E cmpi.w #$78, d2; 0x039272 blt.b $39280 */
        r->d[0] = 0x1000080u;                                          /* 0x039274 move.l #$1000080, d0 */
        push_long(m, r, 0x039280u);                                    /* 0x03927A jsr $2ac2e.l */
        if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
        if (r->pc == 0x000A86u) return 0;
        r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
    }
L_039280:
    if (rd16(m, r->a[3] + 0x5Au) != 0xFu) return leave(r, 0x038EBAu);  /* 0x039280 cmpi.w #$f, $5a(a3); 0x039286 bne.w $38eba */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x03928A move.b #$fb, d0 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x03928E swap d0 */
    r->d[0] = set_word(r->d[0], 0x17u);                                /* 0x039290 move.w #$17, d0 */
    push_long(m, r, 0x03929Au);                                        /* 0x039294 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_03929A:
    return leave(r, 0x038EBAu);                                        /* 0x03929A bra.w $38eba */
L_03929E:
    r->d[0] = 0x1000044u;                                              /* 0x03929E move.l #$1000044, d0 */
    push_long(m, r, 0x0392AAu);                                        /* 0x0392A4 jsr $2ac2e.l */
    if ((r->pc = 0x02AC2Eu, Kk_02AC2E(m, r)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0392AA:
    if ((r->d[6] & 0x4000000u) == 0u) goto L_0392BC;                   /* 0x0392AA btst.b #$1a, d6; 0x0392AE beq.b $392bc */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0392B0 clr.w $58(a2) */
    push_long(m, r, 0x0392BAu);                                        /* 0x0392B4 jsr $2a8a2.l */
    return (r->pc = 0x02A8A2u, Kk_02A8A2(m, r));
L_0392BA:
    goto L_0392AA;                                                     /* 0x0392BA bra.b $392aa */
L_0392BC:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x0392BC move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x0392C0 btst.b #$0, $c(a2); 0x0392C6 beq.b $392cc */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x0392C8 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0392CC swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x0392CE move.w #$9, d0 */
    push_long(m, r, 0x0392D8u);                                        /* 0x0392D2 jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0392D8:
    return leave(r, 0x038EBAu);                                        /* 0x0392D8 bra.w $38eba */
}
