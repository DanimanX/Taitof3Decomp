/* ROM 0x003D14: queue the sound command for the actor at A4. 0x0BDE8C turns
 * (x, y) into a 4-bit map value, the 0x3D4E table maps it to a sound offset,
 * the word at (A3) picks the voice and the word at A3+2 its track; all four
 * words go to 0x0032CA, then A3 advances by 4 (the next script entry) and the
 * pointer is stored in A4+0x1C. */
#include "ea_auto.h"

/* bfextu (a0){d0:4},d0 at 0x0BDEAE: the bit offset is D0 = column * 4, so it reads nibble `col` of the row. */
#define EA_MAP_NIB(m, a0, col) ((uint32_t)((rd8((m), (a0) + ((uint32_t)(col) >> 1)) >> (((col) & 1u) ? 0u : 4u)) & 0x0Fu))

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x0BDE8C: 4-bit map value at the grid cell of (D0.w x, D1.w y). The origin
 * is A5+0x9A4/0x9A6, one step is 8 units, the row table pointer is the long at
 * A5+0x9A0 indexed by the row. Zero when either coordinate is off the grid.
 * Both D0 and D1 are clobbered. */
static void h_BDE8C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d1 = (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x09A6u));
    uint16_t d0;

    d1 = (uint16_t)((int16_t)d1 >> 3);             /* 0x0BDE90 asr.w #$3,d1 */
    r->d[1] = wset(r->d[1], d1);
    if (d1 >= rd16(m, a5 + 0x09AAu)) {              /* 0x0BDE92 cmp.w / 0x0BDE96 bcc */
        r->d[0] = 0u;                              /* 0x0BDEB4 moveq #$0,d0 */
        r->a[7] += 4u;                             /* 0x0BDEB6 rts */
        return;
    }
    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x09A4u)); /* 0x0BDE98 */
    d0 = (uint16_t)((int16_t)d0 >> 3);             /* 0x0BDE9C asr.w #$3,d0 */
    r->d[0] = wset(r->d[0], d0);
    if (d0 >= rd16(m, a5 + 0x09A8u)) {              /* 0x0BDE9E cmp.w / 0x0BDEA2 bcc */
        r->d[0] = 0u;                              /* 0x0BDEB4 moveq #$0,d0 */
        r->a[7] += 4u;
        return;
    }
    r->d[0] = ((uint32_t)(int32_t)(int16_t)d0) << 2; /* 0x0BDEA4 ext.l / 0x0BDEA6 lsl.l #2 */
    /* 0x0BDEA8 movea.l ([$9a0,a5],d1.w*4),a0 : the long at A5+0x9A0 is the row
     * base, D1.w*4 indexes it post-scaled and the long there is the pointer. */
    {
        uint32_t base = rd32(m, a5 + 0x09A0u);
        uint32_t a0 = base + (uint32_t)((int32_t)(int16_t)d1 * 4);

        r->a[0] = rd32(m, a0);
    }
    r->d[0] = EA_MAP_NIB(m, r->a[0], r->d[0] >> 2);    /* 0x0BDEAE bfextu (a0){0:4},d0 */
    r->a[7] += 4u;                                 /* 0x0BDEB2 rts */
}

/* 0x003706: smooth the pan word A5-0x7E1A towards A5-0x7F2A by 1/256 per step
 * (direction from A5-0x7E1C), then store its low 7 bits at A5-0x7E18. Pops its
 * own return address; D0 is saved and restored. */
