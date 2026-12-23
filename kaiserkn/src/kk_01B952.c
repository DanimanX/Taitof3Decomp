/* ROM 0x01B952: thunk tail-jumping to 0x005606 (fighter idle/stand state). */
#include "kk_auto.h"

/* ROM 0x006008: select anim 0x0C (bit 1 of A2+0x67 set) or 0x0E (clear), advance via Kk_0066D0/Kk_0066DE with counter A2+0x9E, and exit via jmp ($78(A2)). */
static int sKk_006008(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x5Au, 0x000Cu);                                  /* 0x006008 move.w #$c, $5a(a2) */
    if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) {                      /* 0x00600E..0x006014 btst.b #$1, $67(a2) ; bne.b $601c */
        wr16(m, a2 + 0x5Au, 0x000Eu);                              /* 0x006016 move.w #$e, $5a(a2) */
    }

    push_long(m, r, 0x00006020u);                                  /* 0x00601C jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x006020 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x9Eu));                      /* 0x006026 move.w $9e(a2), $62(a2) */

    push_long(m, r, 0x00006030u);                                  /* 0x00602C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x006030 */

    wr16(m, a2 + 0x9Eu, rd16(m, a2 + 0x62u));                      /* 0x006030 move.w $62(a2), $9e(a2) */
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x006036..0x00603A tst.w $5e(a2) ; beq.b $6054 */
        wr8(m, a2 + 0u, (uint8_t)(rd8(m, a2 + 0u) & ~0x10u));      /* 0x00603C bclr.b #$4, $0(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x006042 clr.w $5e(a2) */
        if ((rd8(m, a2 + 0x67u) & 0x02u) == 0u) {                  /* 0x006046..0x00604C btst.b #$1, $67(a2) ; bne.b $6054 */
            wr16(m, a2 + 0x9Au, 0x0032u);                          /* 0x00604E move.w #$32, $9a(a2) */
        }
    }

    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x006054 movea.l $78(a2), a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x006058 jmp (a0) (stack untouched) */
}

/* ROM 0x005A0E: set anim 0x09 on fighter A2, advance via Kk_0066D0/Kk_0066DE with counter A2+0xA0, toggling facing bit 8 of A2+0x0C if A2+0xA0 is 0, and exit via jmp ($78(A2)). */
static int sKk_005A0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0w;

    wr16(m, a2 + 0x5Au, 0x0009u);                                  /* 0x005A0E move.w #$9, $5a(a2) */
    push_long(m, r, 0x00005A18u);                                  /* 0x005A14 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    /* 0x005A18 bra.b $5a24 */
    if (rd16(m, a2 + 0xA0u) == 0u) {                               /* 0x005A24..0x005A28 tst.w $a0(a2) ; bne.b $5a3c */
        d0w = (uint16_t)(rd16(m, a2 + 0x0Cu) ^ 0x0100u);           /* 0x005A2A..0x005A2E move.w $c(a2), d0 ; eori.w #$100, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 0x0Cu, d0w);                                  /* 0x005A32 move.w d0, $c(a2) */
        wr16(m, a2 + 0x10u, 0x000Au);                              /* 0x005A36 move.w #$a, $10(a2) */
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA0u));                      /* 0x005A3C move.w $a0(a2), $62(a2) */
    push_long(m, r, 0x00005A46u);                                  /* 0x005A42 jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005A46 */

    wr16(m, a2 + 0xA0u, rd16(m, a2 + 0x62u));                      /* 0x005A46 move.w $62(a2), $a0(a2) */
    if (rd16(m, a2 + 0x5Eu) != 0u) {                               /* 0x005A4C..0x005A50 tst.w $5e(a2) ; beq.b $5a6a */
        wr8(m, a2, (uint8_t)(rd8(m, a2) & ~0x08u));                /* 0x005A52 bclr.b #$3, $0(a2) */
        wr16(m, a2 + 0x5Eu, 0u);                                   /* 0x005A58 clr.w $5e(a2) */
        if ((rd8(m, a2) & 0x40u) != 0u) {                          /* 0x005A5C..0x005A62 btst.b #$6, $0(a2) ; beq.b $5a6a */
            wr16(m, a2 + 0x9Au, 0x0032u);                          /* 0x005A64 move.w #$32, $9a(a2) */
        }
    }

    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005A6A movea.l $78(a2), a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x005A6E jmp (a0) (stack untouched) */
}

