/* ROM 0x137FCA: per-frame step of a tile-block loader object (A4 = object).
 * It advances the signed word at A4+0xC (by 0xFFFC0000, or by the long at
 * A4+0x10 while that is negative, adding 0x6F8 back into +0x10), mirrors the
 * new value to A5-0x7F06, keeps A5+0x1C0C in step, then uses the block index
 * at A4+0x2C to pick a descriptor from the table at 0x138066 and blits it to
 * the tilemap at 0x612000 through 0x132902, bumping the index. A null
 * descriptor ends the sequence.
 *
 *   137FCA  cmpi.w #$FF30,A4+0xC ; bgt 137FEC
 *   137FD4  tst.l A4+0x10 ; bpl 137FF6
 *   137FDC  D0 = A4+0x10 ; A4+0x10 += 0x6F8 ; bra 137FF2
 *   137FEC  D0 = 0xFFFC0000
 *   137FF2  A4+0xC += D0 (long)
 *   137FF6  D0.w = word A4+0xC ; A5-0x7F06 = D0.w
 *   137FFE  cmpi.w #0,D0 ; bgt 138010 ; D1.w = D0.w+0x1C0 ; A5+0x1C0C = D1.w
 *   138010  cmp.w A4+0x2E,D0 ; bgt 138064 (rts)
 *   138018  D0.w = A4+0x2C ; if table[D0.w] == 0 -> rts ; A0 = table[D0.w]
 *   138030  D0.w = word (A0) << 4 ; A4+0x2E -= D0.w
 *   138038  D0.w = ((word A4+0x2E asr 4) & 0x1F) << 8
 *   138044  push.w 0x200, 0xE8, D0.w ; push.l 0x612000, A0 ; jsr 132902
 *   13805C  SP += 0xE ; A4+0x2C += 1 ; rts
 *
 * Word ops only touch the low half of a data register (the game reads D0's
 * high half back, so it carries 0xFFFC through the whole routine). */
#include "ea_auto.h"

/* ROM 0x132902: blit one block of longs from (SP+4) to the tilemap base
 * (SP+8). The block starts with two words, rows-1 and cols-1; a row is
 * (cols) longs, stepping the destination by D2.w between longs and by D3.w
 * (sign-extended) between rows, each long XORed with the mask in D5 (high
 * word from (SP+0x10), bits 24..16 from (SP+0xE)). The four entry points at
 * 0x13296A..0x132992 pick the stride and start offset from D5 bits 31..30.
 * It pops its return address; D7 keeps the value the loop left (the save
 * covers d0-d7/a0-a2 but the restore only reads d0-d6/a0-a2, shifting A0,
 * A1 and A2 one slot up). */
