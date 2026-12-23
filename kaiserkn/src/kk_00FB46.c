/* ROM 0x00FB46: set animation id 0x50 and run shared fighter action loop at 0x00FB5C. */
#include "kk_auto.h"

int Kk_00FB46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    if (r->pc == 0x00FBE0u) goto L_00FBE0;                           /* back from the call, which yielded */
    wr16(m, a2 + 0x5Au, 0x0050u);                              /* 0x00FB46 move.w #$50, $5a(a2) */
    /* 0x00FB4C bra.b $fb5c */

    for (;;) {
        push_long(m, r, 0x0000FB60u);                          /* 0x00FB5C jsr $66d0.w */
        if (Kk_0066D0(m, r) < 0)
            return -1;
        push_long(m, r, r->d[0]);                              /* 0x00FB60 movem.l d0, -(a7) */
        r->d[0] = set_word(r->d[0], 0x0081u);                  /* 0x00FB64 move.w #$81, d0 */
        push_long(m, r, 0x0000FB6Eu);                          /* 0x00FB68 jsr $7c16.l */
        if (Kk_007C16(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, r->a[7]);                            /* 0x00FB6E movem.l (a7)+, d0 */
        r->a[7] += 4u;
        wr32(m, a2 + 0x34u, 0u);                               /* 0x00FB72 clr.l $34(a2) */
        wr32(m, a2 + 0x38u, 0u);                               /* 0x00FB76 clr.l $38(a2) */
        wr32(m, a2 + 0x3Cu, 0u);                               /* 0x00FB7A clr.l $3c(a2) */
        wr32(m, a2 + 0x40u, 0u);                               /* 0x00FB7E clr.l $40(a2) */
        wr16(m, a2 + 0x5Cu, 0x0005u);                          /* 0x00FB82 move.w #$5, $5c(a2) */
        wr16(m, a2 + 0x62u, 0u);                               /* 0x00FB88 clr.w $62(a2) */
        wr16(m, a2 + 0x9Au, 0u);                               /* 0x00FB8C clr.w $9a(a2) */
        wr16(m, a2 + 0x10u, 0x000Bu);                          /* 0x00FB90 move.w #$b, $10(a2) */
        wr16(m, a2 + 0x54u, 0u);                               /* 0x00FB96 clr.w $54(a2) */
        push_long(m, r, 0x0000FB9Eu);                          /* 0x00FB9A jsr $76f0.w */
        if (Kk_0076F0(m, r) < 0)
            return -1;

        while (rd16(m, a2 + 0x5Eu) == 0u) {                    /* 0x00FB9E..0x00FBA2 tst.w $5e(a2) ; bne.b $fbe2 */
            uint16_t mode = rd16(m, a2 + 0x58u);
            wr32(m, a2 + 0x34u, 0u);                           /* 0x00FBA4 clr.l $34(a2) */
            if (mode == 1u) {                                  /* 0x00FBA8..0x00FBAE cmpi.w #$1, $58(a2) ; bne.b $fbba */
                if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u)           /* 0x00FBB0..0x00FBB8 btst.b #$0, $c(a2) */
                    wr32(m, a2 + 0x34u, 0xFFFF6000u);          /* 0x00FBCA move.l #$ffff6000, $34(a2) */
                else
                    wr32(m, a2 + 0x34u, 0x0000A000u);          /* 0x00FBD4 move.l #$a000, $34(a2) */
            } else if (mode == 2u) {                           /* 0x00FBBA..0x00FBC0 cmpi.w #$2, $58(a2) ; bne.b $fbdc */
                if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u)           /* 0x00FBC2..0x00FBC8 btst.b #$0, $c(a2) */
                    wr32(m, a2 + 0x34u, 0x0000A000u);          /* 0x00FBD4 move.l #$a000, $34(a2) */
                else
                    wr32(m, a2 + 0x34u, 0xFFFF6000u);          /* 0x00FBCA move.l #$ffff6000, $34(a2) */
            }
            push_long(m, r, 0x0000FBE0u);                      /* 0x00FBDC jsr $66de.w */
            r->pc = 0x0066DEu;
            if (Kk_0066DE(m, r) < 0)
                return -1;
            if (r->pc == 0x000A86u) return 0;                  /* yielded: the task resumes at 0x00FBE0 */
L_00FBE0: ;
        }

        wr16(m, a2 + 0x5Cu, 0u);                               /* 0x00FBE2 clr.w $5c(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                               /* 0x00FBE6 clr.w $5e(a2) */
        {
            uint16_t idx = (uint16_t)(rd16(m, a2 + 0x5Au) - 0x4Eu); /* 0x00FBEA..0x00FBEE */
            int16_t sidx = (int16_t)idx;
            uint32_t d1b = rd8(m, (uint32_t)(0x0000FC15 + sidx));   /* 0x00FBF2 move.b $fc15(pc, d0.w), d1 */
            uint32_t d0b = rd8(m, (uint32_t)(0x0000FC10 + sidx));   /* 0x00FBF6 move.b $fc10(pc, d0.w), d0 */
            r->d[0] = set_word(r->d[0], (uint16_t)(d0b & 0xFFu));   /* 0x00FBFA andi.w #$ff, d0 */
            r->d[1] = set_word(r->d[1], (uint16_t)(d1b & 0xFFu));   /* 0x00FBFE andi.w #$ff, d1 */
        }
        push_long(m, r, 0x0000FC06u);                          /* 0x00FC02 jsr $78c0.w */
        if (Kk_0078C0(m, r) < 0)
            return -1;
        if ((r->d[0] & 0x8000u) != 0u) {                       /* 0x00FC06..0x00FC08 tst.w d0 ; bmi.w $ee56 */
            r->pc = 0x0000EE56u;
            return 0;
        }
                                                               /* 0x00FC0C bra.w $fb5c */
    }
}
