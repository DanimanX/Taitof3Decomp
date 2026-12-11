/* ROM 0x09D486: initialize the four-turret boss/midboss object at A4, set its
 * update state to 0x09D51A, and fall through into its active frame tick. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t d0, uint16_t d2)
{
    int32_t q, rem;

    if (d2 == 0u) {
        return d0;
    }
    q = (int32_t)d0 / (int32_t)(int16_t)d2;
    rem = (int32_t)d0 % (int32_t)(int16_t)d2;
    if (q < -32768 || q > 32767) {
        return d0;
    }
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

/* ROM 0x02A0D4: D0 = (D0 / [A5-0x40FC]), D1 = (D1 - [A5-0x4100]) / [A5-0x40FC]. */
static int sGl_02A0D4(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2 = rd16(m, r->a[5] - 0x40FCu);                  /* 0x02A0D4 move.w -$40fc(a5),d2 */

    r->d[2] = set_word(r->d[2], d2);
    r->d[0] = divs_w(r->d[0], d2);                             /* 0x02A0D8 divs.w d2,d0 */
    r->d[1] = r->d[1] - rd32(m, r->a[5] - 0x4100u);            /* 0x02A0DA sub.l -$4100(a5),d1 */
    r->d[1] = divs_w(r->d[1], d2);                             /* 0x02A0DE divs.w d2,d1 */
    r->a[7] += 4u;                                             /* 0x02A0E0 rts */
    return 0;
}

/* ROM 0x0307F4: Read the hit masks stored in the object. */
static int sGl_0307F4(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[4] + 0x3Cu;                                 /* 0x0307F4 lea.l $3c(a4),a0 */
    return Gl_0307F8(m, r);
}

