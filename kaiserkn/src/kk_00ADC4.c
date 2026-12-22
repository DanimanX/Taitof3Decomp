/* ROM 0x00ADC4: draw "TO CONTINUE / ADD N COIN(S)" prompt in tilemap RAM, or clear prompt and draw sprite 0x1375. */
#include "kk_auto.h"

/* ROM 0x0022B2: write inline NUL-terminated byte string at (SP) backwards as words to -(A0) and advance return PC. */
static int sub_0022B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = rd32(m, r->a[7]);                                /* 0x0022B2 movea.l (a7),a1 */
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];
    uint32_t next_pc;

    for (;;) {
        uint8_t b = rd8(m, a1);                                    /* 0x0022B4 move.b (a1)+,d6 */
        a1 += 1u;
        d6 = (d6 & 0xFFFFFF00u) | b;
        if (b == 0u) {                                             /* 0x0022B6 beq.b $22bc */
            break;
        }
        a0 -= 2u;                                                  /* 0x0022B8 move.w d6,-(a0) */
        wr16(m, a0, (uint16_t)d6);
    }

    next_pc = (a1 + 1u) & ~1u;                                     /* 0x0022BC..0x0022C0 exg d6,a1 ; addq.l #1,d6 ; bclr #0,d6 */
    wr32(m, r->a[7], next_pc);                                     /* 0x0022C4 move.l d6,(a7) */
    r->a[0] = a0;
    r->a[1] = next_pc;                                             /* 0x0022C6 exg d6,a1 */
    r->d[6] = d6;
    r->a[7] += 4u;                                                 /* 0x0022C8 rts */
    return 0;
}

/* ROM 0x00233C / 0x002344: divide D4 by D7.w and write leading-space or ASCII digit to -(A0), updating D5/D6/D4. */
static void sub_00233C(const f3mem_t *m, f3regs_t *r, uint16_t d7w, uint32_t ret_pc, int force_digit)
{
    uint32_t d4 = r->d[4];
    uint16_t d5w = (uint16_t)r->d[5];
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];

    push_long(m, r, ret_pc);
    if (!force_digit) {
        uint16_t q = (uint16_t)(d4 / d7w);                         /* 0x00233C divu.w d7,d4 */
        uint16_t rem = (uint16_t)(d4 % d7w);
        d4 = ((uint32_t)rem << 16) | q;
        if (q == 0u) {                                             /* 0x00233E bne.b $2344 */
            d6 = (d6 & 0xFFFFFF00u) | (uint8_t)d5w;                /* 0x002340 move.b d5,d6 */
            a0 -= 2u;                                              /* 0x00234C move.w d6,-(a0) */
            wr16(m, a0, (uint16_t)d6);
            d4 = (uint32_t)(int32_t)(int16_t)(d4 >> 16);           /* 0x00234E..0x002350 swap d4 ; ext.l d4 */
            r->d[4] = d4;
            r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
            r->d[6] = d6;
            r->a[0] = a0;
            r->a[7] += 4u;                                         /* 0x002352 rts */
            return;
        }
    }
    d5w = 0x0030u;                                                 /* 0x002344 move.w #$30,d5 */
    d6 = (d6 & 0xFFFFFF00u) | (uint8_t)d4;                         /* 0x002348 move.b d4,d6 */
    d6 = (d6 & 0xFFFF0000u) | (uint16_t)((uint16_t)d6 + d5w);     /* 0x00234A add.w d5,d6 */
    a0 -= 2u;                                                      /* 0x00234C move.w d6,-(a0) */
    wr16(m, a0, (uint16_t)d6);
    d4 = (uint32_t)(int32_t)(int16_t)(d4 >> 16);                   /* 0x00234E..0x002350 swap d4 ; ext.l d4 */
    r->d[4] = d4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x002352 rts */
}

