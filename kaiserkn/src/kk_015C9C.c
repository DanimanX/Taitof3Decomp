/* ROM 0x015C9C: check charge/dash inputs via 0x007864 and Kk_00786A, else play sounds 0xAE and 0x29 via Kk_007C16, set animation index 0x31 on fighter A2, and tail-jump to 0x005B76. */
#include "kk_auto.h"

/* ROM 0x007864: check down-up charge input in fighter A2 input history buffer (A2+0x70). */
static void sKk_007864(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a0;
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d4w;

    r->d[1] = 1u;                                                  /* 0x007864 moveq #$1,d1 */
    r->d[2] = 0u;                                                  /* 0x007866 moveq #$0,d2 */

    if ((rd8(m, a2 + 2u) & 0x80u) != 0u) {                         /* 0x007882..0x007888 btst.b #$7,$2(a2) ; bne.b $78bc */
        /* 0x0078BC (no capture reaches it yet, not counted) */
        r->d[0] = 0xFFFFFFFFu;
        r->a[7] += 4u;
        return;
    }

    d4w = 7u;                                                      /* 0x00788A move.w #$7,d4 */
    a0 = rd32(m, a2 + 0x70u);                                      /* 0x00788E movea.l $70(a2),a0 */

    for (;;) {
        uint8_t inv = (uint8_t)~rd8(m, a0);                        /* 0x007892..0x007894 move.b (a0),d3 ; not.b d3 */
        d3 = (d3 & 0xFFFFFF00u) | inv;
        if ((d3 & 1u) != 0u) {                                     /* 0x007896..0x007898 btst.l d2,d3 ; bne.b $78a2 */
            break;
        }
        a0 += 1u;                                                  /* 0x00789A addq.w #$1,a0 */
        d4w = (uint16_t)(d4w - 1u);                                /* 0x00789C dbra d4,$7892 */
        if (d4w == 0xFFFFu) {
            r->d[0] = 0xFFFFFFFFu;                                 /* 0x0078BC moveq #$ff,d0 */
            r->d[3] = d3;
            r->d[4] = set_word(d4, d4w);
            r->a[0] = a0;
            r->a[7] += 4u;                                         /* 0x0078BE rts */
            return;
        }
    }

    /* 0x0078A2 (no capture reaches it yet, not counted) */
    a0 += 0x0Au;
    d0w = (uint16_t)(d0w - 0x0Au);
    for (;;) {
        uint8_t inv = (uint8_t)~rd8(m, a0);
        d3 = (d3 & 0xFFFFFF00u) | inv;
        if ((d3 & 2u) == 0u) {
            r->d[0] = 0xFFFFFFFFu;
            r->d[3] = d3;
            r->d[4] = set_word(d4, d4w);
            r->a[0] = a0;
            r->a[7] += 4u;
            return;
        }
        a0 += 1u;
        d0w = (uint16_t)(d0w - 1u);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = 1u;
    r->d[3] = d3;
    r->d[4] = set_word(d4, d4w);
    r->a[0] = a0;
    r->a[7] += 4u;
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

int Kk_015C9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], 0x0046u);                          /* 0x015C9C move.w #$46,d0 */
    push_long(m, r, 0x00015CA4u);                                  /* 0x015CA0 jsr $7864.w */
    sKk_007864(m, r);
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015CA4..0x015CA6 tst.w d0 ; bpl.w $16992 */
        r->pc = 0x016992u;                                     /* goes on in its own file (stack untouched) */
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0064u);                          /* 0x015CAA move.w #$64,d0 */
    push_long(m, r, 0x00015CB2u);                                  /* 0x015CAE jsr $786a.w */
    if (Kk_00786A(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015CB2..0x015CB4 tst.w d0 ; bpl.w $167ee */
        r->pc = 0x0167EEu;                                     /* goes on in its own file (stack untouched) */
        return 0;
    }

    push_long(m, r, r->d[0]);                                      /* 0x015CB8 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00AEu);                          /* 0x015CBC move.w #$ae,d0 */
    push_long(m, r, 0x00015CC6u);                                  /* 0x015CC0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015CC6 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x015CCA movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0029u);                          /* 0x015CCE move.w #$29,d0 */
    push_long(m, r, 0x00015CD8u);                                  /* 0x015CD2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015CD8 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr16(m, a2 + 0x5Au, 0x0031u);                                  /* 0x015CDC move.w #$31,$5a(a2) */
    r->d[7] = 4u;                                                  /* 0x015CE2 jmp $5b76.w -> 0x005B76 moveq #$4,d7 */
    return sKk_005B7C(m, r);
}
