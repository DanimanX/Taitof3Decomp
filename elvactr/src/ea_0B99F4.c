/* ROM 0x0B99F4: per-frame tick of the elevator-cab record scanner.  A0 is
 * reloaded from the work-RAM list pointer at A5-0x866 (0x40779A), the mode
 * word at A5-0x6104 (0x401EFC) selects one of the four 16-byte-record scan
 * helpers through the 6-entry long table at 0x0B9A04, the (possibly advanced)
 * A0 is written back, and the frame counters at A5-0x868 / A5-0x86A / A5-0x85C
 * are ticked:
 *
 *   0B99F4  movea.l -$866(a5),a0          ; A0 = record pointer
 *   0B99F8  move.w  -$6104(a5),d0         ; mode word, 0..5
 *   0B99FC  jmp     ([$b9a04,pc,d0.w*4])  ; table: 0B9A22 0B9A28 0B9A2E
 *   0B9A02  nop                           ;        0B9A2E 0B9A1C 0B9A1C
 *   0B9A1C  bsr 0B9B6C ; bra 0B9A32       ; modes 4,5: line = 1BAC(a5)-0xE0
 *   0B9A22  bsr 0B9B0C ; bra 0B9A32       ; mode 0   : line = 1BC6(a5)+0x38
 *   0B9A28  bsr 0B9B2C ; bra 0B9A32       ; mode 1   : line = 1BC6(a5)+0xA8
 *   0B9A2E  bsr 0B9B4C ; falls to 0B9A32  ; modes 2,3: identical to 0B9B2C
 *   0B9A32  move.l a0,-$866(a5)           ; store the advanced pointer
 *   0B9A36  subq.w #1,-$868(a5) ; bge 0B9A7E
 *   0B9A3C  reload the delay from the 0x1338 LCG, the 0x0B9AFC delta table
 *           and the 0x0B9A9C [mode][phase] word table, then 0B9A7A hands off
 *           to 0B9C36 when the value exceeds A5-0x60D6
 *   0B9A7E  cmpi.w #6,-$85C(a5) ; bge rts   ; phase counter
 *   0B9A86  addq.w #1,-$86A(a5) ; wrap at 0x708, bump A5-0x85C
 *   0B9A9A  rts
 *
 * A2..A6 are untouched, D2..D7 are untouched, A0/D0 (and D1 on the delay
 * reload) are the only registers the ROM leaves changed. */
#include "ea_auto.h"

/* 0x001338: 32-bit LCG (state = state*7 + 5); the returned value is the state
 * with its halves swapped and only its low word is ever used.  Clobbers D0 and
 * the long at A5-0x785E (0x4007A2) only. */
static uint32_t ea_001338_rand(const f3mem_t *m, uint32_t a5)
{
    uint32_t d0 = rd32(m, a5 - 0x785Eu);

    d0 = d0 * 7u + 5u;                             /* muls.l #$7,d0 ; addq.l #$5 */
    wr32(m, a5 - 0x785Eu, d0);                     /* 0x001346 */
    return (d0 << 16) | (d0 >> 16);                /* 0x00134A swap d0 ; rts */
}

/* 0x0B9B0C: walk A0 forward over live 16-byte records (word at (A0) >= 0)
 * while the scan line A5+0x1BC6 + 0x38 has not passed word at 4(A0).  Every
 * step flags A5-0x862 (0x40779E) with -1. */
static uint32_t ea_0B9B0C(const f3mem_t *m, uint32_t a5, uint32_t a0,
                          uint32_t *pd0)
{
    int32_t lim = (int16_t)(uint16_t)((uint16_t)rd16(m, a5 + 0x1BC6u) + 0x38u);

    *pd0 = (uint32_t)(uint16_t)lim;              /* 0x0B9B0C/0x0B9B10 -> D0 */

    while ((int16_t)(uint16_t)rd16(m, a0) >= 0 &&       /* 0x0B9B14 tst.w (a0) */
           lim >= (int16_t)(uint16_t)rd16(m, a0 + 4u)) { /* 0x0B9B18 cmp.w 4(a0) */
        a0 += 0x10u;                                /* 0x0B9B1E */
        wr16(m, a5 - 0x862u, 0xFFFFu);              /* 0x0B9B22 */
    }
    return a0;                                      /* 0x0B9B2A rts */
}

