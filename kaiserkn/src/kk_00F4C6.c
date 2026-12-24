/* ROM 0x00F508: also translated in this file (lines with its addresses) */
/* ROM 0x00F4C6, 0x00F50A: fighter move handler (bpl target of 0x00F6EE): sounds 0xAE/0x83 via Kk_007C16, check facing/X-distance via Kk_0076F0/Kk_007722, select animation 0x1D (<= 0x65) or 0x27 (> 0x65), tail-jump to 0x005B76 (0x00F50A is the operand word of the jmp $5b76.w at 0x00F508). */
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
            { r->pc = r->a[0]; return 0; }                      /* 0x005BE8 jmp (a0) (stack untouched) */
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

int Kk_00F4C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    push_long(m, r, r->d[0]);                                      /* 0x00F4C6 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x00F4CA move.w #$ae,d0 */
    push_long(m, r, 0x0000F4D4u);                                  /* 0x00F4CE jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F4D4 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                      /* 0x00F4D8 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0083u);                          /* 0x00F4DC move.w #$83,d0 */
    push_long(m, r, 0x0000F4E6u);                                  /* 0x00F4E0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x00F4E6 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0000F4EEu);                                  /* 0x00F4EA jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0000F4F2u);                                  /* 0x00F4EE jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    d0w = (uint16_t)r->d[0];
    if ((int16_t)d0w <= 0x0065) {                                  /* 0x00F4F2..0x00F4F6 cmpi.w #$65,d0 ; ble.b $f502 */
        wr16(m, a2 + 0x5Au, 0x001Du);                              /* 0x00F502 move.w #$1d,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x0027u);                              /* 0x00F4F8 move.w #$27,$5a(a2) */
    }

    r->d[7] = 4u;                                                  /* 0x00F4FE/0x00F508 jmp $5b76.w -> 0x005B76 moveq #$4,d7 ; bra.b $5b7c */
    return sKk_005B7C(m, r);
}
