/* ROM 0x0A4D64: the credit / insert-coin line of the attract screen. The
 * "display busy" flag from 0x000AD6 decides between the two halves:
 *
 *   0A4D64  jsr 0x000AD6 ; D2 = zero-extended D0.b ; if D2 == 0 ->
 *   0A4DD8    jsr 0x006C0E   clear the 0x61C000 tile plane ; rts
 *   0A4D70  draw "CREDIT" at 0x61C796 (0x0069F4, 5 words, string 0x0A4EA9)
 *   0A4D8A  0x006AA8(value = D2, digits = 1, dst = D0, width = 5)  (decimal)
 *   0A4DA0  draw the separator string 0x0A4EAE at D0
 *   0A4DB6  if D2 > 1 keep the pointer, else D0 -= 2 (one digit wide)
 *   0A4DBE  draw the string 0x0A4E7E at D0
 *   0A4DD4  trap #5          <- yield; the capture stops here (exit PC)
 *   0A4DD6  bra 0x0A4D64     (the task redraws the line next frame)
 *
 * The capture drives both halves: the "busy" flag from A5-0x7F5E / A5-0x7F70
 * is forced to 0 (the clear path, ending in the rts) and to 0xFF (the three
 * text draws, ending at the trap). */
#include "ea_auto.h"

/* 0x006C0E: clear the 0x2000-byte tile plane at 0x61C000 and four words of
 * the plane's scroll bookkeeping. */
static void h_6C0E(const f3mem_t *m, uint32_t a5)
{
    uint32_t i;

    for (i = 0u; i < 0x800u; i++)                   /* 0x006C1E move.l d1,(a0)+ */
        wr32(m, 0x0061C000u + i * 4u, 0u);
    wr16(m, a5 - 0x7EF2u, 0u);                      /* 0x006C24 */
    wr16(m, a5 - 0x7EEEu, 0u);                      /* 0x006C28 */
    wr32(m, a5 - 0x7ECAu, 0u);                      /* 0x006C2C */
    wr16(m, a5 - 0x7EC6u, 0u);                      /* 0x006C30 */
}

/* divu.w #10,Dn: quotient in the low word, remainder in the high word; an
 * overflow leaves Dn unchanged (68000/68020 division algorithm). */
static uint32_t divu10(uint32_t d)
{
    uint32_t q = d / 10u, r = d % 10u;

    if (q > 0xFFFFu)
        return d;
    return (r << 16) | q;
}

/* 0x0069F4: copy the NUL-terminated string at `src` into the tile plane at
 * `dst`, two bytes per character: the attribute byte (count << 1) and then the
 * character. Returns the end pointer (ROM 0x0069F4 returns it in D0; D7/A0/A1
 * are saved and restored). Inlined because the shared translation of 0x0069F4
 * emulates its `unlk a6` by loading A7 from the stacked return-address slot,
 * which would corrupt the caller's stack pointer here. */
static uint32_t h_69F4(const f3mem_t *m, uint32_t src, uint32_t dst, uint16_t count)
{
    uint8_t attr = (uint8_t)(count << 1);
    uint32_t a0 = src, a1 = dst;

    for (;;) {
        uint8_t ch = rd8(m, a0);            /* 0x006A0A move.b (a0)+,d0 */
        a0++;
        if (ch == 0u)                       /* 0x006A0C beq */
            break;
        wr8(m, a1, attr);                   /* 0x006A0E move.b d7,(a1)+ */
        a1++;
        wr8(m, a1, ch);                     /* 0x006A10 move.b d0,(a1)+ */
        a1++;
    }
    return a1;                              /* 0x006A14 move.l a1,d0 */
}

/* 0x006AA8: write the decimal digits of `value` into the tile plane at `dst`,
 * one word per digit, `digits` words starting at dst + 2*digits-2 going
 * downwards; the tile word is (width & 0x3F) * 0x200 | 0x30 | digit. D0 is not
 * saved: it leaves as dst + 2*digits. D1-D5 and A0 are restored. */
