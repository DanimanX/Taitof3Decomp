/* ROM 0x010522: fighter jump-back/air action handler; calls 0x010490 if bit 7 of A2+0 is clear, then dispatches to 0x0058B8 (landing/continue) or 0x010572 (double-jump via 0x005946/0x005960/0x00597A). */
#include "kk_auto.h"

/* ROM 0x005946: start or continue double jump (anim 5/6/7) and step animation via Kk_0066DE. */
static int sKk_005946_common(const f3mem_t *m, f3regs_t *r, int mode)
{
    uint32_t a2 = r->a[2];
    uint32_t d0;

    if ((rd8(m, a2 + 3u) & 0x02u) != 0u) {                         /* 0x005946/60/7A btst.b #$1, $3(a2) ; bne $59e4 */
        /* 0x0059E4 (not run in this copy, not counted here: validated in another file) */
        if ((int32_t)rd32(m, a2 + 8u) <= 0) {
            wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x02u));
            wr32(m, a2 + 8u, 0u);
            return (r->pc = 0x005A70u, Kk_005A74(m, r));
        }
        goto step_anim;
    }

    if (mode == 0) {
        wr16(m, a2 + 0x5Au, 0x0005u);                              /* 0x005950 move.w #$5, $5a(a2) */
        wr32(m, a2 + 0x34u, 0u);                                   /* 0x005956 clr.l $34(a2) */
        wr16(m, a2 + 0xA2u, 0u);                                   /* 0x00595A clr.w $a2(a2) */
    } else {
        wr16(m, a2 + 0x5Au, (mode == 1) ? 0x0006u : 0x0007u);      /* 0x00596A/82 */
        wr16(m, a2 + 0xA2u, 0u);                                   /* 0x005970/88 clr.w $a2(a2) */
        d0 = rd32(m, a2 + 0x48u);                                  /* 0x005974/8C move.l $48(a2), d0 */
        if (mode == 2) {
            d0 = (uint32_t)(0u - d0);                              /* 0x005990 neg.l d0 */
        }
        if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {                  /* 0x005992..0x005998 btst.b #$0, $c(a2) ; beq.b $599c */
            d0 = (uint32_t)(0u - d0);                              /* 0x00599A neg.l d0 */
        }
        r->d[0] = d0;
        wr32(m, a2 + 0x34u, d0);                                   /* 0x00599C move.l d0, $34(a2) */
    }

    push_long(m, r, 0x000059A4u);                                  /* 0x0059A0 jsr $66d0(pc) */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) | 0x02u));           /* 0x0059A4 bset.b #$1, $3(a2) */

    push_long(m, r, r->d[0]);                                      /* 0x0059AA movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x0091u);                          /* 0x0059AE move.w #$91, d0 */
    push_long(m, r, 0x000059B8u);                                  /* 0x0059B2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0059B8 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x38u, 0u);                                       /* 0x0059BC clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x4Cu));                      /* 0x0059C0 move.l $4c(a2), $3c(a2) */
    wr16(m, a2 + 0x3Cu, (uint16_t)(rd16(m, a2 + 0x3Cu) - 1u));     /* 0x0059C6 subq.w #$1, $3c(a2) */
    wr32(m, a2 + 0x40u, rd32(m, a2 + 0x50u));                      /* 0x0059CA move.l $50(a2), $40(a2) */
    wr16(m, a2 + 0x10u, 0x000Au);                                  /* 0x0059D0 move.w #$a, $10(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x20u));                      /* 0x0059D6 move.w $20(a2), $1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x0059DC move.w #$30, $a8(a2) */

