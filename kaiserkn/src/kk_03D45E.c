/* ROM 0x03D45E: 8-slot sprite animation task; clears slots at A5+0x4488 to 0xFFFF, then loops yielding via 0x000A86 and updating/drawing active slots with Kk_003E34. */
#include "kk_auto.h"

int Kk_03D45E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint16_t d7w;

    switch (r->pc) {
    case 0x0003D45Eu:
        goto L_03D45E;
    case 0x0003D47Au:
        goto L_03D47A;
    default:
        return -1;
    }

L_03D45E:
    a6 = a5 + 0x4488u;                                             /* 0x03D45E lea.l $4488(a5),a6 */
    r->d[7] = 7u;                                                  /* 0x03D462 moveq #$7,d7 */
    r->d[4] = 0u;                                                  /* 0x03D464 moveq #$0,d4 */
    r->d[6] = 0xFFFFFFFFu;                                         /* 0x03D466 moveq #$ff,d6 */
    d7w = 7u;
    for (;;) {
        wr16(m, a6, (uint16_t)r->d[6]);                            /* 0x03D468 move.w d6,(a6) */
        a6 += 0x10u;                                               /* 0x03D46A lea.l $10(a6),a6 */
        if (d7w-- == 0u) {                                         /* 0x03D46E dbra d7,$3d468 */
            break;
        }
    }
    r->d[7] = set_word(r->d[7], d7w);
    r->a[6] = a6;

L_03D472:
    push_word(m, r, 1u);                                           /* 0x03D472 move.w #$1,-(a7) */
    push_long(m, r, 0x0003D47Au);                                  /* 0x03D476 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_03D47A:
    r->a[7] += 2u;                                                 /* 0x03D47A addq.l #$2,a7 */
    r->d[7] = 7u;                                                  /* 0x03D47C moveq #$7,d7 */
    d7w = 7u;
    a6 = a5 + 0x4488u;                                             /* 0x03D47E lea.l $4488(a5),a6 */
    for (;;) {
        uint16_t d4w = rd16(m, a6);                                /* 0x03D482 move.w (a6),d4 */
        r->d[4] = set_word(r->d[4], d4w);
        if ((int16_t)d4w >= 0) {                                   /* 0x03D484 bmi.b $3d4c4 */
            /* 0x03D486..0x03D4C0 (no capture reaches it yet, not counted) */
            uint32_t a0;
            uint8_t d6b, cnt;
            uint16_t d0w;
            d4w = (uint16_t)(d4w + 0x0020u);                       /* 0x03D486 addi.w #$20,d4 */
            r->d[4] = set_word(r->d[4], d4w);
            r->d[2] = set_word(r->d[2], rd16(m, a6 + 2u));         /* 0x03D48A move.w $2(a6),d2 */
            r->d[3] = set_word(r->d[3], rd16(m, a6 + 4u));         /* 0x03D48E move.w $4(a6),d3 */
            r->d[5] = set_word(r->d[5], rd16(m, a6 + 6u));         /* 0x03D492 move.w $6(a6),d5 */
            a0 = rd32(m, a6 + 8u);                                 /* 0x03D496 movea.l $8(a6),a0 */
            d6b = rd8(m, a0++);                                    /* 0x03D49A move.b (a0)+,d6 */
            r->d[6] = (r->d[6] & 0xFFFFFF00u) | d6b;
            r->d[0] = 0u;                                          /* 0x03D49C moveq #$0,d0 */
            d0w = rd8(m, a0++);                                    /* 0x03D49E move.b (a0)+,d0 */
            d0w = (uint16_t)(d0w + rd16(m, a6 + 0x0Cu));           /* 0x03D4A0 add.w $c(a6),d0 */
            r->d[0] = set_word(r->d[0], d0w);
            r->a[0] = a0;
            cnt = (uint8_t)(rd8(m, a6 + 0x0Eu) + 1u);              /* 0x03D4A4 addq.b #$1,$e(a6) */
            wr8(m, a6 + 0x0Eu, cnt);
            if (d6b < cnt) {                                       /* 0x03D4A8..0x03D4AC cmp.b $e(a6),d6 ; bcc.b $3d4c0 */
                if ((int8_t)rd8(m, a0) >= 0) {                     /* 0x03D4AE..0x03D4B0 tst.b (a0) ; bmi.b $3d4bc */
                    wr32(m, a6 + 8u, a0);                          /* 0x03D4B2 move.l a0,$8(a6) */
                    wr8(m, a6 + 0x0Eu, 0u);                        /* 0x03D4B6 clr.b $e(a6) */
                } else {
                    wr16(m, a6, 0xFFFFu);                          /* 0x03D4BC move.w #$ffff,(a6) */
                }
            }
            r->a[6] = a6;
            push_long(m, r, 0x0003D4C4u);                          /* 0x03D4C0 jsr $3e34.w */
            if (Kk_003E34(m, r) < 0) {
                return -1;
            }
        }
        a6 += 0x10u;                                               /* 0x03D4C4 lea.l $10(a6),a6 */
        if (d7w-- == 0u) {                                         /* 0x03D4C8 dbra d7,$3d482 */
            break;
        }
    }
    r->d[7] = set_word(r->d[7], d7w);
    r->a[6] = a6;
    goto L_03D472;                                                 /* 0x03D4CC bra.b $3d472 */
}
