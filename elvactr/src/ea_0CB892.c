/* ROM 0x0CB892: three one-shot stage cues. Each is latched by a bit of the
 * A5+0x1C84 byte and gated on a timer: bit 6 (A5+0x1BAC > 0x898) claims one
 * slot at Y 0xFF6A with tile 0x1D8 (A5+0x1C38 == 0) or 0x1C1 and plays that cue
 * through 0x32CA; bit 5 (A5+0x1C02 >= 5) claims four 0xA0-wide slots at Y
 * 0x78/0xD2/0x168/0x1C2 and queues cue 0x1D9 through 0x342E + 0x2F3A; bit 4
 * (A5+0x1BAC >= 0xCD8) releases 0x1D9 through 0x3136 and queues 0x1DA. */
#include "ea_auto.h"

/* 0x0C76EA: claim a free 4-byte slot in A5+0x1B1C, scanning from
 * A5+0x1CAC+4 in steps of 4 (at most 16 tries). Returns 1 when every slot is
 * busy (the caller's beq is taken; A0 is left at A5+0x1B1C by the lea), 0 after
 * taking one: A0 = the slot,
 * A5+0x1CAC = its offset, A5+0x1CAE = new count, A5+0x1ADC[count] = slot.
 * D0/D1/A1 are put back by the movem. */
static int l_c76ea(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0s = r->d[0], d1s = r->d[1], a1s = r->a[1];
    uint32_t base = a5 + 0x1B1Cu;
    uint32_t sp = r->a[7] - 12u;
    uint16_t off = (uint16_t)rd16(m, a5 + 0x1CACu);
    uint32_t k = 15u;
    uint16_t cnt;

    r->a[7] = sp;                                      /* 0x0C76EA movem.l d0-d1/a1,-(a7) */
    wr32(m, sp + 0u, d0s);
    wr32(m, sp + 4u, d1s);
    wr32(m, sp + 8u, a1s);

    for (;;) {
        off = (uint16_t)((uint16_t)(off + 4u) & 0x003Cu); /* 0x0C76F8 addq.w ; andi.w */
        if (rd16(m, base + (uint32_t)(int16_t)off) == 0u) /* 0x0C76FE tst.w (a0,d1.w) */
            break;
        k = (k & 0xFFFF0000u) | (uint16_t)((uint16_t)k - 1u); /* 0x0C7704 dbra */
        if ((uint16_t)k == 0xFFFFu) {
            r->d[0] = d0s;                             /* 0x0C7708 movem.l (a7)+ */
            r->d[1] = d1s;
            r->a[1] = a1s;
            r->a[7] = sp + 12u;
            r->d[0] = 0u;                              /* 0x0C770C moveq #0,d0 */
            r->a[0] = base;                            /* 0x0C76F0 lea.l $1b1c(a5),a0 stands */
            r->a[7] = sp + 16u;                        /* 0x0C770E rts */
            return 1;                                  /* beq taken: Z set */
        }
    }

    wr16(m, a5 + 0x1CACu, off);                        /* 0x0C7710 */
    cnt = (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u);      /* 0x0C7718 addq.w #1 */
    wr16(m, a5 + 0x1CAEu, cnt);
    wr32(m, a5 + 0x1ADCu + (uint32_t)((int32_t)(int16_t)cnt * 4),
         base + (uint32_t)(int16_t)off);               /* 0x0C771C..0x0C7724 */
    r->a[0] = base + (uint32_t)(int16_t)off;           /* 0x0C7714 lea.l (a0,d1.w),a0 */
    r->d[0] = d0s;                                     /* 0x0C7728 movem.l (a7)+ */
    r->d[1] = d1s;
    r->a[1] = a1s;
    r->a[7] = sp + 16u;                                /* 0x0C772C rts */
    return 0;                                          /* 0x0C7724 move.l a0,...: Z clear */
}

/* 0x00380C: A0 = long[0x7BC0 + (arg-1)*4] + 1 with arg = the word at 4(SP)
 * after the caller's push, or A0 = 0 when arg-1 >= the word count at ROM
 * 0x8334. D0 is saved and restored by the ROM. */
static void l_380c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t idx;

    r->a[7] = sp - 4u;                                 /* 0x00380C move.l d0,-(a7) */
    wr32(m, sp - 4u, r->d[0]);
    idx = (uint16_t)(rd16(m, sp + 4u) - 1u);           /* 0x003814 move.w $8(a7),d0 ; subq.w #1 */
    if (idx < rd16(m, 0x00008334u))                    /* 0x00381A cmp.w $8334.l,d0 ; bcc 0x382A */
        r->a[0] = rd32(m, 0x00007BC0u +
                       (uint32_t)((int32_t)(int16_t)idx * 4)) + 1u; /* 0x003822/0x003826 */
    else
        r->a[0] = 0u;                                  /* 0x00382A movea.l #0,a0 */
    r->d[0] = rd32(m, sp - 4u);                        /* 0x003830 move.l (a7)+,d0 */
    r->a[7] = sp + 4u;                                 /* 0x003832 rts */
}

