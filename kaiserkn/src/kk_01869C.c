/* ROM 0x01869C, 0x0186A0: fighter command handler, case 10 of the word jump table at 0x0183E2 (near copy of 0x015666): if bit 7 of A2+0 is set, 0x0189B0 plays sounds 0xAE and 0x50, picks animation 0x40 (A2+0x34 != 0) or 0x36, and tail-jumps to 0x005CC0; else check AI via Kk_006A32, cancel to 0x0183D4 if A2+1 bit 5 is set, otherwise play sounds 0xAE and 0x50, face opponent (0x0076F0), pick animation 0x22 or 0x18 by forward distance > 0x55 (0x007722), and tail-jump to 0x005B76. Ghidra's entry 0x0186A0 is the displacement word of the btst at 0x01869C. */
#include "kk_auto.h"

/* 0x005CC0..0x005CEE (shared airborne-attack init, reached by jmp $5cc0.w): bit 7 of A2+0 is set on this path,
 * so 0x005CD6 inits the state via Kk_0066D0 and waits in Kk_0066DE. */
static int sKk_005CC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x005CC0..0x005CC6 btst.b #$7,$0(a2) ; beq.w $5b76 */
        return Kk_005B76(m, r);
    }
    push_long(m, r, 0x00005CDAu);                                  /* 0x005CCA bra.b $5cd6 ; 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x005CDA bclr.b #$2,$3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005CE4 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005CEA clr.w $54(a2) */
    push_long(m, r, 0x005D0Au);                                    /* 0x005CEE bra.b $5d06 ; 0x005D06 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;   /* yielded: the task resumes at 0x005D0A */
    return Kk_01558E(m, r);                                        /* the script is finished: the loop goes on at 0x005D0A, in 01558E */
}

int Kk_01869C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x0189B0u:                                                /* state 0x14 of the table 0x0183E2: it tests bit 7 too and goes to 0x01869C when clear */
    default: break;
    }
    if ((rd8(m, a2 + 0u) & 0x80u) != 0u) {                         /* 0x01869C..0x0186A2 btst.b #$7,$0(a2) ; bne.w $189b0 */
        /* 0x0189B0 tst.b (a2) ; 0x0189B2 bpl.w $1869c (not taken: bit 7 is set) */
        push_long(m, r, r->d[0]);                                  /* 0x0189B6 movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x00AEu);                      /* 0x0189BA move.w #$ae,d0 */
        push_long(m, r, 0x000189C4u);                              /* 0x0189BE jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x0189C4 movem.l (a7)+,d0 */
        r->a[7] += 4u;
        push_long(m, r, r->d[0]);                                  /* 0x0189C8 movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x0050u);                      /* 0x0189CC move.w #$50,d0 */
        push_long(m, r, 0x000189D6u);                              /* 0x0189D0 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x0189D6 movem.l (a7)+,d0 */
        r->a[7] += 4u;
        if (rd32(m, a2 + 0x34u) != 0u) {                           /* 0x0189DA..0x0189DE tst.l $34(a2) ; bne.b $189ea */
            wr16(m, a2 + 0x5Au, 0x0040u);                          /* 0x0189EA move.w #$40,$5a(a2) */
        } else {
            wr16(m, a2 + 0x5Au, 0x0036u);                          /* 0x0189E0 move.w #$36,$5a(a2) */
        }
        return sKk_005CC0(m, r);                                    /* 0x0189E6 / 0x0189F0 jmp $5cc0.w */
    }

    push_long(m, r, 0x000186AAu);                                  /* 0x0186A6 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x0186AA..0x0186B0 btst.b #$5,$1(a2) ; beq.b $186bc */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x0186B2 bclr.b #$5,$1(a2) */
        r->pc = 0x000183D4u;                                       /* 0x0186B8 bra.w $183d4 */
        return 0;
    }

    push_long(m, r, r->d[0]);                                      /* 0x0186BC movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x0186C0 move.w #$ae,d0 */
    push_long(m, r, 0x000186CAu);                                  /* 0x0186C4 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0186CA movem.l (a7)+,d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                      /* 0x0186CE movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0050u);                          /* 0x0186D2 move.w #$50,d0 */
    push_long(m, r, 0x000186DCu);                                  /* 0x0186D6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0186DC movem.l (a7)+,d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x000186E4u);                                  /* 0x0186E0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000186E8u);                                  /* 0x0186E4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] > 0x0055) {                     /* 0x0186E8..0x0186EC cmpi.w #$55,d0 ; ble.b $186f8 */
        wr16(m, a2 + 0x5Au, 0x0022u);                              /* 0x0186EE move.w #$22,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0018u);                              /* 0x0186F8 move.w #$18,$5a(a2) */
    }
    return Kk_005B76(m, r);                                        /* 0x0186F4 / 0x0186FE jmp $5b76.w */
}
