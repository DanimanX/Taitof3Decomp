/* ROM 0x003D68: sound-request handler of the script step at A3: maps the
 * cell at (A4+0x46, A4+0x4A) to a nibble through the table at 0x0BDE8C, adds
 * the word at 0x3DA2[nibble] to the word at (A3) and asks the sound layer
 * (0x0032CA) to queue command 0x789 with those arguments.
 *
 *   003D68  movem.l d0-d1/a0,-(a7)
 *   003D6C  D1.w = (A4+0x4A) ; D0.w = (A4+0x46) ; jsr 0x0BDE8C
 *   003D7A  D1.w = (A3) ; D0.w = 0x3DA2[D0.w*2] ; D1.w += D0.w
 *   003D88  push.w 0, 0x7F, (A3+2), D1.w ; jsr 0x0032CA ; lea 8(a7),a7
 *   003DA0  bra 0x3DB2 (movem restore ; rts) */
#include "ea_auto.h"

/* bfextu (a0){d0:4},d0 at 0x0BDEAE: the bit offset is D0 = column * 4, so it reads nibble `col` of the row. */
#define EA_MAP_NIB(m, a0, col) ((uint32_t)((rd8((m), (a0) + ((uint32_t)(col) >> 1)) >> (((col) & 1u) ? 0u : 4u)) & 0x0Fu))

/* ROM 0x000032CA: queue sound command 0x789 built from a cell descriptor.
 * Stack args at the return slot S: +4 word id, +6 word, +8 byte (0x7F),
 * +10 byte (0). Saves D0-D1/A0-A2. */
static void ea_s32CA(const f3mem_t *m, f3regs_t *r);

/* ROM 0x00003706: filter the byte at A5-0x7F2A against the pair at
 * A5-0x7E1C/A5-0x7E1A and store it at A5-0x7E18. Only D0 is touched. */
static void ea_s3706(const f3mem_t *m, f3regs_t *r);

/* ROM 0x000BDE8C: cell (D1.w, D0.w) -> nibble. Leaves the 16-bit result in
 * D0.w (0 outside the map). A0 is scratch. */
static uint16_t ea_sBDE8C(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1);

