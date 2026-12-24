/* ROM 0x015A42: check charge inputs via 0x007864 and Kk_00786A, try throw via 0x007A58 (to Kk_016270) if distance <= 0x42, else play sound 0xAC, pick anim 0x25 (> 0x52) or 0x1B (<= 0x52), and tail-jump to 0x005B6E. */
#include "kk_auto.h"

/* ROM 0x007A58: check throw eligibility against opponent A2+0x6C and directional input (D0=sound/throw ID, D1=mode). */
static int sKk_007A58(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x007A58u;
    if (Kk_007A58(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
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
                /* 0x005BDE (not run in this copy, not counted here: validated in another file) */
                wr16(m, a2 + 0x9Au, 0x0032u);
            }
            r->a[0] = rd32(m, a2 + 0x78u);                         /* 0x005BE4 movea.l $78(a2),a0 */
            { r->pc = r->a[0]; return 0; }                                              /* 0x005BE8 jmp (a0) (stack untouched) */
        }

        push_long(m, r, 0x00005BEEu);                              /* 0x005BEA jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005BEE */
    }
}

int Kk_015A42(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], 0x003Cu);                          /* 0x015A42 move.w #$3c,d0 */
    push_long(m, r, 0x00015A4Au);                                  /* 0x015A46 jsr $7864.w */
    if (Kk_007864(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015A4A..0x015A4C tst.w d0 ; bpl.w $1696a */
        r->pc = 0x01696Au;                                       /* goes on in its own file */
        return Kk_01696A(m, r);
    }

    r->d[0] = set_word(r->d[0], 0x0050u);                          /* 0x015A50 move.w #$50,d0 */
    push_long(m, r, 0x00015A58u);                                  /* 0x015A54 jsr $786a.w */
    if (Kk_00786A(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015A58..0x015A5A tst.w d0 ; bpl.w $167c6 */
        r->pc = 0x0167C6u;                                       /* goes on in its own file */
        return Kk_0167C6(m, r);
    }

    push_long(m, r, 0x00015A62u);                                  /* 0x015A5E jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] <= 0x0042) {                    /* 0x015A62..0x015A66 cmpi.w #$42,d0 ; bgt.b $15a76 */
        r->d[0] = 0x10u;                                           /* 0x015A68 moveq #$10,d0 */
        r->d[1] = 0u;                                              /* 0x015A6A moveq #$0,d1 */
        push_long(m, r, 0x00015A70u);                              /* 0x015A6C jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x015A70..0x015A72 tst.w d0 ; bpl.w $16270 */
            return Kk_016270(m, r);                                /* 0x015A72 -> 0x016270 */
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x015A76 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ACu);                          /* 0x015A7A move.w #$ac,d0 */
    push_long(m, r, 0x00015A84u);                                  /* 0x015A7E jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015A84 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00015A8Cu);                                  /* 0x015A88 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00015A90u);                                  /* 0x015A8C jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x0052) {                     /* 0x015A90..0x015A94 cmpi.w #$52,d0 ; ble.b $15aa0 */
        wr16(m, a2 + 0x5Au, 0x0025u);                              /* 0x015A96 move.w #$25,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Bu);                              /* 0x015AA0 move.w #$1b,$5a(a2) */
    }

    r->d[7] = 4u;                                                  /* 0x015A9C/0x015AA6 jmp $5b6e.w -> 0x005B6E moveq #$4,d7 */
    return sKk_005B7C(m, r);
}
