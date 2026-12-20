/* ROM 0x00D558: fighter stand/recover state handler: call Kk_00E690, clear velocity/counters, run Kk_0066DE until A2+0x5E != 0, clear status bits, set A2+0xA6 (and A2+0x58 if A2+2 bit 4 set), and exit via jmp ($78(A2)). */
#include "kk_auto.h"

int Kk_00D558(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0000D55Cu);                                  /* 0x00D558 jsr $e690(pc) */
    if (Kk_00E690(m, r) < 0) {
        return -1;
    }

    if (rd8(m, a5 + 0x139Au) != 0u &&                              /* 0x00D55C..0x00D560 tst.b $139a(a5) ; beq.b $d570 */
        (int16_t)rd16(m, a2 + 0x60u) < 0) {                        /* 0x00D562..0x00D566 tst.w $60(a2) ; bpl.b $d570 */
        /* 0x00D568..0x00D56C (no capture reaches it yet, not counted) move.w #$1d,d0 ; bra.w $cd80 */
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
            /* 0x00D5B8 (no capture reaches it yet, not counted) jsr $6a32.w */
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