step_anim: {
    uint32_t sp = r->a[7];
    wr16(m, a2 + 0x62u, rd16(m, a2 + 0xA2u));                      /* 0x0059F8 move.w $a2(a2), $62(a2) */
    push_long(m, r, 0x00005A02u);                                  /* 0x0059FE jsr $66de(pc) */
    if (Kk_0066DE(m, r) < 0) {
        if (r->a[7] != sp - 4u) {
            return -1;
        }
        push_word(m, r, 1u);                                       /* 0x006902 move.w #$1, -(a7) */
        push_long(m, r, 0x0000690Au);                              /* 0x006906 jsr $a86.w */
        r->pc = 0x00000A86u;
        return 0;
    }
    wr16(m, a2 + 0xA2u, rd16(m, a2 + 0x62u));                      /* 0x005A02 move.w $62(a2), $a2(a2) */
    r->a[0] = rd32(m, a2 + 0x78u);                                 /* 0x005A08 movea.l $78(a2), a0 */
    r->pc = 0x00005A0Cu;
    { r->pc = r->a[0]; return 0; }                                                      /* 0x005A0C jmp (a0) */
}
}

int Kk_010522(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint8_t b;

    if (r->pc == 0x01052Eu) goto resume;                           /* back from 0x010490, which waits several frames */
    if ((rd8(m, a2) & 0x80u) == 0u) {                              /* 0x010522..0x010528 btst.b #$7, $0(a2) ; bne.b $1052e */
        push_long(m, r, 0x0001052Eu);                              /* 0x01052A jsr $10490(pc) */
        if (Kk_010490(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                          /* yielded inside the callee: the task goes on there */
    }

resume:
    b = (uint8_t)((uint8_t)(~rd8(m, a2 + 0x66u)) & 0x01u);         /* 0x01052E..0x010534 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
    if (b == 0u) {                                                 /* 0x010538 bne.b $10546 */
        b = (uint8_t)((uint8_t)(~rd8(m, a2 + 0x67u)) & 0x01u);     /* 0x01053A..0x010540 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b != 0u) {                                             /* 0x010544 bne.b $10572 */
            uint8_t p67 = rd8(m, a2 + 0x67u);
            if ((rd8(m, a2 + 0x0Cu) & 0x01u) != 0u) {              /* 0x010572..0x010578 */
                if ((p67 & 0x04u) == 0u) {                         /* 0x01057A..0x010580 */
                    wr16(m, a2 + 0x58u, 0x0035u);                  /* 0x0105AC..0x0105B2 move.w #$35 ; bra.b $105bc */
                    return sKk_005946_common(m, r, 2);             /* 0x0105BC jmp $597a.w */
                }
                if ((p67 & 0x08u) == 0u) {                         /* 0x010582..0x010588 */
                    wr16(m, a2 + 0x58u, 0x0034u);                  /* 0x0105A4..0x0105AA move.w #$34 ; bra.b $105b8 */
                    return sKk_005946_common(m, r, 1);             /* 0x0105B8 jmp $5960.w */
                }
                goto L_01059C;                                     /* 0x01058A bra.b $1059c */
            } else {
                if ((p67 & 0x04u) == 0u) {                         /* 0x01058C..0x010592 */
                    wr16(m, a2 + 0x58u, 0x0034u);                  /* 0x0105A4..0x0105AA move.w #$34 ; bra.b $105b8 */
                    return sKk_005946_common(m, r, 1);             /* 0x0105B8 jmp $5960.w */
                }
                if ((p67 & 0x08u) == 0u) {                         /* 0x010594..0x01059A */
                    wr16(m, a2 + 0x58u, 0x0035u);                  /* 0x0105AC..0x0105B2 move.w #$35 ; bra.b $105bc */
                    return sKk_005946_common(m, r, 2);             /* 0x0105BC jmp $597a.w */
                }
            }
L_01059C:
            wr16(m, a2 + 0x58u, 0x0033u);                              /* 0x01059C..0x0105A2 move.w #$33, $58(a2) ; bra.b $105b4 */
            return sKk_005946_common(m, r, 0);                     /* 0x0105B4 jmp $5946.w */
        }
    }

    return (r->pc = 0x0058B8u, Kk_0058B8(m, r));                                       /* 0x010546 jmp $58b8.w */
}
