/* ROM 0x0627CC: step timer slot 0 via 0x05E6FA and pack result into D4 (or load 0x0627FC into A2 if byte <= 3). */
#include "kk_auto.h"

/* ROM 0x05E6FA: decrement/step timer slot D0 & 3 (table 0x05E6FE) and return current value in D0.w. */
static int sKk_05E6FA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 8u;                                 /* 0x05E6FA bra.w $5e67c ; 0x05E67C movem.l d1/a0,-(a7) */
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0;
    uint16_t idx, cnt;

    r->a[7] = sp;
    wr32(m, sp + 0u, d1);
    wr32(m, sp + 4u, r->a[0]);

    idx = (uint16_t)((d0 & 0x0003u) * 4u);                      /* 0x05E680..0x05E686 andi.w #$3,d0 ; add.w d0,d0 ; add.w d0,d0 */
    d0 = set_word(d0, idx);
    a0 = rd32(m, 0x0005E6FEu + (uint32_t)(int32_t)(int16_t)idx);/* 0x05E688..0x05E68E lea.l $5e6fe.l,a0 ; movea.l (a0,d0.w),a0 */

    if ((int32_t)rd32(m, a0) < 0) {                             /* 0x05E692..0x05E694 tst.l (a0) ; bmi.w $5e6de */
        goto L_05E6DE;
    }

    d1 = (d1 & 0xFFFFFF00u) | rd8(m, a0);                       /* 0x05E698 move.b (a0),d1 */
    if ((int8_t)(d1 & 0xFFu) < (int8_t)rd8(m, a0 + 1u)) {       /* 0x05E69A..0x05E69E cmp.b $1(a0),d1 ; blt.w $5e6ee */
        /* 0x05E6EE (no capture reaches it yet, not counted) */
        goto L_05E6EE;
    }

    wr8(m, a0, 0u);                                             /* 0x05E6A2 clr.b (a0) */
    d0 = set_word(d0, (uint16_t)rd8(m, a0 + 2u));               /* 0x05E6A4..0x05E6A8 move.b $2(a0),d0 ; andi.w #$ff,d0 */
    cnt = (uint16_t)(d0 & 0xFFFFu);
    for (;;) {
        uint8_t v = (uint8_t)(rd8(m, a0 + 4u) - 1u);            /* 0x05E6AC subq.b #$1,$4(a0) */
        wr8(m, a0 + 4u, v);
        d1 = (d1 & 0xFFFFFF00u) | v;                            /* 0x05E6B0 move.b $4(a0),d1 */
        if (v == rd8(m, a0 + 6u)) {                             /* 0x05E6B4..0x05E6B8 cmp.b $6(a0),d1 ; beq.w $5e6de */
            d0 = set_word(d0, cnt);
            goto L_05E6DE;
        }
        cnt = (uint16_t)(cnt - 1u);                             /* 0x05E6BC dbra d0,$5e6ac */
        if (cnt == 0xFFFFu) {
            d0 = set_word(d0, 0xFFFFu);
            break;
        }
    }

    d0 = set_word(d0, (uint16_t)rd8(m, a0 + 3u));               /* 0x05E6C0..0x05E6C4 move.b $3(a0),d0 ; andi.w #$ff,d0 */
    cnt = (uint16_t)(d0 & 0xFFFFu);
    for (;;) {
        uint8_t v = (uint8_t)(rd8(m, a0 + 5u) - 1u);            /* 0x05E6C8 subq.b #$1,$5(a0) */
        wr8(m, a0 + 5u, v);
        d1 = (d1 & 0xFFFFFF00u) | v;                            /* 0x05E6CC move.b $5(a0),d1 */
        if (v == rd8(m, a0 + 7u)) {                             /* 0x05E6D0..0x05E6D4 cmp.b $7(a0),d1 ; beq.w $5e6de */
            /* 0x05E6DE (no capture reaches it yet, not counted) */
            d0 = set_word(d0, cnt);
            goto L_05E6DE;
        }
        cnt = (uint16_t)(cnt - 1u);                             /* 0x05E6D8 dbra d0,$5e6c8 */
        if (cnt == 0xFFFFu) {
            d0 = set_word(d0, 0xFFFFu);
            break;
        }
    }
    goto L_05E6EE;                                              /* 0x05E6DC bra.b $5e6ee */

L_05E6DE:
    d0 = set_word(d0, rd16(m, a0 + 6u));                        /* 0x05E6DE move.w $6(a0),d0 */
    wr32(m, a0, 0xFFFFFFFFu);                                   /* 0x05E6E2 move.l #$ffffffff,(a0) */
    goto L_05E6E8;

L_05E6EE:
    wr8(m, a0, (uint8_t)(rd8(m, a0) + 1u));                     /* 0x05E6EE addq.b #$1,(a0) */
    d0 = set_word(d0, rd16(m, a0 + 4u));                        /* 0x05E6F0 move.w $4(a0),d0 */

L_05E6E8:
    r->d[0] = d0;
    r->d[1] = rd32(m, sp + 0u);                                 /* 0x05E6E8 / 0x05E6F4 movem.l (a7)+,d1/a0 */
    r->a[0] = rd32(m, sp + 4u);
    r->a[7] = sp + 8u + 4u;                                     /* 0x05E6EC / 0x05E6F8 rts */
    return 0;
}

int Kk_0627CC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                   /* 0x0627CC movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0u);                            /* 0x0627D0 move.w #$0,d0 */
    push_long(m, r, 0x000627DAu);                               /* 0x0627D4 jsr $5e6fa.l */
    if (sKk_05E6FA(m, r) < 0) {
        return -1;
    }

    if ((uint8_t)(r->d[0] & 0xFFu) <= 3u) {                     /* 0x0627DA..0x0627DE cmpi.b #$3,d0 ; bls.w $627f0 */
        r->a[2] = 0x000627FCu;                                  /* 0x0627F0 lea.l $627fc(pc),a2 */
        r->d[4] = 1u;                                           /* 0x0627F4 moveq #$1,d4 */
    } else {
        uint32_t d4 = set_word(r->d[4], (uint16_t)(r->d[0] & 0xFFFFu)); /* 0x0627E2 move.w d0,d4 */
        d4 = (d4 >> 16) | (d4 << 16);                           /* 0x0627E4 swap d4 */
        r->d[4] = set_word(d4, 1u);                             /* 0x0627E6 move.w #$1,d4 */
    }

    r->d[0] = rd32(m, r->a[7]);                                 /* 0x0627EA / 0x0627F6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                              /* 0x0627EE / 0x0627FA rts */
    return 0;
}