static void ea_s32CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t s = r->a[7];                       /* return slot */
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];

    /* 0x0032CA movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = s - 20u;
    wr32(m, s - 4u, a2);
    wr32(m, s - 8u, a1);
    wr32(m, s - 12u, a0);
    wr32(m, s - 16u, d1);
    wr32(m, s - 20u, d0);

    /* a7 = s-20 below; the ROM's $18(a7)/$1d(a7)/$1f(a7)/$1b(a7) are
     * s+4, s+9, s+11 and s+7 from the return slot. */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, s + 4u);    /* 0x0032CE $18(a7) */
    a0 = rd32(m, a5 - 0x7EB4u);                   /* 0x0032D2 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x0032D6 */
    a0 += 1u;                                     /* 0x0032DA adda.w #1 */
    d0 = rd8(m, a0) & 0x7Fu;                      /* 0x0032DE..0x0032E2 */
    a1 = a5 - 0x7EACu;                            /* 0x0032E6 */
    if (rd8(m, a1 + (int16_t)(uint16_t)d0) != 0) { /* 0x0032EA tst.b ; beq 0x3368 */
        a1 = 0xC00000u;                           /* 0x0032F0 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 0x480u) >> 1); /* 0x0032F6/0x0032FA */
        if ((rd8(m, s + 9u) & 0x80u) != 0)        /* 0x0032FC tst.b $1d(a7) ; bpl */
            wr8(m, s + 9u, rd8(m, a0 + 1u));      /* 0x003302 */
        if ((rd8(m, s + 11u) & 0x80u) != 0)       /* 0x003308 tst.b $1f(a7) */
            wr8(m, s + 11u, rd8(m, a0 + 1u));     /* 0x00330E */
        wr16(m, a5 - 0x7E1Cu, 0u);                /* 0x003314 */
        wr16(m, a5 - 0x7E1Au, 0u);                /* 0x003318 */
        wr8(m, a5 - 0x7E19u, rd8(m, s + 9u));     /* 0x00331C */
        push_long(m, r, 0x003326u);               /* 0x003322 bsr.w $3706 */
        ea_s3706(m, r);
        wr8(m, s + 9u, rd8(m, a5 - 0x7E18u));     /* 0x003326 */
        wr16(m, a5 - 0x7E1Cu, 0u);                /* 0x00332C */
        wr16(m, a5 - 0x7E1Au, 0u);                /* 0x003330 */
        wr8(m, a5 - 0x7E19u, rd8(m, s + 11u));    /* 0x003334 */
        push_long(m, r, 0x00333Au);               /* 0x00333A bsr.w $3706 */
        ea_s3706(m, r);
        wr8(m, s + 11u, rd8(m, a5 - 0x7E18u));    /* 0x00333E */

        a2 = a5 - 0x7E2Cu;                        /* 0x003344 */
        wr16(m, a2, 0x0789u); a2 += 2u;           /* 0x003348 move.w #$789,(a2)+ */
        wr8(m, a2, rd8(m, a0)); a2 += 1u;         /* 0x00334C */
        wr8(m, a2, rd8(m, s + 9u)); a2 += 1u;     /* 0x00334E $1d(a7) */
        wr8(m, a2, rd8(m, s + 11u)); a2 += 1u;    /* 0x003352 $1f(a7) */
        wr8(m, a2, rd8(m, s + 7u)); a2 += 1u;     /* 0x003356 $1b(a7) */
        wr8(m, a2, 0u); a2 += 1u;                 /* 0x00335A */
        push_long(m, r, 0x003362u);               /* 0x00335E bsr.w $2E8C */
        r->a[1] = a1;                             /* 0x002E8C reads A1/D1 from the file */
        r->d[1] = d1;
        Ea_002E8C(m, r);                          /* copies A5-0x7E2C block, bumps D1 */
        d1 = (d1 & 0xFFFF0000u) |
             (uint16_t)(2u * (uint16_t)r->d[1]);  /* 0x003362 add.w d1,d1 */
        wr16(m, a1 + 0x480u, (uint16_t)d1);       /* 0x003364 */
    }

    /* 0x003368 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[0] = rd32(m, s - 20u);
    r->d[1] = rd32(m, s - 16u);
    r->a[0] = rd32(m, s - 12u);
    r->a[1] = rd32(m, s - 8u);
    r->a[2] = rd32(m, s - 4u);
    r->a[7] = s + 4u;                             /* 0x00336C rts */
}

static void ea_s3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0;

    r->a[7] = sp - 4u;                            /* 0x003706 movem.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);

    d0 = rd16(m, a5 - 0x7F2Au);                   /* 0x00370A/0x00370C */
    if (rd16(m, a5 - 0x7E1Cu) != 0) {             /* 0x003710 tst.w ; beq 0x3728 */
        d0 = (uint16_t)(d0 - 0x20u);              /* 0x003716 */
        if ((int16_t)d0 < 0) {                    /* 0x00371A bge 0x373C */
            int32_t t = (int32_t)(int16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au);
            d0 = (uint16_t)(int16_t)((int16_t)(uint16_t)t >> 8); /* 0x00371C..0x003720 */
            d0 = (uint16_t)(d0 + rd16(m, a5 - 0x7E1Au));         /* 0x003722 */
        } else {
            d0 = rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x20u);              /* 0x003728 */
        if ((int16_t)d0 <= 0) {                   /* 0x00372C ble 0x373C */
            d0 = rd16(m, a5 - 0x7E1Au);           /* 0x00373C */
        } else {
            int32_t t = (int32_t)(int16_t)d0 * (int16_t)rd16(m, a5 - 0x7E1Au);
            d0 = (uint16_t)(int16_t)((int16_t)(uint16_t)t >> 8); /* 0x00372E/0x003732 */
            d0 = (uint16_t)(-(int16_t)d0);        /* 0x003734 neg.w */
            d0 = (uint16_t)(d0 + rd16(m, a5 - 0x7E1Au));         /* 0x003736 */
        }
    }
    d0 = (uint16_t)((d0 & 0xFF00u) | (d0 & 0x007Fu)); /* 0x003740 andi.b #$7f,d0 */
    wr8(m, a5 - 0x7E18u, (uint8_t)d0);                /* 0x003744 */

    r->d[0] = rd32(m, r->a[7]);                   /* 0x003748 movem.l (a7)+,d0 */
    r->a[7] = sp + 4u;                            /* 0x00374C rts */
}

