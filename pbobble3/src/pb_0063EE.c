/* ROM 0x0063EE: service menu slow-motion / frame-delay editor loop; adjusts delay D1 via Pb_00A154, displays value or "SLOW OFF" in VRAM 0x61C000, and yields via trap #5. */
#include "pb_auto.h"

int Pb_0063EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp, a0, a1;
    uint16_t d0w, d1w;
    int rc;

    switch (r->pc) {
    case 0x000063EEu: goto L_0063EE;
    case 0x000063F0u: goto L_0063F0;
    default: return -1;
    }

L_0063EE:
    {
        uint32_t sp = r->a[7];                      /* 0x0063EE trap #$5 */
        wr16(m, sp - 2u, 0x0094u);
        wr32(m, sp - 6u, 0x000063F0u);
        wr16(m, sp - 8u, r->sr);
        r->a[7] = sp - 8u;
        r->sr = (r->sr & 0x3FFFu) | 0x2000u;
        r->pc = 0x00001108u;
        return 0;
    }

L_0063F0:
    push_long(m, r, r->d[0]);                       /* 0x0063F0 movem.l d0, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x0063F4 movem.l a0, -(a7) */
    push_word(m, r, 0x0400u);                       /* 0x0063F8 move.w #$400, -(a7) */
    push_word(m, r, 0x7800u);                       /* 0x0063FC move.w #$7800, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x006400 move.w #$0, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x006404 move.w d1, -(a7) */
    d0w = (uint16_t)(int16_t)(int8_t)rd8(m, a5 - 0x06ACu); /* 0x006406..0x00640A move.b -$6ac(a5), d0 ; ext.w d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);                           /* 0x00640C move.w d0, -(a7) */
    push_long(m, r, 0x00006414u);                   /* 0x00640E jsr $a154.l */
    if ((rc = Pb_00A154(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x006414 lea.l $a(a7), a7 */

    r->a[0] = rd32(m, r->a[7]);                     /* 0x006418 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    d1w = (uint16_t)r->d[0];                        /* 0x00641C move.w d0, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->d[0] = rd32(m, r->a[7]);                     /* 0x00641E movem.l (a7)+, d0 */
    r->a[7] += 4u;

    a0 = r->a[0];
    a1 = 0x0061C000u;                               /* 0x006422 lea.l $61c000.l, a1 */
    d0w = (uint16_t)(rd16(m, a0) + 2u);             /* 0x006428..0x00642A move.w (a0), d0 ; addq.w #$2, d0 */
    a1 += (uint32_t)((int32_t)(int16_t)d0w * 2);    /* 0x00642C lea.l (a1, d0.w * 2), a1 */
    d0w = (uint16_t)(rd16(m, a0 + 2u) + 2u);        /* 0x006430..0x006434 move.w $2(a0), d0 ; addq.w #$2, d0 */
    d0w = (uint16_t)(d0w << 7);                     /* 0x006436 lsl.w #$7, d0 */
    a1 += (uint32_t)(int32_t)(int16_t)d0w;          /* 0x006438 adda.w d0, a1 */

    r->d[0] = (uint32_t)d1w;                        /* 0x00643A..0x00643C moveq #$0, d0 ; move.w d1, d0 */
    r->a[1] = a1;
    if (d1w == 0u) {                                /* 0x00643E bne.w $645c */
        push_word(m, r, 0x0003u);                   /* 0x006442 move.w #$3, -(a7) */
        push_long(m, r, a1);                        /* 0x006446 move.l a1, -(a7) */
        push_long(m, r, 0x000064E0u);               /* 0x006448 move.l #$64e0, -(a7) */
        push_long(m, r, 0x00006454u);               /* 0x00644E jsr $5688.l */
        if ((rc = Pb_005688(m, r)) < 0) return rc;
        r->a[7] += 10u;                             /* 0x006454 lea.l $a(a7), a7 */
    } else {                                        /* 0x006458 bra.w $649e */
        d0w = (uint16_t)(d1w >> 10);                /* 0x00645C..0x00645E lsr.w #$8, d0 ; lsr.w #$2, d0 */
        r->d[0] = set_word(r->d[0], d0w);

        save_sp = r->a[7] - 20u;                    /* 0x006460 movem.l d0-d2/a0-a1, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->d[2]);
        wr32(m, save_sp + 12u, r->a[0]);
        wr32(m, save_sp + 16u, r->a[1]);

        push_word(m, r, 0x0005u);                   /* 0x006464 move.w #$5, -(a7) */
        push_long(m, r, 0x00000004u);               /* 0x006468 move.l #$4, -(a7) */
        push_long(m, r, r->d[0]);                   /* 0x00646E move.l d0, -(a7) */
        push_long(m, r, a1);                        /* 0x006470 move.l a1, -(a7) */
        push_long(m, r, 0x00006478u);               /* 0x006472 jsr $a1e0.l */
        if ((rc = Pb_00A1E0(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* 0x006478 lea.l $e(a7), a7 */

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x00647C movem.l (a7)+, d0-d2/a0-a1 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->d[2] = rd32(m, save_sp + 8u);
        r->a[0] = rd32(m, save_sp + 12u);
        r->a[1] = rd32(m, save_sp + 16u);
        r->a[7] = save_sp + 20u;

        d0w = (uint16_t)((uint16_t)r->d[1] >> 8);   /* 0x006480..0x006482 move.w d1, d0 ; lsr.w #$8, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[1] += 0x0Au;                           /* 0x006484 lea.l $a(a1), a1 */
        push_word(m, r, 0x0008u);                   /* 0x006488 move.w #$8, -(a7) */
        push_long(m, r, r->a[1]);                   /* 0x00648C move.l a1, -(a7) */
        push_word(m, r, 0x0003u);                   /* 0x00648E move.w #$3, -(a7) */
        push_long(m, r, r->d[0]);                   /* 0x006492 move.l d0, -(a7) */
        push_long(m, r, 0x0000649Au);               /* 0x006494 jsr $56b2.l */
        if ((rc = Pb_0056B2(m, r)) < 0) return rc;
        r->a[7] += 12u;                             /* 0x00649A lea.l $c(a7), a7 */
    }

    if ((rd8(m, a5 - 0x06ABu) & 0x20u) != 0u) {     /* 0x00649E..0x0064A4 btst.b #$5, -$6ab(a5) ; bne.w $64be (no capture reaches it yet, not counted) */
        goto L_0064BE;
    }
    if ((rd8(m, a5 - 0x06ABu) & 0x10u) != 0u) {     /* 0x0064A8..0x0064AE btst.b #$4, -$6ab(a5) ; bne.w $64b6 (no capture reaches it yet, not counted) */
        d1w = (uint16_t)r->d[1];                    /* 0x0064B6 add.w d1, d1 (no capture reaches it yet, not counted) */
        d1w = (uint16_t)(0u - (uint16_t)(d1w + d1w)); /* 0x0064B8 neg.w d1 (no capture reaches it yet, not counted) */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, a5 - 0x058Eu, d1w);                 /* 0x0064BA move.w d1, -$58e(a5) (no capture reaches it yet, not counted) */
        goto L_0064BE;
    }
    r->pc = 0x000063EEu;                            /* 0x0064B2 bra.w $63ee (yields at 0x0063EE) */
    return 0;

L_0064BE:
    push_long(m, r, r->a[0]);                       /* 0x0064BE move.l a0, -(a7) (no capture reaches it yet, not counted) */
    push_word(m, r, 0x0004u);                       /* 0x0064C0 move.w #$4, -(a7) (no capture reaches it yet, not counted) */
    push_word(m, r, 0x000Cu);                       /* 0x0064C4 move.w #$c, -(a7) (no capture reaches it yet, not counted) */
    push_long(m, r, 0x000064CEu);                   /* 0x0064C8 jsr $604a.l (no capture reaches it yet, not counted) */
    if ((rc = Pb_00604A(m, r)) < 0) return rc;
    r->a[7] += 8u;                                  /* 0x0064CE lea.l $8(a7), a7 (no capture reaches it yet, not counted) */
    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0064D2 movem.l (a7)+, d0-d1/a0-a1 (no capture reaches it yet, not counted) */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->pc = 0x000064D6u;                            /* 0x0064D6 rts (no capture reaches it yet, not counted) */
    return 0;
}
