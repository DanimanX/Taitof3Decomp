/* ROM 0x01F1FA: fighter state dispatcher ($78(A2) = 0x01F21E); checks round-end KO state (0x2E) and dispatches $58(A2) via table 0x01F236. */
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
        push_long(m, r, 0x00005BEEu);                              /* 0x005BEA jsr $66de(pc) */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x005BEE */
    }
}

int Kk_01F1FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    if (r->pc == 0x01F21Eu) goto L_01F21E;                         /* the moves come back here through $78(a2) */

    wr32(m, a2 + 0x78u, 0x0001F21Eu);                              /* 0x01F1FA move.l #$1f21e,$78(a2) */
    if (rd16(m, a5 + 0x45ACu) == 0x000Bu &&                        /* 0x01F202..0x01F208 cmpi.w #$b,$45ac(a5) ; bne.b $1f21e */
        rd16(m, a5 + 0x13A4u) == 0x0001u &&                        /* 0x01F20A..0x01F210 cmpi.w #$1,$13a4(a5) ; bne.b $1f21e */
        rd8(m, a5 + 0x45B5u) == 0u) {                              /* 0x01F212..0x01F216 tst.b $45b5(a5) ; bne.b $1f21e */
        wr16(m, a2 + 0x58u, 0x002Eu);                              /* 0x01F218 move.w #$2e,$58(a2) */
    }

L_01F21E:
    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x01F21E clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x01F222 bclr.b #$2,$1(a2) */

    for (;;) {
        uint16_t st = rd16(m, a2 + 0x58u);                         /* 0x01F228 move.w $58(a2),d0 */
        uint16_t disp = rd16(m, 0x0001F236u + (uint32_t)(int32_t)(int16_t)(st * 2u)); /* 0x01F22C..0x01F22E */
        uint32_t ret_ai, ret_snd;
        uint16_t snd_id, anim_id;

        r->d[0] = set_word(r->d[0], disp);
        switch (st) {                                              /* 0x01F232 jmp $1f236(pc,d0.w) */
        case 0x000Du:
            ret_ai = 0x0001F5E2u;
            ret_snd = 0x0001F602u;
            snd_id = 0x00ACu;
            anim_id = 0x002Au;
            break;
        case 0x000Eu:
            ret_ai = 0x0001F614u;
            ret_snd = 0x0001F634u;
            snd_id = 0x00ADu;
            anim_id = 0x002Bu;
            break;
        default:
            r->pc = 0x0001F236u + (uint32_t)(int32_t)(int16_t)disp;    /* the handler of any other state */
            return 0;
        }

        push_long(m, r, ret_ai);                                   /* 0x01F5DE / 0x01F610 jsr $6a32.w */
        if (Kk_006A32(m, r) < 0) {
            return -1;
        }
        if ((rd8(m, a2 + 1u) & 0x20u) != 0u) {                     /* btst.b #$5,$1(a2) ; beq.b ... */
            /* 0x01F5EA / 0x01F61C (no capture reaches it yet, not counted) */
            wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x20u));
            continue;                                              /* bra.w $1f228 */
        }

        push_long(m, r, r->d[0]);                                  /* movem.l d0,-(a7) */
        r->d[0] = set_word(r->d[0], snd_id);                       /* move.w #snd_id,d0 */
        push_long(m, r, ret_snd);                                  /* jsr $7c16.l */
        if (Kk_007C16(m, r) < 0) {
            return -1;
        }
        r->d[0] = rd32(m, r->a[7]);                                /* movem.l (a7)+,d0 */
        r->a[7] += 4u;

        wr16(m, a2 + 0x5Au, anim_id);                              /* move.w #anim_id,$5a(a2) */
        r->d[7] = 4u;                                              /* jmp $5b6e.w / $5b72.w -> moveq #$4,d7 */
        return sKk_005B7C(m, r);
    }
}
