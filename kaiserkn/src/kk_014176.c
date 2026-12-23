/* ROM 0x014176: check AI via 0x006A32, branch to 0x013A98 if bit 5 of A2+1 is set, else check range (0x007722) and throw eligibility (0x007A58), play SFX 0xAD/0x21 via 0x007C16, update facing (0x0076F0), pick anim 0x26 or 0x1C, and tail-jump to 0x005B72. */
#include "kk_auto.h"

/* ROM 0x007A58: check throw/grab eligibility on opponent A3 = *(A2+0x6C); returns -1 on fail. */
static int sKk_007A58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = rd32(m, a2 + 0x6Cu);                            /* 0x007A58 movea.l $6c(a2),a3 */
    r->a[3] = a3;
    if ((rd8(m, a3) & 0x80u) != 0u) {                              /* 0x007A5C..0x007A62 btst.b #$7,$0(a3) ; bne.b $7a54 */
        r->d[0] = 0xFFFFFFFFu;                                     /* 0x007A54 moveq #$ff,d0 */
        r->a[7] += 4u;                                             /* 0x007A56 rts */
        return 0;
    }
    if ((rd8(m, a3) & 0x10u) != 0u && rd16(m, a3 + 0x1Au) != 0u) { /* 0x007A64..0x007A70 (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((uint16_t)r->d[1] != 3u && (rd8(m, a3 + 1u) & 0x04u) != 0u) { /* 0x007A72..0x007A7E (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    if ((rd8(m, a3) & 0x04u) != 0u || rd16(m, a3 + 0xA6u) != 0u) { /* 0x007A80..0x007A8C (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return 0;
    }
    /* 0x007A8E..0x007B4A (no capture reaches it yet, not counted) */
    return -1;
}

/* ROM 0x005B7C: initialize fighter attack/move state A2 with D7.w AI-check limit and loop until cancelled/done, exiting via jmp ($78(A2)). */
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

        /* 0x005BEA (no capture reaches it yet, not counted) */
        push_long(m, r, 0x00005BEEu);
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005BEE */
    }
}

int Kk_014176(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x0001417Au);                                  /* 0x014176 jsr $6a32.w */
    if (Kk_006A32(m, r) < 0) {
        return -1;
    }

    if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                         /* 0x01417A..0x014180 btst.b #$5,$1(a2) ; beq.b $1418c */
        wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));      /* 0x014182 bclr.b #$5,$1(a2) */
        { r->pc = 0x013A98u; return 0; }                                                  /* 0x014188 bra.w $13a98 (stack untouched) */
    }

    push_long(m, r, 0x00014190u);                                  /* 0x01418C jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] <= 0x0040) {                    /* 0x014190..0x014194 cmpi.w #$40,d0 ; bgt.b $141a4 */
        r->d[0] = 0x0Cu;                                           /* 0x014196 moveq #$c,d0 */
        r->d[1] = 0x01u;                                           /* 0x014198 moveq #$1,d1 */
        push_long(m, r, 0x0001419Eu);                              /* 0x01419A jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x01419E..0x0141A0 tst.w d0 ; bpl.w $14996 */
            /* 0x014996 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x0141A4 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x0141A8 move.w #$ad,d0 */
    push_long(m, r, 0x000141B2u);                                  /* 0x0141AC jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0141B2 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x0141B6 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0021u);                          /* 0x0141BA move.w #$21,d0 */
    push_long(m, r, 0x000141C4u);                                  /* 0x0141BE jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0141C4 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x000141CCu);                                  /* 0x0141C8 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x000141D0u);                                  /* 0x0141CC jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] > 0x004E) {                     /* 0x0141D0..0x0141D4 cmpi.w #$4e,d0 ; ble.b $141e0 */
        wr16(m, a2 + 0x5Au, 0x0026u);                              /* 0x0141D6 move.w #$26,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Cu);                              /* 0x0141E0 move.w #$1c,$5a(a2) */
    }
    r->d[7] = 4u;                                                  /* 0x0141DC/0x0141E6 jmp $5b72.w -> 0x005B72 moveq #$4,d7 */
    return sKk_005B7C(m, r);
}