/* 0x0B9B2C (and the byte-identical 0x0B9B4C): same walk, but the line is
 * A5+0x1BC6 + 0xA8 and the record is rejected once word at 4(A0) is below it. */
static uint32_t ea_0B9B2C(const f3mem_t *m, uint32_t a5, uint32_t a0,
                          uint32_t *pd0)
{
    int32_t lim = (int16_t)(uint16_t)((uint16_t)rd16(m, a5 + 0x1BC6u) + 0xA8u);

    *pd0 = (uint32_t)(uint16_t)lim;              /* 0x0B9B2C/0x0B9B30 -> D0 */

    while ((int16_t)(uint16_t)rd16(m, a0) >= 0 &&
           lim <= (int16_t)(uint16_t)rd16(m, a0 + 4u)) { /* 0x0B9B38 cmp/bgt */
        a0 += 0x10u;
        wr16(m, a5 - 0x862u, 0xFFFFu);
    }
    return a0;
}

/* 0x0B9B6C: vertical variant, the line is A5+0x1BAC - 0xE0 and it is compared
 * against the record's first word. */
static uint32_t ea_0B9B6C(const f3mem_t *m, uint32_t a5, uint32_t a0,
                          uint32_t *pd0)
{
    int32_t lim = (int16_t)(uint16_t)((uint16_t)rd16(m, a5 + 0x1BACu) - 0xE0u);

    *pd0 = (uint32_t)(uint16_t)lim;              /* 0x0B9B6C/0x0B9B70 -> D0 */

    while ((int16_t)(uint16_t)rd16(m, a0) >= 0 &&
           lim >= (int16_t)(uint16_t)rd16(m, a0)) {     /* 0x0B9B78 cmp.w (a0) */
        a0 += 0x10u;
        wr16(m, a5 - 0x862u, 0xFFFFu);
    }
    return a0;
}

/* 0x003E90: object-spawn kernel (takes a free pool slot, fills it from the
 * pending words at A5-0x60C6/0x60C4/0x60C0/0x60C2 and starts the per-type
 * initialiser).  It is not translated here and no verified call reaches it;
 * it is kept as an explicit stub so the 0B9C36 call site stays documented. */
static void ea_003E90_objspawn(const f3mem_t *m, uint32_t a5)
{
    (void)m;
    (void)a5;
}

/* 0x0B9C36: pick a neighbouring record around the stored pointer, then (when
 * the flag bit at A5-0xA7C{0:1} is set and the record is within 0xF0 of
 * A5+0x1BC6) stage the four pending words and spawn through 0x003E90.
 * Clobbers A0, A1, D0, D1; clears the delay at A5-0x868 on every reject path. */