static void h_3706(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t d0;

    wr32(m, sp - 4u, r->d[0]);                     /* 0x003706 movem.l d0,-(a7) */
    r->a[7] = sp - 4u;
    d0 = rd16(m, a5 - 0x7F2Au);                    /* 0x00370A moveq #0 / 0x00370C */
    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x003710 tst.w / beq.b $3728 */
        d0 = (uint16_t)(d0 - 0x20u);               /* 0x003716 subi.w #$20,d0 */
        if ((int16_t)d0 < 0) {                     /* 0x00371A bge.b $373c */
            d0 = (uint16_t)((int16_t)(uint16_t)((int16_t)d0
                             * (int16_t)rd16(m, a5 - 0x7E1Au)) >> 8); /* 0x00371C/0x003720 */
            d0 = (uint16_t)(d0 + rd16(m, a5 - 0x7E1Au)); /* 0x003722 */
        } else {
            d0 = rd16(m, a5 - 0x7E1Au);            /* 0x00373C */
        }
    } else {
        d0 = (uint16_t)(d0 - 0x20u);               /* 0x003728 subi.w #$20,d0 */
        if ((int16_t)d0 > 0) {                     /* 0x00372C ble.b $373c */
            d0 = (uint16_t)((int16_t)(uint16_t)((int16_t)d0
                             * (int16_t)rd16(m, a5 - 0x7E1Au)) >> 8); /* 0x00372E/0x003732 */
            d0 = (uint16_t)(-(int16_t)d0);         /* 0x003734 neg.w d0 */
            d0 = (uint16_t)(d0 + rd16(m, a5 - 0x7E1Au)); /* 0x003736 */
        } else {
            d0 = rd16(m, a5 - 0x7E1Au);            /* 0x00373C */
        }
    }
    d0 = (uint16_t)((d0 & 0xFF00u) | ((uint8_t)d0 & 0x7Fu)); /* 0x003740 andi.b #$7f,d0 */
    wr8(m, a5 - 0x7E18u, (uint8_t)d0);             /* 0x003744 move.b d0,-$7e18(a5) */
    r->d[0] = rd32(m, r->a[7]);                    /* 0x003748 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x00374C rts */
}

/* 0x0032CA: sound command. Word arg @SP+4 is the sound id, @SP+6 the track,
 * @SP+8 the volume and @SP+10 the pan; the id indexes the A5-0x7EB4 sound
 * record table, whose command byte gates the whole thing through the mask
 * table at A5-0x7EAC. D0-D1/A0-A2 are saved and restored. Pops its own
 * return address. */
static void h_32CA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2;
    uint32_t d0;
    uint16_t d1;

    /* 0x0032CA movem.l d0-d1/a0-a2,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0x00u, r->d[0]);
    wr32(m, r->a[7] + 0x04u, r->d[1]);
    wr32(m, r->a[7] + 0x08u, r->a[0]);
    wr32(m, r->a[7] + 0x0Cu, r->a[1]);
    wr32(m, r->a[7] + 0x10u, r->a[2]);

    d0 = rd16(m, r->a[7] + 0x18u);                 /* 0x0032CE move.w $18(a7),d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                    /* 0x0032D2 movea.l -$7eb4(a5),a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x0032D6 */
    a0 += 1u;                                      /* 0x0032DA adda.w #$1,a0 */
    d0 = rd8(m, a0);                               /* 0x0032DE moveq / 0x0032E0 move.b */
    d0 &= 0x7Fu;                                   /* 0x0032E2 andi.w #$7f,d0 */
    a1 = a5 - 0x7EACu;                             /* 0x0032E6 lea -$7eac(a5),a1 */
    if (rd8(m, a1 + d0) == 0u)                     /* 0x0032EA tst.b / 0x0032EE beq */
        goto restore;                              /* 0x003368 */

    a1 = 0x00C00000u;                              /* 0x0032F0 lea $c00000.l,a1 */
    r->a[0] = a0;                                  /* the ROM's A0 is the record */
    r->a[1] = a1;                                  /* the ROM's A1 is the DPRAM base */
    d1 = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);    /* 0x0032F6 / 0x0032FA lsr.w #$1 */
    r->d[1] = wset(r->d[1], d1);                   /* the write index 0x002E8C uses */
    if ((int8_t)rd8(m, r->a[7] + 0x1Du) < 0)       /* 0x0032FC tst.b $1d(a7) / bpl */
        wr8(m, r->a[7] + 0x1Du, rd8(m, a0 + 1u));  /* 0x003302 */
    if ((int8_t)rd8(m, r->a[7] + 0x1Fu) < 0)       /* 0x003308 tst.b $1f(a7) / bpl */
        wr8(m, r->a[7] + 0x1Fu, rd8(m, a0 + 1u));  /* 0x00330E */

    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x003314 clr.w -$7e1c(a5) */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x003318 clr.w -$7e1a(a5) */
    wr8(m, a5 - 0x7E19u, rd8(m, r->a[7] + 0x1Du)); /* 0x00331C */
    push_long(m, r, 0x003326u);                    /* 0x003322 bsr.w $3706 */
    h_3706(m, r);
    wr8(m, r->a[7] + 0x1Du, rd8(m, a5 - 0x7E18u)); /* 0x003326 */
    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x00332C */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x003330 */
    wr8(m, a5 - 0x7E19u, rd8(m, r->a[7] + 0x1Fu)); /* 0x003334 */
    push_long(m, r, 0x00333Eu);                    /* 0x00333A bsr.w $3706 */
    h_3706(m, r);
    wr8(m, r->a[7] + 0x1Fu, rd8(m, a5 - 0x7E18u)); /* 0x00333E */

    a2 = a5 - 0x7E2Cu;                             /* 0x003344 lea -$7e2c(a5),a2 */
    wr16(m, a2, 0x0789u);                          /* 0x003348 move.w #$789,(a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                        /* 0x00334C move.b (a0),(a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, r->a[7] + 0x1Du));           /* 0x00334E */
    a2 += 1u;
    wr8(m, a2, rd8(m, r->a[7] + 0x1Fu));           /* 0x003352 */
    a2 += 1u;
    wr8(m, a2, rd8(m, r->a[7] + 0x1Bu));           /* 0x003356 */
    a2 += 1u;
    wr8(m, a2, 0u);                                /* 0x00335A move.b #$0,(a2)+ */
    a2 += 1u;

    push_long(m, r, 0x003362u);                    /* 0x00335E bsr.w $2e8c */
    (void)Ea_002E8C(m, r);

    d1 = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x003362 add.w d1,d1 */
    r->d[1] = wset(r->d[1], d1);
    wr16(m, a1 + 0x480u, d1);                      /* 0x003364 move.w d1,$480(a1) */