int Ea_0CB892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x0CB892 btst.b #6,$1c84(a5) ; bne 0xCB922 ; cmpi.w #$898,$1bac(a5) ; ble */
    if ((rd8(m, a5 + 0x1C84u) & 0x40u) == 0u &&
        (int16_t)rd16(m, a5 + 0x1BACu) > (int16_t)0x0898) {
        wr8(m, a5 + 0x1C84u, (uint8_t)(rd8(m, a5 + 0x1C84u) | 0x40u)); /* 0x0CB8A4 bset.b #6 */

        if (rd16(m, a5 + 0x1C38u) == 0u) {             /* 0x0CB8AA tst.w ; bne 0xCB8EA */
            push_long(m, r, 0x0CB8B4u);                /* 0x0CB8B0 bsr.w $c76ea */
            if (l_c76ea(m, r) == 0) {                  /* 0x0CB8B4 beq 0xCB8C0 */
                wr16(m, r->a[0] + 2u, 0x01D8u);        /* 0x0CB8B6 */
                wr16(m, r->a[0], 0xFF6Au);             /* 0x0CB8BC */
            }
            push_word(m, r, 0x01D8u);                  /* 0x0CB8C0 */
            push_long(m, r, 0x0CB8CAu);                /* 0x0CB8C4 jsr $380c.l */
            l_380c(m, r);
            r->a[7] += 2u;                             /* 0x0CB8CA addq.w #2,a7 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) |        /* 0x0CB8CC move.b $1(a0),d7 */
                      (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u);
                                                       /* 0x0CB8D0 ext.w d7 */
            push_word(m, r, 0u);                       /* 0x0CB8D2 */
            push_word(m, r, (uint16_t)r->d[7]);        /* 0x0CB8D6 */
            push_word(m, r, 0x0035u);                  /* 0x0CB8D8 */
            push_word(m, r, 0x01D8u);                  /* 0x0CB8DC */
            push_long(m, r, 0x0CB8E6u);                /* 0x0CB8E0 jsr $32ca.l */
            Ea_0032CA(m, r);
            r->a[7] += 8u;                             /* 0x0CB8E6 addq.l #8,a7 */
        } else {
            push_long(m, r, 0x0CB8EEu);                /* 0x0CB8EA bsr.w $c76ea */
            if (l_c76ea(m, r) == 0) {                  /* 0x0CB8EE beq 0xCB8FA */
                wr16(m, r->a[0] + 2u, 0x01C1u);        /* 0x0CB8F0 */
                wr16(m, r->a[0], 0xFF6Au);             /* 0x0CB8F6 */
            }
            push_word(m, r, 0x01C1u);                  /* 0x0CB8FA */
            push_long(m, r, 0x0CB904u);                /* 0x0CB8FE jsr $380c.l */
            l_380c(m, r);
            r->a[7] += 2u;                             /* 0x0CB904 addq.w #2,a7 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) |        /* 0x0CB906 move.b $1(a0),d7 */
                      (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u);
                                                       /* 0x0CB90A ext.w d7 */
            push_word(m, r, 0u);                       /* 0x0CB90C */
            push_word(m, r, (uint16_t)r->d[7]);        /* 0x0CB910 */
            push_word(m, r, 0x0035u);                  /* 0x0CB912 */
            push_word(m, r, 0x01C1u);                  /* 0x0CB916 */
            push_long(m, r, 0x0CB920u);                /* 0x0CB91A jsr $32ca.l */
            Ea_0032CA(m, r);
            r->a[7] += 8u;                             /* 0x0CB920 addq.l #8,a7 */
        }
    }

    /* 0x0CB922 btst.b #5,$1c84(a5) ; bne 0xCB9B2 ; cmpi.w #$5,$1c02(a5) ; blt */
    if ((rd8(m, a5 + 0x1C84u) & 0x20u) == 0u &&
        (int16_t)rd16(m, a5 + 0x1C02u) >= 5) {
        wr8(m, a5 + 0x1C84u, (uint8_t)(rd8(m, a5 + 0x1C84u) | 0x20u)); /* 0x0CB934 bset.b #5 */

        push_long(m, r, 0x0CB940u);                    /* 0x0CB93A bsr.w $c76ea */
        if (l_c76ea(m, r) == 0) {                      /* 0x0CB93E beq 0xCB94A */
            wr16(m, r->a[0] + 2u, 0x00A0u);            /* 0x0CB940 */
            wr16(m, r->a[0], 0x0078u);                 /* 0x0CB946 */
        }
        push_long(m, r, 0x0CB950u);                    /* 0x0CB94A bsr.w $c76ea */
        if (l_c76ea(m, r) == 0) {                      /* 0x0CB94E beq 0xCB95A */
            wr16(m, r->a[0] + 2u, 0x00A0u);            /* 0x0CB950 */
            wr16(m, r->a[0], 0x00D2u);                 /* 0x0CB956 */
        }
        push_long(m, r, 0x0CB960u);                    /* 0x0CB95A bsr.w $c76ea */
        if (l_c76ea(m, r) == 0) {                      /* 0x0CB95E beq 0xCB96A */
            wr16(m, r->a[0] + 2u, 0x00A0u);            /* 0x0CB960 */
            wr16(m, r->a[0], 0x0168u);                 /* 0x0CB966 */
        }
        push_long(m, r, 0x0CB970u);                    /* 0x0CB96A bsr.w $c76ea */
        if (l_c76ea(m, r) == 0) {                      /* 0x0CB96E beq 0xCB97A */
            wr16(m, r->a[0] + 2u, 0x00A0u);            /* 0x0CB970 */
            wr16(m, r->a[0], 0x01C2u);                 /* 0x0CB976 */
        }

        if (rd8(m, a5 + 0x1C4Bu) == 0u) {              /* 0x0CB97A tst.b ; bne 0xCB9B2 */
            push_word(m, r, 0x01D9u);                  /* 0x0CB980 */
            push_long(m, r, 0x0CB98Au);                /* 0x0CB984 jsr $380c.l */
            l_380c(m, r);
            r->a[7] += 2u;                             /* 0x0CB98A addq.w #2,a7 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) |        /* 0x0CB98C move.b $1(a0),d7 */
                      (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u);
                                                       /* 0x0CB990 ext.w d7 */
            push_word(m, r, (uint16_t)r->d[7]);        /* 0x0CB992 */
            push_word(m, r, 0x01D9u);                  /* 0x0CB994 */
            push_long(m, r, 0x0CB99Eu);                /* 0x0CB998 jsr $342e.l */
            Ea_00342E(m, r);
            r->a[7] += 4u;                             /* 0x0CB99E addq.l #4,a7 */
            push_word(m, r, 0x01D9u);                  /* 0x0CB9A0 */
            push_long(m, r, 0x0CB9AAu);                /* 0x0CB9A4 jsr $2f3a.l */
            Ea_002F3A(m, r);
            r->a[7] += 2u;                             /* 0x0CB9AA addq.l #2,a7 */
            wr16(m, a5 + 0x1C86u, 0x01D9u);            /* 0x0CB9AC */
        }
    }

    /* 0x0CB9B2 btst.b #4,$1c84(a5) ; bne 0xCBA0C ; cmpi.w #$cd8,$1bac(a5) ; blt */
    if ((rd8(m, a5 + 0x1C84u) & 0x10u) == 0u &&
        (int16_t)rd16(m, a5 + 0x1BACu) >= (int16_t)0x0CD8) {
        wr8(m, a5 + 0x1C84u, (uint8_t)(rd8(m, a5 + 0x1C84u) | 0x10u)); /* 0x0CB9C2 bset.b #4 */

        push_word(m, r, 0x01D9u);                      /* 0x0CB9C8 */
        push_long(m, r, 0x0CB9D2u);                    /* 0x0CB9CC jsr $3136.l */
        Ea_003136(m, r);
        r->a[7] += 2u;                                 /* 0x0CB9D2 addq.l #2,a7 */

        if (rd8(m, a5 + 0x1C4Bu) == 0u) {              /* 0x0CB9D4 tst.b ; bne 0xCBA0C */
            push_word(m, r, 0x01DAu);                  /* 0x0CB9DA */
            push_long(m, r, 0x0CB9E4u);                /* 0x0CB9DE jsr $380c.l */
            l_380c(m, r);
            r->a[7] += 2u;                             /* 0x0CB9E4 addq.w #2,a7 */
            r->d[7] = (r->d[7] & 0xFFFF0000u) |        /* 0x0CB9E6 move.b $1(a0),d7 */
                      (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u);
                                                       /* 0x0CB9EA ext.w d7 */
            push_word(m, r, (uint16_t)r->d[7]);        /* 0x0CB9EC */
            push_word(m, r, 0x01DAu);                  /* 0x0CB9EE */
            push_long(m, r, 0x0CB9F8u);                /* 0x0CB9F2 jsr $342e.l */
            Ea_00342E(m, r);
            r->a[7] += 4u;                             /* 0x0CB9F8 addq.l #4,a7 */
            push_word(m, r, 0x01DAu);                  /* 0x0CB9FA */
            push_long(m, r, 0x0CBA04u);                /* 0x0CB9FE jsr $2f3a.l */
            Ea_002F3A(m, r);
            r->a[7] += 2u;                             /* 0x0CBA04 addq.l #2,a7 */
            wr16(m, a5 + 0x1C86u, 0x01DAu);            /* 0x0CBA06 */
        }
    }
    r->a[7] += 4u;                                     /* 0x0CBA0C rts */
    return 0;
}
