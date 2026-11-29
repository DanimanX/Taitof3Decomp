/* ROM 0x0CB27A: stage-event cue dispatcher, run once per frame. Two latched
 * blocks, each behind a bit of the A5+0x1C65 flag byte and an A5+0x1BAC stage
 * threshold:
 *   bit 7: A5+0x1BAC >= 0x798 -> object record 0x1D4 (A5+0x1C38 clear) or
 *          0x1C1, its 4-word 0x0032CA sound record (id, 0x35, the sign-extended
 *          byte at record+1, 0) and, when 0x0C76EA hands out a sprite slot,
 *          id at slot+2 and 0xFF4C at slot+0;
 *   bit 6: A5+0x1BAC >= 0xA40 and A5+0x1C02 >= 7 -> record 0x1D7 through
 *          0x00342E (sound) and 0x002F3A (effect dispatch). */
#include "ea_auto.h"

/* ROM 0x00380C: a0 = long table 0x7BC0[id-1] + 1 while 1 <= id <= w[0x8334]
 * (unsigned), else 0. Only A0 changes. */
static uint32_t sub_380C(const f3mem_t *m, uint16_t id)
{
    int16_t i = (int16_t)(uint16_t)(id - 1u);        /* 0x003818 subq.w #$1,d0 */

    if ((uint16_t)i >= rd16(m, 0x00008334u))         /* 0x00381A/0x003820 bcc */
        return 0u;                                   /* 0x00382A movea.l #$0,a0 */
    return rd32(m, 0x00007BC0u + (uint32_t)((int32_t)i * 4)) + 1u; /* 0x003822/0x003826 */
}

/* ROM 0x0C76EA: claim the next free word of the A5+0x1B1C ring: probe 16 words
 * from A5+0x1CAC with step 4 and mask 0x3C. D0/D1/A1 are saved, so only memory
 * changes. On success A5+0x1CAC = probe, A5+0x1CAE += 1, a0 = the slot and the
 * slot pointer goes to A5+0x1ADC+4*counter; the `move.l a0,(a1,d0.w*4)` that
 * ends that path clears Z, which is what the caller's beq tests (the failure
 * path ends in `moveq #$0,d0`, so it must not be tested as "D0 != 0").
 * Returns 1 on success with r->a[0] set, 0 on failure. */
static int sub_C76EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t base = a5 + 0x1B1Cu;                    /* 0x0C76F0 */
    uint16_t d1 = rd16(m, a5 + 0x1CACu);             /* 0x0C76F4 */
    int probe;

    for (probe = 0; probe <= 0x0F; probe++) {        /* 0x0C76EE moveq #$f,d0 */
        d1 = (uint16_t)(d1 + 4u);                    /* 0x0C76F8 */
        d1 = (uint16_t)(d1 & 0x003Cu);               /* 0x0C76FA */
        if (rd16(m, base + (uint32_t)(int16_t)d1) == 0u) /* 0x0C76FE tst.w */
            break;
    }
    if (probe > 0x0F) {                              /* 0x0C7704 dbra / 0x0C770C */
        r->d[0] = 0u;
        r->a[0] = base;
        return 0;
    }
    wr16(m, a5 + 0x1CACu, d1);                       /* 0x0C7710 */
    base = base + (uint32_t)(int16_t)d1;             /* 0x0C7714 lea (a0,d1.w) */
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u)); /* 0x0C7718 */
    wr32(m, a5 + 0x1ADCu
         + (uint32_t)((int16_t)(uint16_t)rd16(m, a5 + 0x1CAEu) * 4), base); /* 0x0C7724 */
    r->a[0] = base;
    return 1;
}

/* ROM 0x003706: slope-corrected pitch byte from A5-0x7F2A written to
 * A5-0x7E18 (D0 is saved by the ROM). w[A5-0x7E1C] and w[A5-0x7E1A] pick the
 * branch sign. Returns the byte stored. */