/* ROM 0x0022F8: write 3-digit right-aligned decimal of D0.b backwards to -(A0). */
static int sub_0022F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[7] = sp - 16u;                                            /* 0x0022F8 movem.l d4-d7,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);

    r->d[4] = r->d[0] & 0xFFu;                                     /* 0x0022FC..0x0022FE move.l d0,d4 ; andi.l #$ff,d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0020u;                   /* 0x002304 move.w #$20,d5 */

    r->d[7] = 0x64u;                                               /* 0x00232C moveq #$64,d7 */
    sub_00233C(m, r, 0x0064u, 0x00002330u, 0);                     /* 0x00232E bsr.b $233c */
    r->d[7] = 0x0Au;                                               /* 0x002330 moveq #$a,d7 */
    sub_00233C(m, r, 0x000Au, 0x00002334u, 0);                     /* 0x002332 bsr.b $233c */
    sub_00233C(m, r, 0x000Au, 0x00002336u, 1);                     /* 0x002334 bsr.b $2344 */

    r->d[4] = rd32(m, r->a[7] + 0u);                               /* 0x002336 movem.l (a7)+,d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                             /* 0x00233A rts */
    return 0;
}

int Kk_00ADC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint16_t need;

    if (rd16(m, a5 - 0x1E8Cu) != 0u) {                             /* 0x00ADC4..0x00ADC8 tst.w -$1e8c(a5) ; bne.w $ae46 */
        goto L_AE46;
    }

    r->a[0] = 0x0061CE16u;                                         /* 0x00ADCC lea.l $61ce16.l,a0 */
    push_long(m, r, 0x0000ADD6u);                                  /* 0x00ADD2 jsr $22b2.w */
    /* DATA 0x00ADD6-0x00ADE1: "TO CONTINUE", the string that 0x0022B2 reads after its return address */
    sub_0022B2(m, r);

    d0w = rd16(m, a5 - 0x1E4Cu);                                   /* 0x00ADE2 move.w -$1e4c(a5),d0 */
    if (d0w == 0u) {                                               /* 0x00ADE6 bne.b $ae02 ; 0x00ADE8 bra.b $adfe */
        d0w = rd16(m, a5 - 0x1E84u);                               /* 0x00ADFE move.w -$1e84(a5),d0 */
    }
    r->a[0] = 0x0061CE92u;                                         /* 0x00AE02 lea.l $61ce92.l,a0 */
    need = rd16(m, a5 - 0x1E68u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(d0w - need);    /* 0x00AE08 sub.w -$1e68(a5),d0 */
    if ((int16_t)d0w <= (int16_t)need) {                           /* 0x00AE0C ble.b $ae46 */
        goto L_AE46;
    }

    push_long(m, r, 0x0000AE12u);                                  /* 0x00AE0E jsr $22f8.w */
    sub_0022F8(m, r);

    r->a[0] = 0x0061CE96u;                                         /* 0x00AE12 lea.l $61ce96.l,a0 */
    push_long(m, r, 0x0000AE1Cu);                                  /* 0x00AE18 jsr $22b2.w ("ADD ") */
    sub_0022B2(m, r);

    r->a[0] = 0x0061CE8Au;                                         /* 0x00AE22 lea.l $61ce8a.l,a0 */
    if ((uint16_t)r->d[0] == 1u) {                                 /* 0x00AE28..0x00AE2C cmpi.w #$1,d0 ; bne.b $ae3a */
        push_long(m, r, 0x0000AE32u);                              /* 0x00AE2E jsr $22b2.w ("COIN ") */
        sub_0022B2(m, r);
    } else {
        push_long(m, r, 0x0000AE3Eu);                              /* 0x00AE3A jsr $22b2.w ("COINS") */
        sub_0022B2(m, r);
    }
    r->a[7] += 4u;                                                 /* 0x00AE44 rts */
    return 0;

L_AE46:
    push_long(m, r, 0x0000AE4Au);                                  /* 0x00AE46 jsr $ab0c(pc) */
    if (Kk_00AB0C(m, r) < 0) {
        return -1;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x1375u;                   /* 0x00AE4A move.w #$1375,d0 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00FFu;                   /* 0x00AE4E move.w #$ff,d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0340u;                   /* 0x00AE52 move.w #$340,d5 */
    return Kk_003E3C(m, r);                                        /* 0x00AE56 jmp $3e3c.w */
}