static uint16_t ea_sBDE8C(const f3mem_t *m, uint32_t a5, uint16_t d0, uint16_t d1)
{
    uint16_t t = (uint16_t)(d1 - rd16(m, a5 + 0x09A6u));   /* 0x0BDE8C sub.w */
    uint32_t a0;

    t = (uint16_t)(int16_t)((int16_t)t >> 3);              /* 0x0BDE90 asr.w #3 */
    if ((uint16_t)t >= rd16(m, a5 + 0x09AAu))              /* 0x0BDE92 bcc 0x0BDEB4 */
        return 0u;
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x09A4u));           /* 0x0BDE98 */
    d0 = (uint16_t)(int16_t)((int16_t)d0 >> 3);            /* 0x0BDE9C */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x09A8u))             /* 0x0BDE9E bcc 0x0BDEB4 */
        return 0u;
    /* 0x0BDEA8 movea.l ([$9a0,a5],d1.w*4),a0: memory-indirect post-indexed --
     * the long at A5+0x9A0 is a table of row pointers, the index picks one. */
    a0 = rd32(m, rd32(m, a5 + 0x09A0u) + (uint32_t)((int32_t)(int16_t)t * 4));
    return (uint16_t)EA_MAP_NIB(m, a0, (uint32_t)d0);         /* 0x0BDEAE bfextu (a0){0:4} */
}

int Ea_003D68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t sp = r->a[7];

    /* 0x003D68 movem.l d0-d1/a0,-(a7): d0 at sp-12, d1 at sp-8, a0 at sp-4 */
    r->a[7] = sp - 12u;
    wr32(m, sp - 4u, a0);
    wr32(m, sp - 8u, d1);
    wr32(m, sp - 12u, d0);

    d1 = (d1 & 0xFFFF0000u) | rd16(m, a4 + 0x4Au);         /* 0x003D6C */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a4 + 0x46u);         /* 0x003D70 */
    d0 = (d0 & 0xFFFF0000u) |                             /* 0x003D74 jsr $0BDE8C */
         ea_sBDE8C(m, a5, (uint16_t)d0, (uint16_t)d1);

    d1 = (d1 & 0xFFFF0000u) | rd16(m, a3);                 /* 0x003D7A move.w (a3),d1 */
    a0 = 0x003DA2u;                                        /* 0x003D7C lea $3da2(pc),a0 */
    d0 = (d0 & 0xFFFF0000u) |
         rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2)); /* 0x003D82 */
    d1 = (d1 & 0xFFFF0000u) |
         (uint16_t)((uint16_t)d1 + (uint16_t)d0);          /* 0x003D86 add.w d0,d1 */

    push_word(m, r, 0u);                                   /* 0x003D88 */
    push_word(m, r, 0x007Fu);                              /* 0x003D8C */
    push_word(m, r, rd16(m, a3 + 2u));                     /* 0x003D90 */
    push_word(m, r, (uint16_t)d1);                         /* 0x003D94 */
    push_long(m, r, 0x003D9Cu);                            /* 0x003D96 jsr $32ca */
    ea_s32CA(m, r);
    r->a[7] = r->a[7] + 8u;                                /* 0x003D9C lea.l $8(a7),a7 */

    /* 0x003DA0 bra 0x3DB2 ; 0x003DB2 movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, sp - 12u);
    r->d[1] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    /* 0x003DB6 addq.w #4,a3 ; 0x003DB8 bra $3dbe ; 0x003DBE move.l a3,$1c(a4) */
    r->a[3] = a3 + 4u;
    wr32(m, a4 + 0x1Cu, r->a[3]);
    r->a[7] = sp + 4u;                                     /* 0x003DC2 rts */
    return 0;
}