int Gl_09D486(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, a3, d0;
    uint16_t d1w, d3w, d7w, hp;

    wr16(m, a4 + 0x36u, 0x07DFu);                              /* 0x09D486 move.w #$7df,$36(a4) */
    wr32(m, a4 + 0x14u, rd32(m, a4 + 0x14u) + 0x4000u);        /* 0x09D48C addi.l #$4000,$14(a4) */
    r->d[0] = rd32(m, a4 + 0x08u);                             /* 0x09D494 move.l $8(a4),d0 */
    r->d[1] = rd32(m, a4 + 0x14u);                             /* 0x09D498 move.l $14(a4),d1 */
    push_long(m, r, 0x0009D4A2u);                              /* 0x09D49C jsr $2a0d4.l */
    if (sGl_02A0D4(m, r) < 0) {
        return -1;
    }
    wr16(m, a4 + 0x48u, (uint16_t)r->d[0]);                    /* 0x09D4A2 movem.w d0-d1,$48(a4) */
    wr16(m, a4 + 0x4Au, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x46u, 0x0026u);                              /* 0x09D4A8 move.w #$26,$46(a4) */
    wr16(m, a4 + 0x62u, 0u);                                   /* 0x09D4AE clr.w $62(a4) */
    wr8(m, a4 + 0x64u, 0u);                                    /* 0x09D4B2 sf.b $64(a4) */
    wr16(m, a4 + 0x6Cu, 0u);                                   /* 0x09D4B6 clr.w $6c(a4) */
    wr32(m, a4 + 0x68u, 0u);                                   /* 0x09D4BA clr.l $68(a4) */

    d7w = 3u;                                                  /* 0x09D4BE moveq #$3,d7 */
    r->d[7] = 3u;
    a3 = a4 + 0x70u;                                           /* 0x09D4C0 lea.l $70(a4),a3 */
    r->d[6] = 0u;                                              /* 0x09D4C4 moveq #$0,d6 */
    a0 = 0x0009D46Eu;                                          /* 0x09D4C6 lea.l $9d46e(pc),a0 */
    do {
        uint16_t w;
        uint8_t b;
        wr16(m, a3 + 0x00u, d7w);                              /* 0x09D4CA move.w d7,(a3) */
        wr16(m, a3 + 0x02u, 0xFFFFu);                          /* 0x09D4CC move.w #$ffff,$2(a3) */
        wr16(m, a3 + 0x04u, rd16(m, a0));                      /* 0x09D4D2 move.w (a0)+,$4(a3) */
        a0 += 2u;
        wr16(m, a3 + 0x06u, rd16(m, a0));                      /* 0x09D4D6 move.w (a0)+,$6(a3) */
        a0 += 2u;
        wr16(m, a3 + 0x08u, 0u);                               /* 0x09D4DA move.w d6,$8(a3) */
        w = rd16(m, a0);                                       /* 0x09D4DE move.w (a0)+,d0 */
        a0 += 2u;
        b = (uint8_t)w;                                        /* 0x09D4E0 move.b d0,d1 */
        w = (uint16_t)((w << 8) + 0x80u);                      /* 0x09D4E2..09D4E4 */
        r->d[0] = set_word(r->d[0], w);
        wr16(m, a3 + 0x0Cu, w);                                /* 0x09D4E8 move.w d0,$c(a3) */
        wr8(m, a3 + 0x0Bu, 0u);                                /* 0x09D4EC clr.b $b(a3) */
        b = (uint8_t)(b + 0x80u);                              /* 0x09D4F0 addi.b #$80,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | b;
        wr8(m, a3 + 0x0Au, b);                                 /* 0x09D4F4 move.b d1,$a(a3) */
        wr16(m, a3 + 0x0Eu, 0x006Fu);                          /* 0x09D4F8 move.w #$6f,$e(a3) */
        wr32(m, a3 + 0x10u, 0u);                               /* 0x09D4FE move.l d6,$10(a3) */
        wr32(m, a3 + 0x14u, 0x0FFF0FFFu);                      /* 0x09D502 move.l #$fff0fff,$14(a3) */
        a3 += 0x18u;                                           /* 0x09D50A lea.l $18(a3),a3 */
        d7w = (uint16_t)(d7w - 1u);                            /* 0x09D50E dbra d7,$9d4ca */
    } while (d7w != 0xFFFFu);
    r->d[7] = set_word(r->d[7], d7w);
    r->a[3] = a3;
    r->a[0] = a0;

    wr32(m, a4 + 0x04u, 0x0009D51Au);                          /* 0x09D512 move.l #$9d51a,$4(a4) */

    /* 0x09D51A: active frame update */
    d0 = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u);          /* 0x09D51A..09D51E */
    wr32(m, a4 + 0x0Cu, d0);                                   /* 0x09D522 move.l d0,$c(a4) */
    r->d[0] = d0;
    push_long(m, r, 0x0009D52Au);                              /* 0x09D526 jsr $9d6c6(pc) */
    if (Gl_09D6C6(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0009D530u);                              /* 0x09D52A jsr $307f4.l */
    if (sGl_0307F4(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[1] != 0u) {                             /* 0x09D530 beq.b $9d550 */
        uint16_t dmg = (uint16_t)(r->d[1] & 0x3FFFu);          /* 0x09D532..09D534 */
        r->d[0] = set_word(r->d[0], dmg);
        hp = (uint16_t)(rd16(m, a4 + 0x36u) - dmg);            /* 0x09D538 sub.w d0,$36(a4) */
        wr16(m, a4 + 0x36u, hp);
        if ((int16_t)hp < 0) {                                 /* 0x09D53C bmi.w $9d58e */
            return -1; /* 0x09D58E (no capture reaches it yet, not counted) */
        }
        if (rd8(m, a4 + 0x3Au) == 0u) {                        /* 0x09D540 tst.b $3a(a4) ; bne.b $9d550 */
            wr8(m, a4 + 0x3Au, 0xFFu);                         /* 0x09D546 st.b $3a(a4) */
            d3w = 2u;                                          /* 0x09D54A move.w #$2,d3 */
            goto draw;                                         /* 0x09D54E bra.b $9d558 */
        }
    }
    wr8(m, a4 + 0x3Au, 0u);                                    /* 0x09D550 sf.b $3a(a4) */
    d3w = rd16(m, a4 + 0x46u);                                 /* 0x09D554 move.w $46(a4),d3 */

draw:
    r->d[3] = set_word(r->d[3], d3w);
    wr16(m, a4 + 0x6Cu, (uint16_t)(rd16(m, a4 + 0x6Cu) + 1u)); /* 0x09D558 addq.w #$1,$6c(a4) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09D55C movem.w $48(a4),d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->a[0] = 0x000C4A1Cu;                                     /* 0x09D562 lea.l $c4a1c.l,a0 */
    push_long(m, r, 0x0009D56Eu);                              /* 0x09D568 jsr $2a454.l */
    if (Gl_02A454(m, r) < 0) {
        return -1;
    }
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);                    /* 0x09D56E movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);
    d1w = (uint16_t)r->d[1];
    if ((int16_t)d1w <= (int16_t)0xFF20u) {                    /* 0x09D574 cmpi.w #$ff20,d1 ; ble.w $9d6a4 */
        return -1; /* 0x09D6A4 (no capture reaches it yet, not counted) */
    }
    r->d[4] = 0u;                                              /* 0x09D57C moveq #$0,d4 */
    r->d[2] = 4u;                                              /* 0x09D57E moveq #$4,d2 */
    return Gl_03058A(m, r);                                    /* 0x09D580 jmp $3058a.l */
}