/* ROM 0x005606: dispatch idle fighter state flags to 0x006008, 0x005A0E, or Kk_005854; else reset motion/timers, tick anim 0x00 via Kk_0066D0/Kk_0066DE, optionally call Kk_00765C, and exit via jmp ($78(A2)). */
static int sKk_005606(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    if ((rd8(m, a2) & 0x10u) != 0u) {                              /* 0x005606..0x00560C btst.b #$4, $0(a2) ; bne.w $6008 */
        return sKk_006008(m, r);
    }
    if ((rd8(m, a2) & 0x08u) != 0u) {                              /* 0x005610..0x005616 btst.b #$3, $0(a2) ; bne.w $5a0e */
        return sKk_005A0E(m, r);
    }
    if (rd16(m, a2 + 0xA4u) != 0u                                  /* 0x00561A..0x00561E tst.w $a4(a2) ; bne.w $5854 */
        || rd16(m, a2 + 0x9Au) != 0u) {                            /* 0x005622..0x005626 tst.w $9a(a2) ; bne.w $5854 */
        return Kk_005854(m, r);
    }

    wr16(m, a2 + 0x5Au, 0u);                                       /* 0x00562A clr.w $5a(a2) */
    push_long(m, r, 0x00005632u);                                  /* 0x00562E jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x005632 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x005636 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x00563A clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x00563E clr.l $40(a2) */
    wr16(m, a2 + 0x98u, 0u);                                       /* 0x005642 clr.w $98(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x005646 clr.w $9a(a2) */
    wr16(m, a2 + 0x9Cu, 0u);                                       /* 0x00564A clr.w $9c(a2) */
    wr16(m, a2 + 0xA0u, 0u);                                       /* 0x00564E clr.w $a0(a2) */
    wr16(m, a2 + 0xA2u, 0u);                                       /* 0x005652 clr.w $a2(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x005656 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x00565C move.w $20(a2), $1e(a2) */

    if (rd8(m, a5 + 0x139Au) != 0u) {                              /* 0x005662..0x005666 tst.b $139a(a5) ; beq.b $5676 */
        wr16(m, a2 + 0x62u, 0u);                                   /* 0x005668 clr.w $62(a2) */
        push_long(m, r, 0x00005670u);                              /* 0x00566C jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005670 */
        r->a[0] = rd32(m, a2 + 0x78u);                             /* 0x005670 movea.l $78(a2), a0 */
        { r->pc = r->a[0]; return 0; }                                                  /* 0x005674 jmp (a0) (stack untouched) */
    }

    wr16(m, a2 + 0x62u, rd16(m, a2 + 0x96u));                      /* 0x005676 move.w $96(a2), $62(a2) */
    push_long(m, r, 0x00005680u);                                  /* 0x00567C jsr $66de(pc) */
    r->pc = 0x0066DEu;
    if (Kk_0066DE(m, r) < 0) {
        return -1;
    }
    if (r->pc == 0x000A86u) return 0;                          /* yielded: the task resumes at 0x005680 */
    wr16(m, a2 + 0x96u, rd16(m, a2 + 0x62u));                      /* 0x005680 move.w $62(a2), $96(a2) */
    push_long(m, r, 0x0000568Au);                                  /* 0x005686 jsr $765c(pc) */
    if (Kk_00765C(m, r) < 0) {
        return -1;
    }
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x00568A movea.l $78(a2), a0 */
    { r->pc = r->a[0]; return 0; }                                                      /* 0x00568E jmp (a0) (stack untouched) */
}

int Kk_01B952(const f3mem_t *m, f3regs_t *r)
{
    return sKk_005606(m, r);                                       /* 0x01B952 jmp $5606.w */
}