static void ea_132902(const f3mem_t *m, f3regs_t *r)
{
    uint32_t e = r->a[7];                  /* SP at entry: return address in (e) */
    uint32_t a6 = e - 4u;                  /* 0x132902 link.w a6,#0 */
    uint32_t base = a6 - 44u;              /* 0x132906 movem.l d0-d7/a0-a2,-(a7) */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];

    wr32(m, a6, r->a[6]);                  /* link stores the caller's A6 */
    r->a[7] = base;
    wr32(m, base + 0u, d0);                /* 0x132906 save, ascending */
    wr32(m, base + 4u, d1);
    wr32(m, base + 8u, d2);
    wr32(m, base + 12u, d3);
    wr32(m, base + 16u, d4);
    wr32(m, base + 20u, d5);
    wr32(m, base + 24u, d6);
    wr32(m, base + 28u, d7);
    wr32(m, base + 32u, a0);
    wr32(m, base + 36u, a1);
    wr32(m, base + 40u, a2);

    a0 = rd32(m, a6 + 8u);                 /* 0x13290A (8,A6) = source */
    a1 = rd32(m, a6 + 0xCu);               /* 0x13290E (0xC,A6) = destination */
    d6 = set_word(d6, rd16(m, a6 + 0x12u)); /* 0x132912 */
    d5 = (uint32_t)rd16(m, a6 + 0x14u) << 16; /* 0x132916 move.l + 0x132922 clr.w */
    d0 = set_word(d0, rd16(m, a0));        /* 0x13291A rows word */
    a0 += 2u;
    d1 = set_word(d1, rd16(m, a0));        /* 0x13291C cols word */
    a0 += 2u;
    d0 = set_word(d0, (uint16_t)((d0 - 1u) & 0xFFFFu));  /* 0x13291E subq.w */
    d1 = set_word(d1, (uint16_t)((d1 - 1u) & 0xFFFFu));  /* 0x132920 subq.w */
    d4 = (d5 >> 30) & 3u;                  /* 0x132924 bfextu d5{0:2},d4 */
    a2 = rd32(m, 0x13295Au + d4 * 4u);     /* 0x132928 / 0x13292C */
    switch (d4) {                          /* 0x132930 jsr (a2) */
    case 0:                                /* 0x13296A */
        d2 = set_word(d2, 4u);
        d3 = set_word(d3, 0x100u);
        break;
    case 1:                                /* 0x132974 */
        d2 = set_word(d2, 0xFFFCu);
        d3 = set_word(d3, 0x100u);
        a1 += (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) * 4);  /* 0x13297C */
        break;
    case 2:                                /* 0x132982 */
        d2 = set_word(d2, 4u);
        d3 = set_word(d3, 0xFF00u);
        d4 = set_word(d4, (uint16_t)((d0 & 0xFFFFu) << 7));      /* 0x13298A */
        a1 += (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu);        /* 0x13298E */
        break;
    default:                               /* 0x132992 */
        d2 = set_word(d2, 0xFFFCu);
        d3 = set_word(d3, 0xFF00u);
        a1 += (uint32_t)((int32_t)(int16_t)(d1 & 0xFFFFu) * 4);  /* 0x13299A */
        d4 = set_word(d4, (uint16_t)((d0 & 0xFFFFu) << 7));      /* 0x1329A0 */
        a1 += (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu);        /* 0x1329A2 */
        break;
    }

    /* 0x132932 bfins d6,d5{7:9}: low 9 bits of D6 into bits 24..16 */
    d5 = (d5 & ~0x01FF0000u) | ((d6 & 0x1FFu) << 16);

    a2 = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 0x10u); /* 0x132936 movea.w */
    do {
        d7 = set_word(d7, (uint16_t)(a2 & 0xFFFFu));      /* 0x13293A move.w a2,d7 */
        d4 = set_word(d4, (uint16_t)(d1 & 0xFFFFu));      /* 0x13293C move.w d1,d4 */
        for (;;) {
            d6 = rd32(m, a0);                             /* 0x13293E move.l (a0)+,d6 */
            a0 += 4u;
            d6 ^= d5;                                     /* 0x132940 eor.l d5,d6 */
            wr32(m, a1 + (uint32_t)(int32_t)(int16_t)(d7 & 0xFFFFu), d6); /* 0x132942 */
            d7 = set_word(d7, (uint16_t)((d7 + d2) & 0xFFFFu));           /* 0x132946 */
            d4 = set_word(d4, (uint16_t)((d4 - 1u) & 0xFFFFu));           /* 0x132948 dbra */
            if ((d4 & 0xFFFFu) == 0xFFFFu)
                break;
        }
        a2 += (uint32_t)(int32_t)(int16_t)(d3 & 0xFFFFu);              /* 0x13294C */
        d0 = set_word(d0, (uint16_t)((d0 - 1u) & 0xFFFFu));            /* 0x13294E dbra */
    } while ((d0 & 0xFFFFu) != 0xFFFFu);

    d0 = rd32(m, base + 0u);               /* 0x132952 movem.l (a7)+,d0-d6/a0-a2 */
    d1 = rd32(m, base + 4u);
    d2 = rd32(m, base + 8u);
    d3 = rd32(m, base + 12u);
    d4 = rd32(m, base + 16u);
    d5 = rd32(m, base + 20u);
    d6 = rd32(m, base + 24u);
    a0 = rd32(m, base + 28u);
    a1 = rd32(m, base + 32u);
    a2 = rd32(m, base + 36u);              /* D7 stays as the loop left it */
    r->d[0] = d0; r->d[1] = d1; r->d[2] = d2; r->d[3] = d3;
    r->d[4] = d4; r->d[5] = d5; r->d[6] = d6; r->d[7] = d7;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2;
    r->a[6] = rd32(m, a6);                 /* 0x132956 unlk a6 */
    r->a[7] = e + 4u;                      /* rts pops the return address */
}

