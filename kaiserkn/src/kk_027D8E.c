/* ROM 0x027D8E: project a 3D sprite from descriptor A4 using trig helpers (0x02A1E0/0x02A182), clip to viewport, and tail-call Kk_003E3C. */
#include "kk_auto.h"

static uint32_t divs_w(uint32_t dividend, int16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t quo;
    int16_t rem;
    if (divisor == 0) { /* never: the caller has already left when the divisor is 0 or less; the CPU would trap */
        return dividend;
    }
    quo = num / divisor;
    if (quo < -32768 || quo > 32767) {
        return dividend;
    }
    rem = (int16_t)(num % divisor);
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)(int16_t)quo;
}

int Kk_027D8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t angle = rd16(m, a4);
    uint16_t radius = rd16(m, a4 + 4u);
    uint32_t d2, d3, d0, d4;
    uint16_t d4w, d0w;
    uint8_t scale;

    r->d[0] = set_word(r->d[0], angle);                            /* 0x027D8E move.w (a4),d0 */
    push_long(m, r, 0x00027D96u);                                  /* 0x027D90 jsr $2a1e0.l */
    if (Kk_02A1E0(m, r) < 0) {
        return -1;
    }
    d2 = (uint32_t)(((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)radius) >> 6); /* 0x027D96..0x027D9C */
    d3 = rd32(m, a4 + 8u) - 0x0000C000u;                           /* 0x027D9E..0x027DA2 move.l $8(a4),d3 ; subi.l #$c000,d3 */

    r->d[0] = set_word(r->d[0], angle);                            /* 0x027DA8 move.w (a4),d0 */
    push_long(m, r, 0x00027DB0u);                                  /* 0x027DAA jsr $2a182.l */
    if (Kk_02A182(m, r) < 0) {
        return -1;
    }
    d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * (int32_t)(int16_t)radius); /* 0x027DB0 muls.w $4(a4),d0 */
    d0 <<= 2;                                                      /* 0x027DB4..0x027DB6 add.l d0,d0 ; add.l d0,d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x027DB8 swap d0 */
    r->d[0] = d0;

    d4w = (uint16_t)((uint16_t)d0 + 0x0200u);                      /* 0x027DBA..0x027DBC move.w d0,d4 ; addi.w #$200,d4 */
    d4 = set_word(r->d[4], d4w);
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    if ((int16_t)d4w <= 0) {                                       /* 0x027DC0..0x027DC2 beq.b $27e1e ; bmi.b $27e1e */
        r->a[7] += 4u;                                             /* 0x027E1E rts */
        return 0;
    }

    d2 = divs_w(d2, (int16_t)d4w);                                 /* 0x027DC4 divs.w d4,d2 */
    d0w = (uint16_t)((uint16_t)d2 + 0x00B8u);                      /* 0x027DC6..0x027DC8 move.w d2,d0 ; addi.w #$b8,d0 */
    if (d0w > 0x0170u) {                                           /* 0x027DCC..0x027DD0 cmpi.w #$170,d0 ; bhi.b $27e1e */
        r->d[0] = set_word(d0, d0w);
        r->d[2] = d2;
        r->a[7] += 4u;
        return 0;
    }
    d2 = set_word(d2, (uint16_t)(-(int16_t)(uint16_t)d2 + 0x00A0)); /* 0x027DD2..0x027DD4 neg.w d2 ; addi.w #$a0,d2 */

    d3 = divs_w(d3, (int16_t)d4w);                                 /* 0x027DD8 divs.w d4,d3 */
    d0w = (uint16_t)((uint16_t)d3 + 0x00B0u);                      /* 0x027DDA..0x027DDC move.w d3,d0 ; addi.w #$b0,d0 */
    if (d0w > 0x0160u) {                                           /* 0x027DE0..0x027DE4 cmpi.w #$160,d0 ; bhi.b $27e1e */
        r->d[0] = set_word(d0, d0w);
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[7] += 4u;
        return 0;
    }
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0080u));         /* 0x027DE6 addi.w #$80,d3 */

    d0 = divs_w(0x00010000u, (int16_t)d4w);                        /* 0x027DEA..0x027DF0 move.l #$10000,d0 ; divs.w d4,d0 */
    d0w = (uint16_t)(-(int16_t)(uint16_t)d0 + 0x0100);             /* 0x027DF2..0x027DF4 neg.w d0 ; addi.w #$100,d0 */
    if ((int16_t)d0w < 0) {                                        /* 0x027DF8 bpl.b $27dfc */
        d0 = 0u;                                                   /* 0x027DFA moveq #0,d0 */
    } else {
        d0 = set_word(d0, d0w);
    }

    scale = (uint8_t)d0;
    d4w = (uint16_t)(0x0400 - (int16_t)d4w);                       /* 0x027E06..0x027E0C subi.w #$200,d4 ; neg.w d4 ; addi.w #$200,d4 */
    d4 = (((uint32_t)scale << 8) | (uint32_t)scale) << 16;         /* 0x027DFC..0x027E04 */
    d4 |= d4w;

    r->d[0] = set_word(d0, rd16(m, a4 + 0x0Cu));                   /* 0x027E14 move.w $c(a4),d0 */
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = set_word(r->d[5], 0x0326u);                          /* 0x027E10 move.w #$326,d5 */
    return Kk_003E3C(m, r);                                        /* 0x027E18 jmp $3e3c.l */
}