static void h_6AA8(const f3mem_t *m, f3regs_t *r, uint32_t value, uint16_t digits,
                   uint32_t dst, uint16_t width)
{
    uint32_t a0, d0, d2, d3, d4, d5;
    uint16_t d1;
    uint16_t base = (uint16_t)((uint16_t)(width & 0x3Fu) << 1);

    d2 = (uint32_t)((uint16_t)(base << 8));         /* 0x006AC0..0x006AC6 */
    d0 = (uint32_t)(uint16_t)((uint16_t)digits << 1); /* 0x006AC8 add.w d1,d0 */
    a0 = dst + (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x006ACC adda.w */
    d1 = (uint16_t)(digits - 1u);                   /* 0x006ACE subq.w #1,d1 */
    d0 = a0;                                        /* 0x006AD0 move.l a0,d0 */
    d4 = (uint32_t)(uint16_t)value;                 /* 0x006AD2/0x006AD4 */
    d3 = (uint32_t)(value >> 16);                   /* 0x006AD6 clr.w / swap */
    d5 = 0u;

    for (;;) {
        int pad = 0;
        if ((uint16_t)d3 == 0u && (uint16_t)d4 == 0u) {   /* 0x006ADA / 0x006AE0 */
            if (a0 == d0)                                  /* 0x006AE6 cmpa.l */
                pad = 1;                                   /* 0x006AE6 beq 0x6B10 */
            else
                d2 = (d2 & 0xFFFFFF00u) | 0x30u;           /* 0x006AEC */
        } else {
            d3 = divu10(d3);                               /* 0x006AF4 divu.w #10,d3 */
            d5 = d3 & 0xFFFF0000u;                         /* 0x006AF8 clr.w d5 */
            d4 += d5;                                      /* 0x006AFC add.l d5,d4 */
            d3 = (d3 & 0xFFFF0000u) >> 16;                 /* 0x006AFE swap/clr/swap */
            d4 = divu10(d4);                               /* 0x006B04 divu.w #10,d4 */
            d4 = ((d4 & 0xFFFFu) << 16) | (d4 >> 16);      /* 0x006B08 swap d4 */
            d2 = (d2 & 0xFFFFFF00u) | (d4 & 0xFFu);        /* 0x006B0A move.b d4,d2 */
            d4 = (d4 & 0xFFFF0000u) >> 16;                 /* 0x006B0C clr.w/swap */
            pad = 1;
        }
        if (pad)
            d2 = (d2 & 0xFFFFFF00u) | ((d2 + 0x30u) & 0xFFu); /* 0x006B10 addi.b */
        a0 -= 2u;                                      /* 0x006B14 move.w d2,-(a0) */
        wr16(m, a0, (uint16_t)d2);
        d1 = (uint16_t)(d1 - 1u);                      /* 0x006B16 dbra d1 */
        if (d1 == 0xFFFFu)
            break;
    }
    r->d[0] = d0;                                      /* D0 survives the movem */
}

int Ea_0A4D64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d2;

    push_long(m, r, 0x0A4D6Au);                        /* 0x0A4D64 jsr $ad6 */
    Ea_000AD6(m, r);

    d2 = r->d[0] & 0xFFu;                              /* 0x0A4D6A moveq/move.b */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)d2;  /* the movem frame holds D2 */
    if (d2 == 0u) {                                    /* 0x0A4D6E beq */
        h_6C0E(m, a5);                                 /* 0x0A4DD8 jsr $6c0e */
        r->a[7] += 4u;                                 /* 0x0A4DDE rts */
        return 0;
    }

    /* 0x0A4D70 move.w #5,-(a7) ; pea $61c796 ; pea $a4ea9(pc) ; jsr $69f4 */
    r->d[0] = h_69F4(m, 0x000A4EA9u, 0x0061C796u, 5u);

    /* 0x0A4D8A move.w #5,-(a7) ; move.l d0,-(a7) ; move.w #1,-(a7) ;
     * move.l d2,-(a7) ; jsr $6aa8 ; 0x0A4D9C lea.l $c(a7),a7 */
    push_word(m, r, 5u);                               /* 0x0A4D8A */
    push_long(m, r, r->d[0]);
    push_word(m, r, 1u);
    push_long(m, r, d2);                               /* 0x0A4D94 */
    h_6AA8(m, r, d2, 1u, r->d[0], 5u);                 /* 0x0A4D96 jsr $6aa8 */
    r->a[7] += 0x0Cu;                                  /* 0x0A4D9C lea.l $c(a7),a7 */

    /* 0x0A4DA0 move.w #5,-(a7) ; move.l d0,-(a7) ; pea $a4eae(pc) ; jsr $69f4 */
    r->d[0] = h_69F4(m, 0x000A4EAEu, r->d[0], 5u);

    if (!(d2 > 1u))                                    /* 0x0A4DB6 cmpi.w #1 / bgt */
        r->d[0] -= 2u;                                 /* 0x0A4DBC subq.l #2,d0 */

    /* 0x0A4DBE move.w #5,-(a7) ; move.l d0,-(a7) ; pea $a4e7e(pc) ; jsr $69f4 */
    r->d[0] = h_69F4(m, 0x000A4E7Eu, r->d[0], 5u);

    /* 0x0A4DD4 trap #5 is the exit PC: the task yields and 0x0A4DD6 loops
     * back to 0x0A4D64 on its next frame, outside this translation. */
    return 0;
}