int Ea_137FCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t ptr;

    /* 0x137FCA cmpi.w #$FF30,A4+0xC ; bgt 137FEC */
    if ((int16_t)rd16(m, a4 + 0xCu) > (int16_t)0xFF30)
        goto L137FEC;
    /* 0x137FD4 tst.l A4+0x10 ; bpl 137FF6 */
    if ((int32_t)rd32(m, a4 + 0x10u) >= 0)
        goto L137FF6;
    r->d[0] = rd32(m, a4 + 0x10u);         /* 0x137FDC */
    wr32(m, a4 + 0x10u, r->d[0] + 0x6F8u); /* 0x137FE0 addi.l #$6F8 */
    goto L137FF2;
L137FEC:
    r->d[0] = 0xFFFC0000u;                 /* 0x137FEC move.l #$FFFC0000,d0 */
L137FF2:
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[0]); /* 0x137FF2 add.l d0,$C(A4) */
L137FF6:
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0xCu)); /* 0x137FF6 move.w $C(A4),d0 */
    wr16(m, a5 - 0x7F06u, (uint16_t)r->d[0]);        /* 0x137FFA */
    if ((int16_t)(r->d[0] & 0xFFFFu) <= 0) {         /* 0x137FFE/0x138002 bgt 138010 */
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]); /* 0x138006 move.w d0,d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x1C0u)); /* 0x138008 */
        wr16(m, a5 + 0x1C0Cu, (uint16_t)r->d[1]);    /* 0x13800C */
    }
    /* 0x138010 cmp.w A4+0x2E,d0 ; bgt 138064 (rts) */
    if ((int16_t)(r->d[0] & 0xFFFFu) > (int16_t)rd16(m, a4 + 0x2Eu))
        goto L138064;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x2Cu)); /* 0x138018 move.w $2C(A4),d0 */
    /* 0x13801C tst.l $138066(pc,d0.w) ; beq 138064 */
    ptr = rd32(m, 0x138066u + (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) * 4));
    if (ptr == 0u)
        goto L138064;
    r->a[0] = ptr;                          /* 0x138028 movea.l $138066(pc,d0.w),a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));    /* 0x138030 move.w (a0),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) << 4)); /* 0x138032 lsl.w */
    wr16(m, a4 + 0x2Eu, (uint16_t)(rd16(m, a4 + 0x2Eu) - (uint16_t)r->d[0])); /* 0x138034 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x2Eu)); /* 0x138038 move.w $2E(A4),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(r->d[0] & 0xFFFFu) >> 4)); /* 0x13803C asr.w */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x1Fu)); /* 0x13803E andi.w #$1F */
    r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] & 0xFFFFu) << 8)); /* 0x138042 lsl.w */
    push_word(m, r, 0x0200u);               /* 0x138044 */
    push_word(m, r, 0x00E8u);               /* 0x138048 */
    push_word(m, r, (uint16_t)r->d[0]);     /* 0x13804C */
    push_long(m, r, 0x00612000u);           /* 0x13804E pea.l $612000 */
    push_long(m, r, r->a[0]);               /* 0x138054 */
    push_long(m, r, 0x13805Cu);             /* 0x138056 jsr $132902 */
    ea_132902(m, r);
    r->a[7] += 0xEu;                        /* 0x13805C lea.l $E(A7),A7 */
    wr16(m, a4 + 0x2Cu, (uint16_t)(rd16(m, a4 + 0x2Cu) + 1u)); /* 0x138060 */
L138064:
    r->a[7] = sp0 + 4u;                     /* rts pops the return address */
    return 0;
}
