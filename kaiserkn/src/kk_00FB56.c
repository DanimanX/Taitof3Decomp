/* ROM 0x00FB56: initialize fighter action 0x52 (play SFX 0x81, clear velocities/counters, call 0x0066D0/0x0076F0), then either check input history via 0x0078C0 (if A2+0x5E!=0, exiting to 0x00EE56 if D0<0) or set X velocity from A2+0x58/facing and yield via 0x0066DE. */
#include "kk_auto.h"

int Kk_00FB56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t s58;
    int first = 1;

    wr16(m, a2 + 0x5Au, 0x0052u);                                  /* 0x00FB56 move.w #$52, $5a(a2) */
    for (;;) {
        if (!first) {
            /* 0x00FC0C bra.w $fb5c */
        }
        first = 0;
        push_long(m, r, 0x0000FB60u);                              /* 0x00FB5C jsr $66d0.w */
        if (Kk_0066D0(m, r) < 0) {
            return -1;
        }
        push_long(m, r, r->d[0]);                                  /* 0x00FB60 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], 0x0081u);                      /* 0x00FB64 move.w #$81, d0 */
        push_long(m, r, 0x0000FB6Eu);                              /* 0x00FB68 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x00FB6E movem.l (a7)+, d0 */
        r->a[7] += 4u;

        wr32(m, a2 + 0x34u, 0u);                                   /* 0x00FB72 clr.l $34(a2) */
        wr32(m, a2 + 0x38u, 0u);                                   /* 0x00FB76 clr.l $38(a2) */
        wr32(m, a2 + 0x3Cu, 0u);                                   /* 0x00FB7A clr.l $3c(a2) */
        wr32(m, a2 + 0x40u, 0u);                                   /* 0x00FB7E clr.l $40(a2) */
        wr16(m, a2 + 0x5Cu, 0x0005u);                              /* 0x00FB82 move.w #$5, $5c(a2) */
        wr16(m, a2 + 0x62u, 0u);                                   /* 0x00FB88 clr.w $62(a2) */
        wr16(m, a2 + 0x9Au, 0u);                                   /* 0x00FB8C clr.w $9a(a2) */
        wr16(m, a2 + 0x10u, 0x000Bu);                              /* 0x00FB90 move.w #$b, $10(a2) */
        wr16(m, a2 + 0x54u, 0u);                                   /* 0x00FB96 clr.w $54(a2) */
        push_long(m, r, 0x0000FB9Eu);                              /* 0x00FB9A jsr $76f0.w */
        if (Kk_0076F0(m, r) < 0) {
            return -1;
        }

        if (rd16(m, a2 + 0x5Eu) == 0u) {                           /* 0x00FB9E..0x00FBA2 tst.w $5e(a2) ; bne.b $fbe2 */
            break;
        }

        wr16(m, a2 + 0x5Cu, 0u);                                   /* 0x00FBE2 clr.w $5c(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x00FBE6 clr.w $5e(a2) */
        {
            uint16_t idx = (uint16_t)(rd16(m, a2 + 0x5Au) - 0x004Eu); /* 0x00FBEA..0x00FBEE move.w $5a(a2), d0 ; subi.w #$4e, d0 */
            uint16_t d1w = rd8(m, (uint32_t)(0x0000FC15u + (int32_t)(int16_t)idx)); /* 0x00FBF2 move.b $fc15(pc, d0.w), d1 ; 0x00FBFE andi.w #$ff, d1 */
            uint16_t d0w = rd8(m, (uint32_t)(0x0000FC10u + (int32_t)(int16_t)idx)); /* 0x00FBF6 move.b $fc10(pc, d0.w), d0 ; 0x00FBFA andi.w #$ff, d0 */
            r->d[0] = set_word(r->d[0], d0w);
            r->d[1] = set_word(r->d[1], d1w);
        }
        push_long(m, r, 0x0000FC06u);                              /* 0x00FC02 jsr $78c0.w */
        if (Kk_0078C0(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(r->d[0] & 0xFFFFu) < 0) {                    /* 0x00FC06..0x00FC08 tst.w d0 ; bmi.w $ee56 */
            r->pc = 0x0000EE56u;
            return 0;
        }
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x00FBA4 clr.l $34(a2) */
    s58 = rd16(m, a2 + 0x58u);
    if (s58 == 1u) {                                               /* 0x00FBA8..0x00FBAE cmpi.w #$1, $58(a2) ; bne.b $fbba */
        if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                     /* 0x00FBB0..0x00FBB6 btst.b #$0, $c(a2) ; bne.b $fbca */
            wr32(m, a2 + 0x34u, 0xFFFF6000u);                      /* 0x00FBCA move.l #$ffff6000, $34(a2) ; 0x00FBD2 bra.b $fbdc */
        } else {
            wr32(m, a2 + 0x34u, 0x0000A000u);                      /* 0x00FBD4 move.l #$a000, $34(a2) */
        }
    } else if (s58 == 2u) {                                        /* 0x00FBBA..0x00FBC0 cmpi.w #$2, $58(a2) ; bne.b $fbdc */
        if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                     /* 0x00FBC2..0x00FBC8 btst.b #$0, $c(a2) ; bne.b $fbd4 */
            wr32(m, a2 + 0x34u, 0x0000A000u);                      /* 0x00FBD4 move.l #$a000, $34(a2) */
        } else {
            wr32(m, a2 + 0x34u, 0xFFFF6000u);                      /* 0x00FBCA move.l #$ffff6000, $34(a2) */
        }
    }

    push_long(m, r, 0x0000FBE0u);                                  /* 0x00FBDC jsr $66de.w (exit boundary) */
    r->pc = 0x000066DEu;
    return 0;
}
