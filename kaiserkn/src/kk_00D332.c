/* ROM 0x00D332: fighter state handler: initialize velocity/counters, run Kk_0066DE until A2+8 <= 0, then dispatch via 0x00CD80 to 0x00D558 (stand/recover) and exit via jmp ($78(A2)). */
#include "kk_auto.h"

int Kk_00D332(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint32_t tbl;

    wr16(m, a2 + 0x62u, 0u);                                       /* 0x00D332 clr.w $62(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                      /* 0x00D336 move.w $22(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                       /* 0x00D33C clr.w $a8(a2) */

    if ((rd8(m, a2 + 0x84u) & 1u) != 0u) {                         /* 0x00D340..0x00D346 btst.b #$0,$84(a2) ; beq.b $d352 */
        wr32(m, a2 + 0x34u, 0x00020000u);                          /* 0x00D348 move.l #$20000,$34(a2) */
    } else {
        wr32(m, a2 + 0x34u, 0xFFFE0000u);                          /* 0x00D352 move.l #$fffe0000,$34(a2) */
    }

    for (;;) {                                                     /* 0x00D35A bra.b $d362 */
        push_long(m, r, 0x0000D366u);                              /* 0x00D362 jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {                      /* 0x00D35C..0x00D360 tst.l $8(a2) ; ble.b $d368 */
            break;
        }
        /* 0x00D366 (no capture reaches it yet, not counted) */
    }

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x80u));          /* 0x00D368 bclr.b #$7,$3(a2) */
    if (rd16(m, a2 + 0x56u) == 9u && rd8(m, a5 + 0x3C26u) != 0u) { /* 0x00D36E..0x00D37A */
        /* 0x00D384 (no capture reaches it yet, not counted) */
        return -1;
    }
    d0w = 0x001Bu;                                                 /* 0x00D37C move.w #$1b,d0 */
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x00D380 bra.w $cd80: state dispatch for D0 = 0x1B -> 0x00D558 */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x00CD80 clr.w $5e(a2) */
    d0w = (uint16_t)(d0w - 1u);                                    /* 0x00CD84 subq.w #$1,d0 */
    tbl = rd32(m, a2 + 0x28u);                                     /* 0x00CD86 movea.l $28(a2),a4 */
    r->a[4] = rd32(m, tbl + (uint32_t)(int32_t)(int16_t)d0w * 4u); /* 0x00CD8A movea.l (a4,d0.w*4),a4 */
    d0w = (uint16_t)(d0w + d0w);                                   /* 0x00CD8E add.w d0,d0 */
    d0w = rd16(m, 0x0000CD98u + (uint32_t)(int32_t)(int16_t)d0w);  /* 0x00CD90 move.w $cd98(pc,d0.w),d0 */
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x00CD94 jmp $cd98(pc,d0.w) -> 0x00D558 */
    r->a[0] = 0x0000E724u;                                         /* 0x00D558 jsr $e690(pc) -> 0x00E690 lea.l $e724(pc),a0 ; bra.b $e6a0 */
    push_long(m, r, 0x0000D55Cu);
    if (Kk_00E6A0(m, r) < 0) {
        return -1;
    }

    if (rd8(m, a5 + 0x139Au) != 0u) {                              /* 0x00D55C..0x00D560 tst.b $139a(a5) ; beq.b $d570 */
        /* 0x00D562 (no capture reaches it yet, not counted) */
        return -1;
    }

    wr32(m, a2 + 8u, 0u);                                          /* 0x00D570 clr.l $8(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x00D574 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x00D578 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00D57C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00D580 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x00D584 clr.w $62(a2) */
    wr16(m, a2 + 0x1Cu, rd16(m, a2 + 0xBCu));                      /* 0x00D588 move.w $bc(a2),$1c(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                      /* 0x00D58E move.w $22(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0u);                                       /* 0x00D594 clr.w $a8(a2) */

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x00D598..0x00D59C tst.w $5e(a2) ; bne.b $d5be */
        if ((int16_t)rd16(m, a2 + 0x62u) >= 0x001C) {              /* 0x00D59E..0x00D5A4 cmpi.w #$1c,$62(a2) ; blt.b $d5ac */
            /* 0x00D5A6 (no capture reaches it yet, not counted) */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));
        }
        push_long(m, r, 0x0000D5B0u);                              /* 0x00D5AC jsr $66de.w */
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if ((int16_t)rd16(m, a2 + 0x62u) >= 0x001A) {              /* 0x00D5B0..0x00D5B6 cmpi.w #$1a,$62(a2) ; blt.b $d598 */
            /* 0x00D5B8 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));          /* 0x00D5BE bclr.b #$5,$1(a2) */
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x20u));          /* 0x00D5C4 bclr.b #$5,$3(a2) */
    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x00D5CA clr.w $5e(a2) */
    if ((rd8(m, a2 + 2u) & 0x10u) == 0u) {                         /* 0x00D5CE..0x00D5D4 btst.b #$4,$2(a2) ; bne.b $d5e2 */
        wr16(m, a2 + 0xA6u, 0x0014u);                              /* 0x00D5D6 move.w #$14,$a6(a2) */
    } else {
        wr16(m, a2 + 0xA6u, 0u);                                   /* 0x00D5E2 clr.w $a6(a2) */
        wr16(m, a2 + 0x58u, 0x002Bu);                              /* 0x00D5E6 move.w #$2b,$58(a2) */
    }
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x00D5DC / 0x00D5EC movea.l $78(a2),a0 */
    return 0;                                                      /* 0x00D5E0 / 0x00D5F0 jmp (a0) (stack untouched) */
}
