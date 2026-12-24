/* ROM 0x015AAA: check charge inputs via 0x007864 and Kk_00786A, try throw via 0x007A58 (to Kk_016270) if distance <= 0x42, else play sound 0xAD, pick anim 0x26 (> 0x4A) or 0x1C (<= 0x4A), and tail-jump to 0x005B72. */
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
                /* 0x005BDE */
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

int Kk_015AAA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    r->d[0] = set_word(r->d[0], 0x003Cu);                          /* 0x015AAA move.w #$3c,d0 */
    push_long(m, r, 0x00015AB2u);                                  /* 0x015AAE jsr $7864.w */
    if (Kk_007864(m, r) < 0) return -1;
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015AB2..0x015AB4 tst.w d0 ; bpl.w $1697e */
        r->pc = 0x01697Eu;                                       /* goes on in its own file */
        return Kk_01697E(m, r);
    }

    r->d[0] = set_word(r->d[0], 0x0064u);                          /* 0x015AB8 move.w #$64,d0 */
    push_long(m, r, 0x00015AC0u);                                  /* 0x015ABC jsr $786a.w */
    if (Kk_00786A(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x015AC0..0x015AC2 tst.w d0 ; bpl.w $167da */
        r->pc = 0x0167DAu;                                       /* goes on in its own file */
        return Kk_0167DA(m, r);
    }

    push_long(m, r, 0x00015ACAu);                                  /* 0x015AC6 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] <= 0x0042) {                    /* 0x015ACA..0x015ACE cmpi.w #$42,d0 ; bgt.b $15ade */
        r->d[0] = 0x10u;                                           /* 0x015AD0 moveq #$10,d0 */
        r->d[1] = 0u;                                              /* 0x015AD2 moveq #$0,d1 */
        push_long(m, r, 0x00015AD8u);                              /* 0x015AD4 jsr $7a58.w */
        if (sKk_007A58(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] >= 0) {                     /* 0x015AD8..0x015ADA tst.w d0 ; bpl.w $16270 */
            return Kk_016270(m, r);                                /* 0x015ADA -> 0x016270 */
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x015ADE movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x015AE2 move.w #$ad,d0 */
    push_long(m, r, 0x00015AECu);                                  /* 0x015AE6 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x015AEC movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x00015AF4u);                                  /* 0x015AF0 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x00015AF8u);                                  /* 0x015AF4 jsr $7722.w */
    if (Kk_007722(m, r) < 0) {
        return -1;
    }

    if ((int16_t)(uint16_t)r->d[0] > 0x004A) {                     /* 0x015AF8..0x015AFC cmpi.w #$4a,d0 ; ble.b $15b08 */
        wr16(m, a2 + 0x5Au, 0x0026u);                              /* 0x015AFE move.w #$26,$5a(a2) */
    } else {
        wr16(m, a2 + 0x5Au, 0x001Cu);                              /* 0x015B08 move.w #$1c,$5a(a2) */
    }

    r->d[7] = 4u;                                                  /* 0x015B04/0x015B0E jmp $5b72.w -> 0x005B72 moveq #$4,d7 */
    return sKk_005B7C(m, r);
}
