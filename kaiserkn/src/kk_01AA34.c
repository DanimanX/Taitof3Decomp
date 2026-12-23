/* ROM 0x01AA34: airborne/ground throw check and attack launcher; handles grounded path at 0x01A71E (exiting via 0x005B72 -> 0x005BE8) and airborne path (calling Kk_007B0C/Kk_01AE8A or setting anim 0x3A/0x44 and entering 0x005CB4 -> 0x005CD6 -> 0x0066DE yielding at 0x000A86). */
#include "kk_auto.h"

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

        if ((rd8(m, a2 + 1u) & 0x20u) != 0u ||                     /* 0x005BB6..0x005BBC */
            rd16(m, a2 + 0x5Eu) != 0u) {                           /* 0x005BBE..0x005BC2 */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));  /* 0x005BC4 bclr.b #$5,$1(a2) */
            wr16(m, a2 + 0x5Cu, 0u);                               /* 0x005BCA clr.w $5c(a2) */
            wr16(m, a2 + 0x5Eu, 0u);                               /* 0x005BCE clr.w $5e(a2) */
            wr16(m, a2 + 0x9Au, 0u);                               /* 0x005BD2 clr.w $9a(a2) */
            if ((rd8(m, a2) & 0x40u) != 0u) {                      /* 0x005BD6..0x005BDC */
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

/* ROM 0x005CD6: airborne attack loop, yields via 0x0066DE -> 0x000A86. */
static int sKk_005CD6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    push_long(m, r, 0x00005CDAu);                                  /* 0x005CD6 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x005CDA bclr.b #$2,$3(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x005CE0 clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x005CE4 move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x005CEA clr.w $54(a2) */
    push_long(m, r, 0x00005D0Au);                                  /* 0x005CEE..0x005D06 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005D0A */
    return Kk_01558E(m, r);                                    /* the script is finished: the loop goes on at 0x005D0A, in 01558E */
}

int Kk_01AA34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t b;

    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x01AA34..0x01AA36 tst.b (a2) ; bpl.w $1a71e */
        push_long(m, r, 0x0001A722u);                              /* 0x01A71E jsr $7722.w */
        if (Kk_007722(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] <= 0x003E) {                /* 0x01A722..0x01A726 cmpi.w #$3e,d0 ; bgt.b $1a736 */
            /* 0x01A728..0x01A732 (no capture reaches it yet, not counted) */
            r->d[0] = 0x1Au;
            r->d[1] = 0u;
            push_long(m, r, 0x0001A730u);
            r->pc = 0x007A58u;
            if (Kk_007A58(m, r) < 0) return -1;
            if (r->pc == 0x000A86u) return 0;                      /* yielded inside the throw */
            if ((int16_t)(uint16_t)r->d[0] >= 0) {
                r->pc = 0x01AE8Au;
                return Kk_01AE8A(m, r);
            }
        }
        push_long(m, r, r->d[0]);                                  /* 0x01A736 movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], 0x00B1u);                      /* 0x01A73A move.w #$b1,d0 */
        push_long(m, r, 0x0001A744u);                              /* 0x01A73E jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* 0x01A744 movem.l (a7)+,d0 */
        r->a[7] += 4u;

        push_long(m, r, 0x0001A74Cu);                              /* 0x01A748 jsr $76f0.w */
        if (Kk_0076F0(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x0001A750u);                              /* 0x01A74C jsr $7722.w */
        if (Kk_007722(m, r) < 0) {
            return -1;
        }
        if ((int16_t)(uint16_t)r->d[0] > 0x003C) {                 /* 0x01A750..0x01A754 cmpi.w #$3c,d0 ; ble.b $1a760 */
            wr16(m, a2 + 0x5Au, 0x0026u);                          /* 0x01A756 move.w #$26,$5a(a2) */
        } else {
            wr16(m, a2 + 0x5Au, 0x001Cu);                          /* 0x01A760 move.w #$1c,$5a(a2) */
        }
        r->d[7] = 4u;                                              /* 0x01A75C/0x01A766 jmp $5b72.w */
        return sKk_005B7C(m, r);
    }

    b = (uint8_t)~rd8(m, a2 + 0x67u);                              /* 0x01AA3A..0x01AA3E move.b $67(a2),d0 ; not.b d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b != 0u) {                                                 /* 0x01AA40 beq.b $1aa7c */
        b &= 0x0Fu;                                                /* 0x01AA42 andi.b #$f,d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b != 1u) {                                             /* 0x01AA46..0x01AA4A cmpi.b #$1,d0 ; beq.b $1aa7c */
            push_long(m, r, 0x0001AA50u);                              /* 0x01AA4C jsr $7722.w */
            if (Kk_007722(m, r) < 0) {
                return -1;
            }
            if ((int16_t)(uint16_t)r->d[0] <= 0x0044) {                /* 0x01AA50..0x01AA54 cmpi.w #$44,d0 ; bgt.b $1aa7c */
                int16_t dy = (int16_t)(rd16(m, rd32(m, a2 + 0x6Cu) + 8u) - rd16(m, a2 + 8u)); /* 0x01AA56..0x01AA5E move.w ([$6c,a2],$8),d0 ; sub.w $8(a2),d0 */
                r->d[0] = set_word(r->d[0], (uint16_t)dy);
                if (dy >= -0x20 && dy <= 0x20) {                       /* 0x01AA62..0x01AA6C cmpi.w #$ffe0,d0 ; blt ; cmpi.w #$20,d0 ; bgt */
                    r->d[0] = 0x1Au;
                    r->d[1] = 2u;                                      /* 0x01AA6E..0x01AA70 moveq #$1a,d0 ; moveq #$2,d1 */
                    push_long(m, r, 0x0001AA76u);                      /* 0x01AA72 jsr $7b0c.w */
                    if (Kk_007B0C(m, r) < 0) {
                        return -1;
                    }
                    if ((int16_t)(uint16_t)r->d[0] >= 0) {         /* 0x01AA76..0x01AA78 tst.w d0 ; bpl.w $1ae8a */
                        r->pc = 0x0001AE8Au;                       /* throw body: Kk_01AE8A */
                        return 0;
                    }
                }
            }
        }
    }

    push_long(m, r, r->d[0]);                                      /* 0x01AA7C movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B1u);                          /* 0x01AA80 move.w #$b1,d0 */
    push_long(m, r, 0x0001AA8Au);                                  /* 0x01AA84 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01AA8A movem.l (a7)+,d0 */
    r->a[7] += 4u;

    if (rd32(m, a2 + 0x34u) == 0u) {                               /* 0x01AA8E..0x01AA92 tst.l $34(a2) ; bne.b $1aa9e */
        wr16(m, a2 + 0x5Au, 0x003Au);                                  /* 0x01AA94..0x01AA9A move.w #$3a,$5a(a2) ; jmp $5cb4.w */
    } else {
        wr16(m, a2 + 0x5Au, 0x0044u);                                  /* 0x01AA9E..0x01AAA4 move.w #$44,$5a(a2) ; jmp $5cb4.w */
    }
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x005CB4..0x005CBA btst.b #$7,$0(a2) ; beq.w $5b72 */
        r->d[7] = 4u;
        return sKk_005B7C(m, r);
    }
    return sKk_005CD6(m, r);                                       /* 0x005CBE bra.b $5cd6 */
}