static uint8_t sub_3706(const f3mem_t *m)
{
    const uint32_t a5 = 0x00408000u;
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);             /* 0x00370C */
    int16_t v;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {               /* 0x003710 tst.w ; beq */
        v = (int16_t)(uint16_t)(d0 - 0x20u);         /* 0x003716 subi.w #$20 */
        if (v >= 0) {                                /* 0x00371A bge.b */
            v = (int16_t)rd16(m, a5 - 0x7E1Au);      /* 0x00373C */
        } else {
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);         /* 0x00371C/0x003720 */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au)); /* 0x003722 */
        }
    } else {
        v = (int16_t)(uint16_t)(d0 - 0x20u);         /* 0x003728 */
        if (v > 0) {                                 /* 0x00372C ble.b */
            int32_t p = (int32_t)v * (int16_t)rd16(m, a5 - 0x7E1Au);
            v = (int16_t)(uint16_t)(p >> 8);         /* 0x00372E/0x003732 */
            v = (int16_t)(uint16_t)(0u - (uint16_t)v); /* 0x003734 neg.w */
            v = (int16_t)(uint16_t)(v + rd16(m, a5 - 0x7E1Au)); /* 0x003736 */
        } else {
            v = (int16_t)rd16(m, a5 - 0x7E1Au);      /* 0x00373C */
        }
    }
    /* 0x003740 andi.b #$7f,d0 ; 0x003744 move.b d0,-$7e18(a5) */
    v = (int16_t)((uint16_t)v & 0x007Fu);
    wr8(m, a5 - 0x7E18u, (uint8_t)v);
    return (uint8_t)v;
}

/* ROM 0x0032CA: if the object record `id` is live in the A5-0x7EAC table,
 * queue one 5-byte 0x0789 sound record {byte(rec), pitch(arg3), pitch(arg4),
 * arg2 low byte, 0} at A5-0x7E2C and emit it with 0x002E8C (which advances the
 * 0xC00480 DPRAM index), then double that index. D0/D1/A0-A2 are saved, so the
 * only visible changes are the A5-0x7E18/0x7E19/0x7E1A/0x7E1C/0x7E2C block and
 * the DPRAM. */
static void sub_32CA(const f3mem_t *m, f3regs_t *r, uint16_t id,
                     uint16_t a2, uint16_t a3, uint16_t a4)
{
    uint32_t a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint32_t sv_a0 = r->a[0], sv_a1 = r->a[1], sv_a2 = r->a[2];
    uint32_t a0;
    uint16_t d0, d1;
    uint8_t b3 = (uint8_t)a3, b4 = (uint8_t)a4;

    /* 0x0032CE $18(a7) = arg1 ; 0x0032D2/0x0032D6/0x0032DA */
    a0 = rd32(m, rd32(m, a5 - 0x7EB4u) + (uint32_t)((int16_t)id * 4)) + 1u;
    d0 = (uint16_t)(rd8(m, a0) & 0x7Fu);             /* 0x0032DE..0x0032E2 */
    if (rd8(m, a5 - 0x7EACu + (uint32_t)(int16_t)d0) == 0u) /* 0x0032E6..0x0032EE */
        goto out;                                    /* 0x0032EE beq $3368 */

    r->a[1] = 0x00C00000u;                           /* 0x0032F0 lea.l */
    d1 = (uint16_t)(rd16(m, 0x00C00480u) >> 1);      /* 0x0032F6/0x0032FA */
    r->d[1] = (sv_d1 & 0xFFFF0000u) | d1;

    if ((int8_t)b3 < 0)                              /* 0x0032FC tst.b $1d(a7) ; bpl */
        b3 = rd8(m, a0 + 1u);                        /* 0x003302 */
    if ((int8_t)b4 < 0)                              /* 0x003308 tst.b $1f(a7) ; bpl */
        b4 = rd8(m, a0 + 1u);                        /* 0x00330E */

    wr16(m, a5 - 0x7E1Cu, 0u);                       /* 0x003314 */
    wr16(m, a5 - 0x7E1Au, 0u);                       /* 0x003318 */
    wr8(m, a5 - 0x7E19u, b3);                        /* 0x00331C */
    b3 = sub_3706(m);                                /* 0x003322 bsr.w $3706 */
    /* 0x003326 move.b -$7e18(a5),$1d(a7) */

    wr16(m, a5 - 0x7E1Cu, 0u);                       /* 0x00332C */
    wr16(m, a5 - 0x7E1Au, 0u);                       /* 0x003330 */
    wr8(m, a5 - 0x7E19u, b4);                        /* 0x003334 */
    b4 = sub_3706(m);                                /* 0x00333A bsr.w $3706 */
    /* 0x00333E move.b -$7e18(a5),$1f(a7) */

    /* 0x003344..0x00335A: tag 0x789 + the five record bytes */
    wr16(m, a5 - 0x7E2Cu, 0x0789u);
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));
    wr8(m, a5 - 0x7E29u, b3);
    wr8(m, a5 - 0x7E28u, b4);
    wr8(m, a5 - 0x7E27u, (uint8_t)a2);
    wr8(m, a5 - 0x7E26u, 0u);

    push_long(m, r, 0x003362u);                      /* 0x00335E bsr.w $2e8c */
    Ea_002E8C(m, r);                                 /* advances r->d[1] */

    /* 0x003362 add.w d1,d1 ; 0x003364 move.w d1,$480(a1) */
    d1 = (uint16_t)((uint16_t)r->d[1] * 2u);
    wr16(m, 0x00C00480u, d1);