restore:
    /* 0x003368 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[0] = rd32(m, r->a[7] + 0x00u);
    r->d[1] = rd32(m, r->a[7] + 0x04u);
    r->a[0] = rd32(m, r->a[7] + 0x08u);
    r->a[1] = rd32(m, r->a[7] + 0x0Cu);
    r->a[2] = rd32(m, r->a[7] + 0x10u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                 /* 0x00336C rts */
}

int Ea_003D14(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a3 = r->a[3];
    uint32_t sp = r->a[7];

    /* 0x003D14 movem.l d0-d1/a0,-(a7): d0 @+0, d1 @+4, a0 @+8 */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    r->d[1] = wset(r->d[1], rd16(m, a4 + 0x4Au));  /* 0x003D18 */
    r->d[0] = wset(r->d[0], rd16(m, a4 + 0x46u));  /* 0x003D1C */
    push_long(m, r, 0x003D26u);                    /* 0x003D20 jsr $bde8c */
    h_BDE8C(m, r);

    r->d[1] = wset(r->d[1], rd16(m, a3));          /* 0x003D26 move.w (a3),d1 */
    r->a[0] = 0x003D4Eu;                           /* 0x003D28 lea $3d4e(pc),a0 */
    /* 0x003D2E move.w (a0,d0.w*2),d0 */
    r->d[0] = wset(r->d[0], rd16(m, 0x003D4Eu
                   + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2)));
    r->d[1] = wset(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0])); /* 0x003D32 */

    push_word(m, r, 0x007Fu);                      /* 0x003D34 move.w #$7f,-(a7) */
    push_word(m, r, 0x0000u);                      /* 0x003D38 move.w #$0,-(a7) */
    push_word(m, r, rd16(m, a3 + 2u));             /* 0x003D3C move.w $2(a3),-(a7) */
    push_word(m, r, (uint16_t)r->d[1]);            /* 0x003D40 move.w d1,-(a7) */
    push_long(m, r, 0x003D48u);                    /* 0x003D42 jsr $32ca */
    h_32CA(m, r);
    r->a[7] += 8u;                                 /* 0x003D48 lea $8(a7),a7 */

    /* 0x003D5E movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

    r->a[3] = (uint32_t)((uint16_t)r->a[3] + 4u);  /* 0x003D62 addq.w #$4,a3 */
    wr32(m, a4 + 0x1Cu, r->a[3]);                  /* 0x003DBE move.l a3,$1c(a4) */
    r->a[7] += 4u;                                 /* 0x003DC2 rts */
    return 0;
}
