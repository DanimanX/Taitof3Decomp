/* ROM 0x016DF6: also translated in this file (lines with its addresses) */
/* ROM 0x016DB8, 0x016DF6: fighter move handler (pointer table at 0x102CB0): unless busy (bit 7 of (a2)) or
   interrupted (bit 5 of 1(a2) -> 0x016B3E), when close (forward distance <= 0x42) try the 0x007A58 throw check,
   else play sound 0xAC, pick animation 0x16 (distance <= 0x46) or 0x20 and tail-jump to 0x005B6E
   (0x016DF6 is Ghidra's bogus entry on the immediate word of the move.w #$ac,d0 at 0x016DF4, covered here). */
#include "kk_auto.h"

/* 0x005B7C (shared helper, translated in kk_00F492.c): initialize fighter attack/move state A2 with D7.w AI-check limit and loop until cancelled/done, exiting via jmp ($78(A2)). */
static int sKk_005B7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, 0x00005B80u);                                  /* 0x005B7C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00005B84u);                                  /* 0x005B80 jsr $76f0(pc) */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005B84 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005B88 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x005B8C clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x005B90 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005B94 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005B98 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005B9E clr.w $54(a2) */

    for (;;) {
        d0w = rd16(m, a2 + 0x62u);                                 /* 0x005BA2 move.w $62(a2),d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w < (int16_t)(uint16_t)r->d[7]) {           /* 0x005BA6..0x005BA8 cmp.w d7,d0 ; bge.b $5bb6 */
            push_long(m, r, r->d[7]);                              /* 0x005BAA movem.l d7,-(a7) */
            push_long(m, r, 0x00005BB2u);                          /* 0x005BAE jsr $6a32(pc) */
            if (Kk_006A32(m, r) < 0) {
                return -1;
            }
            r->d[7] = rd32(m, r->a[7]);                            /* 0x005BB2 movem.l (a7)+,d7 */
            r->a[7] += 4u;
        }

        if ((rd8(m, a2 + 1u) & 0x20u) != 0u ||                     /* 0x005BB6..0x005BBC btst.b #$5,$1(a2) ; bne.b $5bc4 */
            rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x005BBE..0x005BC2 tst.w $5e(a2) ; beq.b $5bea */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x005BC4 bclr.b #$5,$1(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x005BCA clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x005BCE clr.w $5e(a2) */
            wr16(m, a2 + 0x9Au, 0u);                               /* 0x005BD2 clr.w $9a(a2) */
            if ((rd8(m, a2) & 0x40u) != 0u) {                      /* 0x005BD6..0x005BDC btst.b #$6,$0(a2) ; beq.b $5be4 */
                wr16(m, a2 + 0x9Au, 0x0032u);                      /* 0x005BDE move.w #$32,$9a(a2) */
            }
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x005BE4 movea.l $78(a2),a0 */
            { r->pc = r->a[0]; return 0; }                                              /* 0x005BE8 jmp (a0) (stack untouched) */
        }

        /* 0x005BEA */
        push_long(m, r, 0x00005BEEu);                              /* 0x005BEA jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005BEE */
    }
}

int Kk_016DB8(const f3mem_t *m, f3regs_t *r)
{
    if (r->pc == 0x016DEAu) {
        r->pc = (int16_t)r->d[0] >= 0 ? 0x0179B4u : 0x016DF0u;     /* 0x016DEA..0x016DEC tst.w d0, bpl.w $179b4 */
        return 0;
    }
    uint32_t a2 = r->a[2];
    uint16_t d0w;
    if (r->pc == 0x016DDCu) goto distance;
    if (r->pc == 0x016DF0u) goto L_016DF0;

    if (rd8(m, a2) & 0x80u) {                                       /* 0x016DB8 btst.b #$7,$0(a2) ; 0x016DBE bne.w $170be */
        r->pc = 0x0170BEu;                                         /* goes on in its own file (stack untouched) */
        return 0;
    }
    push_long(m, r, 0x00016DC6u);                                  /* 0x016DC2 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0)
        return -1;
    if (rd8(m, a2 + 1u) & 0x20u) {                                 /* 0x016DC6 btst.b #$5,$1(a2) ; 0x016DCC beq.b $16dd8 */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x016DCE bclr.b #$5,$1(a2) */
        { r->pc = 0x016B3Eu; return 0; }                                                  /* 0x016DD4 bra.w $16b3e (exit of the capture) */
    }
    push_long(m, r, 0x00016DDCu);                                  /* 0x016DD8 jsr $7722.w */
    if (Kk_007722(m, r) < 0)
        return -1;
distance:
    if ((int16_t)(uint16_t)r->d[0] <= 0x42) {                      /* 0x016DDC cmpi.w #$42,d0 ; 0x016DE0 bgt.b $16df0 */
        r->d[0] = 0x12u;                                           /* 0x016DE2 moveq #$12,d0 */
        r->d[1] = 0u;                                              /* 0x016DE4 moveq #0,d1 */
        push_long(m, r, 0x016DEAu);                                /* 0x016DE6 jsr $7a58.w */
        r->pc = 0x007A58u;
        return 0;
    }

L_016DF0:
    push_long(m, r, r->d[0]);                                      /* 0x016DF0 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ACu);                          /* 0x016DF4 move.w #$ac,d0 */
    push_long(m, r, 0x00016DFEu);                                  /* 0x016DF8 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x016DFE movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00016E06u);                                  /* 0x016E02 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0)
        return -1;
    push_long(m, r, 0x00016E0Au);                                  /* 0x016E06 jsr $7722.w */
    if (Kk_007722(m, r) < 0)
        return -1;

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x0046) {                                  /* 0x016E0A cmpi.w #$46,d0 ; 0x016E0E ble.b $16e1a */
        wr16(m, a2 + 0x5Au, 0x0016u);                              /* 0x016E1A move.w #$16,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0020u);                              /* 0x016E10 move.w #$20,$5a(a2) */
    }
    r->d[7] = 4u;                                                  /* 0x016E16/0x016E20 jmp $5b6e.w -> 0x005B6E moveq #$4,d7 ; bra.b $5b7c */
    return sKk_005B7C(m, r);
}