out:
    r->d[0] = sv_d0;                                 /* 0x003368 movem.l (a7)+ */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[2] = sv_a2;
}

int Ea_0CB27A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, d7;

    /* ---- 0x0CB27A..0x0CB2CE: record 0x1D4 / 0x1C1 ---- */
    if ((int8_t)rd8(m, a5 + 0x1C65u) >= 0             /* bmi.w $cb308 */
        && (int16_t)rd16(m, a5 + 0x1BACu) >= 0x0798) { /* blt.b $cb308 */
        uint16_t id = (rd16(m, a5 + 0x1C38u) == 0u) ? 0x01D4u : 0x01C1u;

        /* 0x0CB28A bset.b #7,$1c65(a5) */
        wr8(m, a5 + 0x1C65u, (uint8_t)(rd8(m, a5 + 0x1C65u) | 0x80u));

        push_word(m, r, id);                         /* 0x0CB296 / 0x0CB2D0 */
        a0 = sub_380C(m, id);                        /* 0x0CB29A jsr $380c */
        r->a[0] = a0;
        r->a[7] += 2u;                               /* 0x0CB2A0 addq.w #$2,a7 */
        d7 = (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u); /* 0x0CB2A2/0x0CB2A6 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

        /* 0x0CB2A8..0x0CB2BC: push 0, d7, 0x35, id ; jsr $32ca ; addq.l #8 */
        sub_32CA(m, r, id, 0x0035u, (uint16_t)d7, 0x0000u);

        /* 0x0CB2BE bsr.w $c76ea ; 0x0CB2C2 beq.b */
        if (sub_C76EA(m, r)) {
            wr16(m, r->a[0] + 2u, id);               /* 0x0CB2C4 / 0x0CB2FE */
            wr16(m, r->a[0], 0xFF4Cu);               /* 0x0CB2CA / 0x0CB304 */
        }
    }

    /* ---- 0x0CB308..0x0CB352: record 0x1D7 ---- */
    if ((rd8(m, a5 + 0x1C65u) & 0x40u) == 0u           /* btst.b #6 ; bne.b $cb352 */
        && (int16_t)rd16(m, a5 + 0x1BACu) >= 0x0A40     /* 0x0CB310 blt.b */
        && (int16_t)rd16(m, a5 + 0x1C02u) >= 7) {       /* 0x0CB318 blt.b */
        /* 0x0CB320 bset.b #6,$1c65(a5) */
        wr8(m, a5 + 0x1C65u, (uint8_t)(rd8(m, a5 + 0x1C65u) | 0x40u));

        push_word(m, r, 0x01D7u);                    /* 0x0CB326 */
        a0 = sub_380C(m, 0x01D7u);                   /* 0x0CB32A jsr $380c */
        r->a[0] = a0;
        r->a[7] += 2u;                               /* 0x0CB330 */
        d7 = (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u); /* 0x0CB332/0x0CB336 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

        /* 0x0CB338..0x0CB344: push d7, 0x1D7 ; jsr $342e ; addq.l #4,a7 */
        push_word(m, r, (uint16_t)d7);
        push_word(m, r, 0x01D7u);
        push_long(m, r, 0x0CB344u);
        Ea_00342E(m, r);
        r->a[7] += 4u;

        /* 0x0CB346..0x0CB350: push 0x1D7 ; jsr $2f3a ; addq.l #2,a7 */
        push_word(m, r, 0x01D7u);
        push_long(m, r, 0x0CB350u);
        Ea_002F3A(m, r);
        r->a[7] += 2u;
    }

    r->a[7] = sp + 4u;                               /* 0x0CB352 rts */
    return 0;
}