static void ea_0B9C36(const f3mem_t *m, uint32_t a5,
                      uint32_t *pa0, uint32_t *pa1,
                      uint32_t *pd0, uint32_t *pd1)
{
    uint32_t a0 = rd32(m, a5 - 0x866u);            /* 0x0B9C36 movea.l */
    uint32_t a1 = *pa1;
    uint32_t d0 = ea_001338_rand(m, a5);           /* 0x0B9C3A */
    uint32_t d1 = *pd1;
    int32_t  cnt = (int16_t)(d0 & 0x0007u);        /* 0x0B9C40 andi.w #$7 */

    cnt = (int16_t)(cnt - 2);                      /* 0x0B9C44 subq.w #2 */
    if (cnt < 0)
        cnt = (int16_t)(cnt + 2);                  /* 0x0B9C46/0x0B9C48 */
    if (cnt == (int16_t)(uint16_t)rd16(m, a5 - 0x862u)) { /* 0x0B9C4A cmp.w */
        cnt = (int16_t)(cnt - 1);                  /* 0x0B9C50 */
        if (cnt < 0)
            cnt = (int16_t)(cnt + 2);              /* 0x0B9C54 */
    }
    wr16(m, a5 - 0x862u, (uint16_t)cnt);           /* 0x0B9C56 */

    for (;;) {                                     /* 0x0B9C5A bra -> dbra */
        if ((int16_t)(uint16_t)rd16(m, a0) < 0) {  /* 0x0B9C5E tst.w (a0) */
            a0 -= 0x10u;                           /* 0x0B9C64 */
            break;                                 /* 0x0B9C68 bra 0x0B9C7A */
        }
        a0 += 0x10u;                               /* 0x0B9C6A */
        cnt = (int16_t)(uint16_t)((uint16_t)cnt - 1u); /* 0x0B9C6E dbra d0 */
        if (cnt == -1)
            break;
    }
    if ((int16_t)(uint16_t)rd16(m, a0) < 0)        /* 0x0B9C72/0x0B9C76 */
        a0 -= 0x10u;

    d0 = (uint32_t)(uint16_t)rd16(m, a0 + 0x000Eu); /* 0x0B9C7A/0x0B9C7C */
    if ((rd8(m, a5 - 0x0A7Cu + (d0 >> 3)) & (0x80u >> (d0 & 7u))) == 0u) { /* 0x0B9C80 bftst {d0:1} */
        wr16(m, a5 - 0x868u, 0u);                  /* 0x0B9CD8 beq */
    } else {
        int32_t dy = (int16_t)(uint16_t)rd16(m, a0 + 4u) -
                     (int16_t)(uint16_t)rd16(m, a5 + 0x1BC6u); /* 0x0B9C88 */

        if (dy < 0 || dy > 0x00F0) {               /* 0x0B9C90/0x0B9C96 */
            wr16(m, a5 - 0x868u, 0u);              /* 0x0B9CD8 */
        } else {
            uint32_t rnd = ea_001338_rand(m, a5);  /* 0x0B9C98 */
            uint32_t idx = ((rnd & 0x000Fu) >> 1); /* 0x0B9C9E/0x0B9CA2 */

            d1 = (uint32_t)(uint16_t)rd16(m, a0 + 0x000Cu); /* 0x0B9CA4 */
            a1 = rd32(m, 0x0B9CDEu + (uint32_t)((int32_t)(int16_t)d1 * 4));
            d0 = (uint32_t)(uint16_t)
                 rd16(m, a1 + (uint32_t)((int32_t)(int16_t)idx * 2));
            wr16(m, a5 - 0x60C2u, (uint16_t)d0);   /* 0x0B9CB4 -> 0x401F3E */
            wr16(m, a5 - 0x60C6u, rd16(m, a0 + 2u));   /* 0x0B9CB8 -> 0x401F3A */
            wr16(m, a5 - 0x60C4u, rd16(m, a0 + 4u));   /* 0x0B9CC0 -> 0x401F3C */
            wr16(m, a5 - 0x60C0u, rd16(m, a0 + 0x0Au)); /* 0x0B9CC8 -> 0x401F40 */
            ea_003E90_objspawn(m, a5);             /* 0x0B9CD0 jsr 0x3E90 */
        }
    }
    *pa0 = a0;
    *pa1 = a1;
    *pd0 = d0;
    *pd1 = d1;
}

