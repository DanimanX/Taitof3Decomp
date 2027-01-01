/* ROM 0x080694: display "PRESS START / TO START" prompt for waiting player in 1P/2P join task (segment-verified). */
#include "pb_auto.h"

int Pb_080694(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00080694u: goto L_080694;
    case 0x000806AEu: goto L_0806AE;
    case 0x0008072Eu: goto L_08072E;
    default: return -1;
    }

L_080694:
    push_word(m, r, 0x0010u);                       /* 0x080694 move.w #$10, -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x080698 move.w #$20, -(a7) */
    push_long(m, r, 0x00086AB4u);                   /* 0x08069C move.l #$86ab4, -(a7) */
    push_long(m, r, 0x000806A8u);                   /* 0x0806A2 jsr $2e0e.l */
    if (Pb_002E0E(m, r) < 0) return -1;
    r->a[7] += 8u;                                  /* 0x0806A8 lea.l $8(a7), a7 */
    r->pc = 0x000806ACu;                            /* 0x0806AC trap #$5 */
    return 0;

L_0806AE:
    push_word(m, r, 0x0000u);                       /* 0x0806AE clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0806B0 clr.w -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0806B2 clr.w -(a7) */
    push_word(m, r, 0x0020u);                       /* 0x0806B4 move.w #$20, -(a7) */
    push_long(m, r, 0x00613000u);                   /* 0x0806B8 pea.l $613000.l */
    push_long(m, r, 0x00025198u);                   /* 0x0806BE move.l #$25198, -(a7) */
    push_long(m, r, 0x000806CAu);                   /* 0x0806C4 jsr $53a0.l */
    if (Pb_0053A0(m, r) < 0) return -1;
    r->a[7] += 16u;                                 /* 0x0806CA lea.l $10(a7), a7 */
    if (rd8(m, a5 - 0x0690u) != 0u) {               /* 0x0806CE..0x0806D2 tst.b -$690(a5) ; bne.b $80738 */
        r->pc = 0x00080738u;                        /* 0x080738 rts */
        return 0;
    }
    r->pc = 0x0008072Cu;                            /* 0x0806D4 bra.w $8072c ; trap #$5 */
    return 0;

L_08072E:
    push_long(m, r, 0x00080734u);                   /* 0x08072E jsr $27e2.l */
    if (Pb_0027E2(m, r) < 0) return -1;
    if ((uint8_t)r->d[0] != 0u) {                   /* 0x080734..0x080736 tst.b d0 ; bne.b $806d8 */
        int16_t d0s = (int16_t)(int8_t)r->d[0];     /* 0x0806D8 ext.w d0 */
        uint16_t d1w;
        uint16_t x;
        uint32_t a0;

        d0s = (int16_t)(d0s - 1);                   /* 0x0806DA subq.w #$1, d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)d0s);
        a0 = rd32(m, 0x00080890u + (uint32_t)((int32_t)d0s * 4)); /* 0x0806DC..0x0806E0 */
        r->a[0] = a0;

        push_word(m, r, 0x0000u);                   /* 0x0806E4 clr.w -(a7) */
        push_long(m, r, 0x0040AF9Eu);               /* 0x0806E6 move.l #$40af9e, -(a7) */
        push_long(m, r, r->a[0]);                   /* 0x0806EC move.l a0, -(a7) */
        push_long(m, r, 0x000806F4u);               /* 0x0806EE jsr $5a16.l */
        if (Pb_005A16(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x0806F4 lea.l $a(a7), a7 */

        d1w = (uint16_t)r->d[0];                    /* 0x0806F8 move.w d0, d1 */
        r->d[1] = set_word(r->d[1], d1w);

        push_word(m, r, 0x0000u);                   /* 0x0806FA clr.w -(a7) */
        push_long(m, r, r->a[0]);                   /* 0x0806FC move.l a0, -(a7) */
        push_long(m, r, 0x0008073Au);               /* 0x0806FE move.l #$8073a, -(a7) */
        push_long(m, r, 0x0008070Au);               /* 0x080704 jsr $5a16.l */
        if (Pb_005A16(m, r) < 0) return -1;
        r->a[7] += 10u;                             /* 0x08070A lea.l $a(a7), a7 */

        x = (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1]); /* 0x08070E add.w d1, d0 */
        x = (uint16_t)(x << 3);                     /* 0x080710 lsl.w #$3, d0 */
        x = (uint16_t)(0u - x);                     /* 0x080712 neg.w d0 */
        x = (uint16_t)(x + 0x0140u);                /* 0x080714 addi.w #$140, d0 */
        x >>= 1;                                    /* 0x080718 lsr.w #$1, d0 */
        r->d[0] = set_word(r->d[0], x);
        r->d[1] = set_word(r->d[1], 0x0070u);       /* 0x08071A move.w #$70, d1 */
        r->a[0] = a5 + 0x2F9Eu;                     /* 0x08071E lea.l $2f9e(a5), a0 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x080722 move.w #$126, d2 */
        push_long(m, r, 0x0008072Cu);               /* 0x080726 jsr $8a8a8.l */
        if (Pb_08A8A8(m, r) < 0) return -1;
        r->pc = 0x0008072Cu;                        /* 0x08072C trap #$5 */
        return 0;
    }

    r->pc = 0x00080738u;                            /* 0x080738 rts */
    return 0;
}
