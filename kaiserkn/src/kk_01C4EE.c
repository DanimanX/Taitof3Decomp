/* ROM 0x01C4EE: run fighter state 0x49 (table 0x01B8C6): init anim 0x49, face opponent via Kk_0076F0, play sounds 0xB8/0xBC, spawn task 0x26, animate via Kk_0066DE, and exit to 0x01B8B8. */
#include "kk_auto.h"

int Kk_01C4EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x01C532u: goto L_01C532;                                               /* the same attack with another animation */
    case 0x01C4FCu:
        wr16(m, a2 + 0x5Au, 0x004Au);                              /* 0x01C4FC move.w #$4a,$5a(a2) */
        r->d[7] = 0x00020000u;                                     /* 0x01C502 move.l #$20000,d7 ; 0x01C508 bra.b $1c532 */
        break;
    case 0x01C50Au:
        wr16(m, a2 + 0x5Au, 0x004Bu);                              /* 0x01C50A move.w #$4b,$5a(a2) */
        r->d[7] = 0x00020000u;                                     /* 0x01C510 move.l #$20000,d7 ; 0x01C516 bra.b $1c532 */
        break;
    case 0x01C518u:
        wr16(m, a2 + 0x5Au, 0x004Cu);                              /* 0x01C518 move.w #$4c,$5a(a2) */
        r->d[7] = 0x00020000u;                                     /* 0x01C51E move.l #$20000,d7 ; 0x01C524 bra.b $1c532 */
        break;
    default:
        wr16(m, a2 + 0x5Au, 0x0049u);                              /* 0x01C4EE move.w #$49,$5a(a2) */
        r->d[7] = 0x00020000u;                                     /* 0x01C4F4 move.l #$20000,d7 ; 0x01C4FA bra.b $1c532 */
        break;
    }
L_01C532:
    push_long(m, r, 0x0001C536u);                                  /* 0x01C532 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0001C53Au);                                  /* 0x01C536 jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0) {
        return -1;
    }

    wr32(m, a2 + 0x34u, 0u);                                       /* 0x01C53A clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x01C53E clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x01C542 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x01C546 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x01C54A clr.w $62(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x01C54E move.w #$b,$10(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x01C554 clr.w $54(a2) */
    wr16(m, a2 + 0x1Eu, rd16(m, a2 + 0x22u));                      /* 0x01C558 move.w $22(a2),$1e(a2) */
    wr16(m, a2 + 0xA8u, 0x0030u);                                  /* 0x01C55E move.w #$30,$a8(a2) */

    while (rd8(m, r->a[4] + 6u) == 0u) {                           /* 0x01C564..0x01C568 tst.b $6(a4) ; bne.b $1c570 */
        push_long(m, r, 0x0001C56Eu);                              /* 0x01C56A jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x01C56E */
    }

    push_long(m, r, r->d[0]);                                      /* 0x01C570 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00B8u);                          /* 0x01C574 move.w #$b8,d0 */
    push_long(m, r, 0x0001C57Eu);                                  /* 0x01C578 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01C57E movem.l (a7)+,d0 */
    r->a[7] += 4u;

    push_long(m, r, r->d[0]);                                      /* 0x01C582 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00BCu);                          /* 0x01C586 move.w #$bc,d0 */
    push_long(m, r, 0x0001C590u);                                  /* 0x01C58A jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x01C590 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr32(m, a2 + 0x34u, r->d[7]);                                  /* 0x01C594 move.l d7,$34(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x01C598..0x01C59E btst.b #$0,$c(a2) ; beq.b $1c5a4 */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x01C5A0 neg.l $34(a2) */
    }

    while (rd16(m, a2 + 0x5Eu) == 0u) {                            /* 0x01C5A4..0x01C5A8 tst.w $5e(a2) ; bne.b $1c5dc */
        uint16_t d0w;
        if (rd32(m, a2 + 0x34u) != 0u && rd8(m, r->a[4] + 6u) == 2u) { /* 0x01C5AA..0x01C5B6 */
            wr32(m, a2 + 0x34u, 0u);                               /* 0x01C5B8 clr.l $34(a2) */
        }
        d0w = (uint16_t)(rd16(m, a2 + 0x62u) & 7u);                /* 0x01C5BC..0x01C5C0 move.w $62(a2),d0 ; andi.w #$7,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x01C5C4 bne.b $1c5d6 */
            r->d[0] = set_word(r->d[0], rd16(m, a2 + 4u));         /* 0x01C5C6 move.w $4(a2),d0 */
            push_long(m, r, r->d[0]);                              /* 0x01C5CA move.l d0,-(a7) */
            push_word(m, r, 0x0026u);                              /* 0x01C5CC move.w #$26,-(a7) */
            push_long(m, r, 0x0001C5D4u);                          /* 0x01C5D0 jsr $cc4.w */
            if (Kk_000CC4(m, r) < 0) {
                return -1;
            }
            r->a[7] += 6u;                                         /* 0x01C5D4 addq.l #$6,a7 */
        }
        push_long(m, r, 0x0001C5DAu);                              /* 0x01C5D6 jsr $66de.w */
        r->pc = 0x0066DEu;
        if (Kk_0066DE(m, r) < 0) {
            return -1;
        }
        if (r->pc == 0x000A86u) return 0;                      /* yielded: the task resumes at 0x01C5DA */
    }

    wr16(m, a2 + 0x5Eu, 0u);                                       /* 0x01C5DC clr.w $5e(a2) */
    r->pc = 0x0001B8B8u;
    return 0;                                                      /* 0x01C5E0 bra.w $1b8b8 (dispatcher, stack untouched) */
}