int Ea_0B99F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    int16_t  delay_left;

    a0 = rd32(m, a5 - 0x866u);                     /* 0x0B99F4 -> 0x40779A */
    d0 = (uint32_t)(uint16_t)rd16(m, a5 - 0x6104u); /* 0x0B99F8 -> 0x401EFC */

    switch (d0 & 0xFFFFu) {                        /* 0x0B99FC jump table */
    case 0u:                                       /* table[0] = 0x0B9A22 */
        a0 = ea_0B9B0C(m, a5, a0, &d0);
        break;
    case 1u:                                       /* table[1] = 0x0B9A28 */
        a0 = ea_0B9B2C(m, a5, a0, &d0);
        break;
    case 2u:
    case 3u:                                       /* table[2..3] = 0x0B9A2E */
        a0 = ea_0B9B2C(m, a5, a0, &d0);            /* 0x0B9B4C, same code */
        break;
    case 4u:
    case 5u:                                       /* table[4..5] = 0x0B9A1C */
        a0 = ea_0B9B6C(m, a5, a0, &d0);
        break;
    default:
        /* no other mode is ever stored at 0x401EFC: the ROM would jump to
         * whatever long follows the table, i.e. into code */
        break;
    }

    wr32(m, a5 - 0x866u, a0);                      /* 0x0B9A32 */

    delay_left = (int16_t)(uint16_t)((uint16_t)rd16(m, a5 - 0x868u) - 1u);
    wr16(m, a5 - 0x868u, (uint16_t)delay_left);    /* 0x0B9A36 subq.w #1 */
    if (delay_left < 0) {                          /* 0x0B9A3A bge 0x0B9A7E */
        int32_t delay;

        d0 = ea_001338_rand(m, a5);                /* 0x0B9A3C jsr 0x1338 */
        delay = (int16_t)(d0 & 0x003Fu);           /* 0x0B9A42 andi.w #$3f */
        delay = (int16_t)(-delay);                 /* 0x0B9A46 neg.w */
        delay = (int16_t)(delay + 0x00F0);         /* 0x0B9A48 addi.w #$f0 */
        d1 = (uint32_t)(uint16_t)rd16(m, a5 - 0x86Au); /* 0x0B9A4C */
        d1 = (uint16_t)((uint16_t)d1 >> 8);        /* 0x0B9A50 lsr.w #8 */
        d1 = (uint16_t)((uint16_t)d1 >> 3);        /* 0x0B9A52 lsr.w #3 */
        delay = (int16_t)(delay + (int16_t)(uint16_t)
                 rd16(m, 0x0B9AFCu + (uint32_t)((int32_t)(int16_t)d1 * 2)));
        wr16(m, a5 - 0x868u, (uint16_t)delay);     /* 0x0B9A5C */

        d0 = (uint32_t)(uint16_t)rd16(m, a5 - 0x6104u); /* 0x0B9A60 */
        d0 = (uint16_t)((uint16_t)d0 << 3);        /* 0x0B9A64 lsl.w #3 */
        d1 = (uint32_t)(uint16_t)rd16(m, a5 - 0x85Cu); /* 0x0B9A66 */
        d0 = (uint16_t)((uint16_t)d0 + (uint16_t)d1); /* 0x0B9A6A add.w */
        d0 = (uint32_t)(uint16_t)
             rd16(m, 0x0B9A9Cu + (uint32_t)((int32_t)(int16_t)d0 * 2));
        if ((int16_t)d0 > (int16_t)(uint16_t)rd16(m, a5 - 0x60D6u))
            ea_0B9C36(m, a5, &a0, &a1, &d0, &d1);  /* 0x0B9A7A bsr 0x0B9C36 */
    }

    if ((int16_t)(uint16_t)rd16(m, a5 - 0x85Cu) < 6) { /* 0x0B9A7E cmpi/bge */
        uint32_t w = (uint32_t)(uint16_t)
                     ((uint16_t)rd16(m, a5 - 0x86Au) + 1u);

        wr16(m, a5 - 0x86Au, (uint16_t)w);         /* 0x0B9A86 */
        if ((int16_t)w >= 0x0708) {                /* 0x0B9A8A cmpi #$708 */
            wr16(m, a5 - 0x86Au, 0u);              /* 0x0B9A92 */
            wr16(m, a5 - 0x85Cu, (uint16_t)       /* 0x0B9A96 */
                 ((uint16_t)rd16(m, a5 - 0x85Cu) + 1u));
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                             /* 0x0B9A9A rts */
    return 0;
}
