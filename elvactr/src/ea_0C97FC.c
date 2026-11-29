/* ROM 0x0C97FC: one frame of the stage-2 intro/timer script. Runs eleven
 * sub-steps in ROM order: the countdown clamp (0x0C982A), the elevator-lock
 * window (0x0C993A), the 0x1C5E message triggers (0x0C999C), the 0x1C62
 * trigger, the 0x63F000 wipe (0x0C9A9A), the camera scroll copy
 * (0x0C9A24/0x0C9A4A), the 0x1C70 sprite flush (0x0C9BFC), the 0x0C997E
 * clamp and the 0x0C900 corridor fade (0x0C98CC), then the 0x0C989A state
 * kill. Each sub-step is already translated as Ea_* where available. */
#include "ea_auto.h"

/* asr.w: arithmetic right shift of a 16-bit word. */
static uint16_t s_asr16(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* muls.w: 16x16 signed product in the low word, upper word zeroed. */
static uint16_t s_mulsw(uint16_t a, uint16_t b)
{
    return (uint16_t)((int32_t)(int16_t)a * (int32_t)(int16_t)b);
}

/* 0x003706: fold the A5-0x7F2A origin into A5-0x7E1A and store the 7-bit
 * result as the high byte of A5-0x7E1A. D0 is saved and restored. */
static void h_3706(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x7F2Au);           /* 0x00370C */
    uint16_t ref = rd16(m, a5 - 0x7E1Au);
    uint16_t res;

    if (rd16(m, a5 - 0x7E1Cu) != 0u) {             /* 0x003710 beq $3728 */
        res = (uint16_t)(d0 - 0x0020u);            /* 0x003716 subi.w #$20 */
        if ((int16_t)res >= 0) {                   /* 0x00371A bge $373c */
            res = ref;
        } else {
            res = s_asr16(s_mulsw(res, ref), 8);   /* 0x00371C muls/asr #8 */
            res = (uint16_t)(res + ref);           /* 0x003722 add.w */
        }
    } else {
        res = (uint16_t)(d0 - 0x0020u);            /* 0x003728 subi.w #$20 */
        if ((int16_t)res <= 0) {                   /* 0x00372C ble $373c */
            res = ref;
        } else {
            res = s_asr16(s_mulsw(res, ref), 8);   /* 0x00372E muls/asr #8 */
            res = (uint16_t)(0u - res);            /* 0x003734 neg.w */
            res = (uint16_t)(res + ref);           /* 0x003736 add.w */
        }
    }
    res = (uint16_t)(res & 0x007Fu);               /* 0x003740 andi.b #$7f */
    wr8(m, a5 - 0x7E18u, (uint8_t)res);            /* 0x003744 move.b d0,-$7e18(a5) */
}                                                  /* d0 restored at 0x003748 */

/* 0x00380C: A0 = the object list entry for word index (arg - 1) plus one, or
 * NULL when the index is out of range. D0 is saved and restored. */
static void h_380C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, sp + 4u) - 1u);        /* 0x003814/0x003818 */
    if (d0 >= rd16(m, 0x00008334u)) {              /* 0x00381A cmp.w/bcc */
        a0 = 0u;                                   /* 0x00382A */
    } else {
        a0 = rd32(m, 0x00007BC0u +
                  (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x003822 */
        a0 = (a0 & 0xFFFF0000u) | (uint16_t)((uint16_t)a0 + 1u); /* 0x003826 */
    }
    r->a[0] = a0;
    r->a[7] = sp + 4u;                             /* 0x003832 rts */
}

/* 0x0032CA: queue one 6-byte sprite command (0x0789) for object index arg0
 * when the A5-0x7EAC enable byte is set, then flush it into sprite RAM at
 * 0xC00000 and publish the advanced D1. Four word stack args at +4..+10. */
static void h_32CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    /* 0x0032CA movem.l d0-d1/a0-a2,-(a7) */
    push_long(m, r, a2);
    push_long(m, r, a1);
    push_long(m, r, a0);
    push_long(m, r, d1);
    push_long(m, r, d0);

    d0 = set_word(d0, rd16(m, sp + 4u));           /* 0x0032CE move.w $18(a7),d0 */
    a0 = rd32(m, a5 - 0x7EB4u);                    /* 0x0032D2 */
    a0 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u); /* 0x0032D6 */
    a0 += 1u;                                      /* 0x0032DA adda.w #$1,a0 */
    d0 = set_word(d0, 0u);                         /* 0x0032DE moveq #$0,d0 */
    d0 = set_word(d0, rd8(m, a0));                 /* 0x0032E0 move.b (a0),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 0x007Fu)); /* 0x0032E2 */
    a1 = a5 - 0x7EACu;                             /* 0x0032E6 */
    if (rd8(m, a1 + (uint32_t)(uint16_t)d0) == 0u) /* 0x0032EA tst.b/beq */
        goto epilogue;                             /* 0x0032EE -> 0x003368 */

    a1 = 0x00C00000u;                              /* 0x0032F0 */
    d1 = set_word(d1, rd16(m, a1 + 0x0480u));      /* 0x0032F6 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 >> 1u)); /* 0x0032FA lsr.w #1 */

    if ((int8_t)rd8(m, sp + 9u) < 0) {             /* 0x0032FC tst.b $1d(a7) */
        wr8(m, sp + 9u, rd8(m, a0 + 1u));          /* 0x003302 */
    }
    if ((int8_t)rd8(m, sp + 11u) < 0) {            /* 0x003308 tst.b $1f(a7) */
        wr8(m, sp + 11u, rd8(m, a0 + 1u));         /* 0x00330E */
    }

    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x003314 */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x003318 */
    wr8(m, a5 - 0x7E19u, rd8(m, sp + 9u));         /* 0x00331C */
    push_long(m, r, 0x003326u);                    /* 0x003322 bsr $3706 */
    h_3706(m, r);
    wr8(m, sp + 9u, rd8(m, a5 - 0x7E18u));         /* 0x003326 */

    wr16(m, a5 - 0x7E1Cu, 0u);                     /* 0x00332C */
    wr16(m, a5 - 0x7E1Au, 0u);                     /* 0x003330 */
    wr8(m, a5 - 0x7E19u, rd8(m, sp + 11u));        /* 0x003334 */
    push_long(m, r, 0x00333Eu);                    /* 0x00333A bsr $3706 */
    h_3706(m, r);
    wr8(m, sp + 11u, rd8(m, a5 - 0x7E18u));        /* 0x00333E */

    a2 = a5 - 0x7E2Cu;                             /* 0x003344 */
    wr16(m, a2, 0x0789u); a2 += 2u;                /* 0x003348 move.w #$789,(a2)+ */
    wr8(m, a2, rd8(m, a0)); a2 += 1u;              /* 0x00334C move.b (a0),(a2)+ */
    wr8(m, a2, rd8(m, sp + 9u)); a2 += 1u;         /* 0x00334E */
    wr8(m, a2, rd8(m, sp + 11u)); a2 += 1u;        /* 0x003352 */
    wr8(m, a2, rd8(m, sp + 7u)); a2 += 1u;         /* 0x003356 */
    wr8(m, a2, 0u); a2 += 1u;                      /* 0x00335A */
    push_long(m, r, 0x003362u);                    /* 0x00335E bsr $2e8c */
    r->a[2] = a2;
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    Ea_002E8C(m, r);
    a1 = r->a[1];
    d1 = r->d[1];
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + (uint16_t)d1)); /* 0x003362 */
    wr16(m, a1 + 0x0480u, (uint16_t)d1);           /* 0x003364 */

epilogue:
    d0 = rd32(m, r->a[7] + 0u);                    /* 0x003368 movem.l (a7)+ */
    d1 = rd32(m, r->a[7] + 4u);
    a0 = rd32(m, r->a[7] + 8u);
    a1 = rd32(m, r->a[7] + 12u);
    a2 = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->d[0] = d0; r->d[1] = d1;
    r->a[0] = a0; r->a[1] = a1; r->a[2] = a2;
    r->a[7] += 4u;                                 /* 0x00336C rts */
}

/* 0x0C76EA: claim a free 4-byte sprite slot from the A5+0x1B1C ring, publish
 * the new cursor in A5+0x1CAC and push the slot on the A5+0x1ADC stack. A0 is
 * the slot, D0 stays as it entered (the success path restores it). */
static void h_C76EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], a1 = r->a[1];
    uint32_t a0;
    uint16_t slot;

    d0 = 0x0000000Fu;                              /* 0x0C76EE moveq #$f,d0 */
    a0 = a5 + 0x1B1Cu;                             /* 0x0C76F0 lea.l */
    d1 = set_word(d1, rd16(m, a5 + 0x1CACu));      /* 0x0C76F4 */
    for (;;) {
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 4u));  /* 0x0C76F8 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 & 0x003Cu)); /* 0x0C76FA */
        if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1) == 0u)
            break;                                 /* 0x0C7702 beq $c7710 */
        if ((uint16_t)d0 == 0u) {                  /* 0x0C7704 dbra d0 */
            /* 0x0C7708 movem.l (a7)+ restores D0/D1/A1, then 0x0C770C
             * moveq #$0,d0: the failure leaves D0 = 0 and the slot in A0. */
            r->d[0] = 0u;
            r->d[1] = d1;
            r->a[1] = a1;
            r->a[7] += 4u;                         /* 0x0C770E rts */
            return;
        }
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));
    }

    /* 0x0C7710: slot found. */
    wr16(m, a5 + 0x1CACu, (uint16_t)d1);           /* 0x0C7710 */
    slot = (uint16_t)d1;
    wr16(m, a5 + 0x1CAEu, (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u)); /* 0x0C7718 */
    {
        uint16_t idx = rd16(m, a5 + 0x1CAEu);      /* 0x0C771C */
        uint32_t a0slot = a0 + (uint32_t)(int32_t)(int16_t)slot; /* 0x0C7714 */

        wr32(m, a5 + 0x1ADCu + (uint32_t)(int32_t)(int16_t)idx * 4u, a0slot);
        r->a[0] = a0slot;
    }
    r->d[0] = d0;                                  /* restored by movem at 0x0C7728 */
    r->d[1] = d1;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x0C772C rts */
}

/* 0x0C982A: clamp the 0x1C16 countdown and, once 0x1C78 passes 0x12C, set the
 * 0x1C76 latch and scan the 0x41D924 object list to arm the 0x1C14 kill. */
static void h_C982A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], a0 = r->a[0], a1 = r->a[1];

    if (rd16(m, a5 + 0x1C76u) != 0u)               /* 0x0C982A tst.w/bne */
        return;
    if (rd16(m, a5 + 0x1C02u) != 2u)               /* 0x0C9830/0x0C9836 */
        return;
    if ((int16_t)rd16(m, a5 + 0x1C16u) > 0x0257)   /* 0x0C9838 cmpi.w #$257 */
        wr16(m, a5 + 0x1C16u, 0x0257u);            /* 0x0C9840 */

    if (rd16(m, a5 + 0x1BF4u) == 0u) {             /* 0x0C9846 beq $c9894 */
        wr16(m, a5 + 0x1C78u, 0u);
        return;
    }
    if (rd16(m, a5 + 0x1C22u) == 0u) {             /* 0x0C984C beq $c9894 */
        wr16(m, a5 + 0x1C78u, 0u);
        return;
    }
    wr16(m, a5 + 0x1C78u, (uint16_t)(rd16(m, a5 + 0x1C78u) + 1u)); /* 0x0C9852 */
    if ((int16_t)rd16(m, a5 + 0x1C78u) <= 0x012C)  /* 0x0C9856 cmpi.w #$12c */
        return;                                    /* 0x0C985C ble $c9892 */

    wr8(m, a5 + 0x1C76u, 0xFFu);                   /* 0x0C985E st.b $1c76(a5) */
    d0 = set_word(d0, rd16(m, 0x0041D920u));       /* 0x0C9862 move.w $41d920.l,d0 */
    a1 = 0x0041D924u;                              /* 0x0C9868 lea.l $41d924.l,a1 */
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0C986E movea.l (a1)+,a0 */
        a1 += 4u;
        if ((int8_t)rd8(m, a0) < 0) {              /* 0x0C9870 tst.b/bpl */
            if (rd16(m, a0 + 8u) == 3u) {          /* 0x0C9874 cmpi.w #$3,$8(a0) */
                wr8(m, a0, (uint8_t)(rd8(m, a0) & 0x03u)); /* 0x0C987C andi.b */
                wr16(m, a5 + 0x1C14u, 0u);         /* 0x0C9880 */
                wr16(m, a5 + 0x1C22u, 0u);         /* 0x0C9884 */
                wr8(m, a5 + 0x1BC2u, 0xFFu);       /* 0x0C9888 */
                goto out;                          /* 0x0C988C rts */
            }
        }
        if ((uint16_t)d0 == 0u) {                  /* 0x0C988E dbra d0 */
            d0 = set_word(d0, 0xFFFFu);
            break;
        }
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));
    }

out:
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
}

/* 0x0C993A: clear the A5+0x1BDA "elevator locked" byte outside the 0x1B0..0x670
 * corridor, or while the player is still below the 0xE8 threshold. */
static void h_C993A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a5 + 0x1BACu) >= 0x0670)  /* 0x0C993A cmpi.w #$670 */
        return;
    wr16(m, a5 + 0x1BDAu, 0u);                     /* 0x0C9942 clr.w $1bda(a5) */
    if ((int16_t)rd16(m, a5 + 0x1BACu) >= 0x01B0)  /* 0x0C9946 cmpi.w #$1b0 */
        return;
    if (rd16(m, a5 + 0x1BD4u) != 4u)               /* 0x0C994E cmpi.w #$4 */
        return;
    wr8(m, a5 + 0x1BDAu, 0xFFu);                   /* 0x0C9958 st.b $1bda(a5) */
    if (rd16(m, a5 - 0x0840u) != 0u)               /* 0x0C995C tst.w -$840(a5) */
        if ((int16_t)rd16(m, a5 - 0x07DCu) < 0x00E8) /* 0x0C9962 */
            return;
    if (rd16(m, a5 + 0x009Cu) != 0u)               /* 0x0C996A tst.w $9c(a5) */
        if ((int16_t)rd16(m, a5 + 0x0100u) < 0x00E8) /* 0x0C9970 */
            return;
    wr8(m, a5 + 0x1BDAu, 0x00u);                   /* 0x0C9978 sf.b $1bda(a5) */
}

/* 0x0C999C: fire the one-shot 0x1C5E message (and its two sprite slots) and
 * the 0x1C5E bit-6 one-shot for the 0x1C02 == 2 state. */
static void h_C999C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    if ((int8_t)rd8(m, a5 + 0x1C5Eu) < 0)          /* 0x0C999C tst.b/bmi */
        goto bit6;
    if (rd16(m, a5 + 0x1C02u) != 3u)               /* 0x0C99A2 cmpi.w #$3 */
        goto bit6;
    wr8(m, a5 + 0x1C5Eu, (uint8_t)(rd8(m, a5 + 0x1C5Eu) | 0x80u)); /* 0x0C99AA */
    wr32(m, a5 + 0x1C42u, 0x000C9D9Au);            /* 0x0C99B0 move.l #$c9d9a */
    wr8(m, a5 + 0x1C36u, 0xFFu);                   /* 0x0C99B8 */
    push_long(m, r, 0x0C99C0u);                    /* 0x0C99BC bsr $c76ea */
    h_C76EA(m, r);
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x0C99C0 beq $c99cc */
        a0 = r->a[0];
        wr16(m, a0 + 0x0002u, 0x009Du);            /* 0x0C99C2 move.w #$9d,$2(a0) */
        wr16(m, a0, 0x00B4u);                      /* 0x0C99C8 move.w #$b4,(a0) */
    }
    push_long(m, r, 0x0C99CCu);                    /* 0x0C99CC bsr $c76ea */
    h_C76EA(m, r);
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x0C99D0 beq $c99dc */
        a0 = r->a[0];
        wr16(m, a0 + 0x0002u, 0x009Du);            /* 0x0C99D2 */
        wr16(m, a0, 0x014Au);                      /* 0x0C99D8 move.w #$14a,(a0) */
    }

bit6:
    if (rd8(m, a5 + 0x1C5Eu) & 0x40u)              /* 0x0C99DC btst.b #$6 */
        return;                                    /* 0x0C99E2 bne */
    if (rd16(m, a5 + 0x1C02u) != 2u)               /* 0x0C99E4 cmpi.w #$2 */
        return;
    wr8(m, a5 + 0x1C5Eu, (uint8_t)(rd8(m, a5 + 0x1C5Eu) | 0x40u)); /* 0x0C99EC */
    push_long(m, r, 0x0C99F6u);                    /* 0x0C99F2 bsr $c76ea */
    h_C76EA(m, r);
    if ((uint16_t)r->d[0] != 0u) {                 /* 0x0C99F6 beq $c9a02 */
        a0 = r->a[0];
        wr16(m, a0 + 0x0002u, 0x009Eu);            /* 0x0C99F8 move.w #$9e,$2(a0) */
        wr16(m, a0, 0x0078u);                      /* 0x0C99FE move.w #$78,(a0) */
    }
}

/* 0x0C9A04: one-shot for the 0x1C02 == 5 state. */
static void h_C9A04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C62u) != 0u)                /* 0x0C9A04 tst.b/bne */
        return;
    if (rd16(m, a5 + 0x1C02u) != 5u)               /* 0x0C9A0A cmpi.w #$5 */
        return;
    wr8(m, a5 + 0x1C62u, 0xFFu);                   /* 0x0C9A12 st.b */
    wr32(m, a5 + 0x1C42u, 0x000CA1A0u);            /* 0x0C9A16 move.l #$ca1a0 */
    wr8(m, a5 + 0x1C36u, 0xFFu);                   /* 0x0C9A1E st.b */
}

/* 0x0C9A24: copy the camera x (A5+0x1BC4) into the A5-0x7F12 scroll word once
 * it passes 0xFB80. */
static void h_C9A24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];

    if ((int16_t)rd16(m, a5 + 0x1BC4u) < (int16_t)0xFB80) { /* 0x0C9A24 blt */
        wr16(m, a5 - 0x7F12u, 0u);                 /* 0x0C9A40 */
        wr16(m, a5 - 0x7F0Eu, 0u);                 /* 0x0C9A44 */
        return;
    }
    d0 = set_word(d0, rd16(m, a5 + 0x1BC4u));      /* 0x0C9A2C */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0xFCC0u)); /* 0x0C9A30 */
    d0 = set_word(d0, s_asr16((uint16_t)d0, 3));   /* 0x0C9A34 asr.w #3 */
    wr16(m, a5 - 0x7F12u, (uint16_t)d0);           /* 0x0C9A36 */
    wr16(m, a5 - 0x7F0Eu, 0u);                     /* 0x0C9A3A */
    r->d[0] = d0;
}

/* 0x0C9A4A: drain the A5+0x1C4A shutter counter and publish its negative low
 * word at A5+0xA3C. */
static void h_C9A4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    int32_t left;

    if ((int32_t)rd32(m, a5 + 0x1C4Au) <= 0)       /* 0x0C9A4A tst.l/ble */
        return;
    if ((int16_t)rd16(m, a5 + 0x1BC4u) < (int16_t)0xFE00) { /* 0x0C9A50 blt */
        wr32(m, a5 + 0x1C4Au, 0u);                 /* 0x0C9A90 */
        wr16(m, a5 + 0x0A3Cu, 0u);                 /* 0x0C9A94 */
        return;
    }
    wr16(m, a5 + 0x1C6Eu, (uint16_t)(rd16(m, a5 + 0x1C6Eu) + 1u)); /* 0x0C9A58 */
    if ((int16_t)rd16(m, a5 + 0x1C6Eu) < 0x0258)   /* 0x0C9A5C cmpi.w #$258 */
        return;
    if ((int32_t)rd32(m, a5 + 0x1C4Eu) > 0x1800)   /* 0x0C9A64 cmpi.l #$1800 */
        wr32(m, a5 + 0x1C4Eu, rd32(m, a5 + 0x1C4Eu) - 0x120u); /* 0x0C9A6E */
    d0 = rd32(m, a5 + 0x1C4Eu);                    /* 0x0C9A76 */
    left = (int32_t)(rd32(m, a5 + 0x1C4Au) - d0);  /* 0x0C9A7A sub.l */
    if (left < 0) {                                /* 0x0C9A7E bpl */
        wr32(m, a5 + 0x1C4Au, 0u);                 /* 0x0C9A80 */
        left = 0;
    } else {
        wr32(m, a5 + 0x1C4Au, (uint32_t)left);
    }
    {
        uint16_t w = (uint16_t)rd16(m, a5 + 0x1C4Au); /* 0x0C9A84 move.w */
        w = (uint16_t)(0u - w);                    /* 0x0C9A88 neg.w */
        wr16(m, a5 + 0x0A3Cu, w);                  /* 0x0C9A8A */
        d0 = set_word(d0, w);
    }
    r->d[0] = d0;
}

/* 0x0C997E: pin both elevator origins at 0xFB78 once the corridor opens. */
static void h_C997E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a5 + 0x1C02u) >= 4)       /* 0x0C997E cmpi.w #$4 */
        return;
    if ((int16_t)rd16(m, a5 + 0x1BACu) <= 0x0380)  /* 0x0C9986 cmpi.w #$380 */
        return;
    wr16(m, a5 - 0x0774u, 0xFB78u);                /* 0x0C998E */
    wr16(m, a5 + 0x0168u, 0xFB78u);                /* 0x0C9994 */
}

/* 0x0C98CC: past script position 0x900, spawn the 0x1CD one-shot sprite and
 * queue its 6-byte command, then tick the 0x1C6C counter (latching 0x34FA at
 * 0x78) and release 0x9E8 from 0x9A0 on. */
static void h_C98CC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d7 = r->d[7];
    uint32_t a0;

    if ((int16_t)rd16(m, a5 + 0x1BACu) <= 0x0900)  /* 0x0C98CC cmpi.w #$900 */
        return;                                    /* 0x0C98D2 ble */
    if (rd16(m, a5 + 0x1C6Cu) == 0u) {             /* 0x0C98D6 tst.w/bne */
        push_long(m, r, 0x0C98E0u);                /* 0x0C98DC bsr $c76ea */
        h_C76EA(m, r);
        d0 = r->d[0];
        if ((uint16_t)d0 != 0u) {                  /* 0x0C98E0 beq $c98ec */
            a0 = r->a[0];
            wr16(m, a0 + 0x0002u, 0x01CDu);        /* 0x0C98E2 move.w #$1cd,$2(a0) */
            wr16(m, a0, 0xFF88u);                  /* 0x0C98E8 move.w #$ff88,(a0) */
        }
        push_word(m, r, 0x01CDu);                  /* 0x0C98EC */
        push_long(m, r, 0x0C98F6u);                /* 0x0C98F0 jsr $380c.l */
        h_380C(m, r);
        r->a[7] += 2u;                             /* 0x0C98F6 addq.w #$2,a7 */

        a0 = r->a[0];                              /* 0x0C98F8 move.b $1(a0),d7 */
        d7 = set_word(d7, (uint16_t)(int16_t)(int8_t)rd8(m, a0 + 1u));

        push_word(m, r, 0x0000u);                  /* 0x0C98FE */
        push_word(m, r, (uint16_t)d7);             /* 0x0C9902 */
        push_word(m, r, 0x0035u);                  /* 0x0C9904 */
        push_word(m, r, 0x01CDu);                  /* 0x0C9908 */
        push_long(m, r, 0x0C9912u);                /* 0x0C990C jsr $32ca.l */
        h_32CA(m, r);
        r->a[7] += 8u;                             /* 0x0C9912 addq.l #$8,a7 */
        r->d[0] = d0;
        r->d[7] = d7;
    }
    wr16(m, a5 + 0x1C6Cu, (uint16_t)(rd16(m, a5 + 0x1C6Cu) + 1u)); /* 0x0C9914 */
    if (rd16(m, a5 + 0x1C6Cu) == 0x0078u)          /* 0x0C9918 bne */
        wr8(m, a5 + 0x34FAu, 0xFFu);               /* 0x0C9920 st.b $34fa(a5) */
    wr8(m, a5 + 0x0008u, 0xFFu);                   /* 0x0C9924 st.b $8(a5) */
    wr8(m, a5 + 0x08E4u, 0xFFu);                   /* 0x0C9928 st.b $8e4(a5) */
    if ((int16_t)rd16(m, a5 + 0x1BACu) < (int16_t)0x09A0) /* 0x0C992C blt */
        return;
    wr16(m, a5 + 0x09E8u, 0u);                     /* 0x0C9934 clr.w $9e8(a5) */
}

/* 0x0C989A: kill the 0x1C14 record when the script position lands exactly on
 * the two state-specific coordinates. */
static void h_C989A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x1C02u) == 1u)               /* 0x0C989A cmpi.w #$1 */
        if (rd16(m, a5 + 0x1BACu) == 0x0420u)      /* 0x0C98A2 cmpi.w #$420 */
            wr32(m, a5 + 0x1C14u, 0xFFFFFFFFu);    /* 0x0C98AA */
    if (rd16(m, a5 + 0x1C02u) == 4u)               /* 0x0C98B2 cmpi.w #$4 */
        if (rd16(m, a5 + 0x1BACu) == 0x0670u)      /* 0x0C98BA cmpi.w #$670 */
            wr32(m, a5 + 0x1C14u, 0xFFFFFFFFu);    /* 0x0C98C2 */
}

int Ea_0C97FC(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0C9800u);                    /* 0x0C97FC bsr.w $c982a */
    h_C982A(m, r);
    push_long(m, r, 0x0C9804u);                    /* 0x0C9800 bsr.w $c993a */
    h_C993A(m, r);
    push_long(m, r, 0x0C9808u);                    /* 0x0C9804 bsr.w $c999c */
    h_C999C(m, r);
    push_long(m, r, 0x0C980Cu);                    /* 0x0C9808 bsr.w $c9a04 */
    h_C9A04(m, r);
    push_long(m, r, 0x0C9810u);                    /* 0x0C980C bsr.w $c9a9a */
    Ea_0C9A9A(m, r);
    push_long(m, r, 0x0C9814u);                    /* 0x0C9810 bsr.w $c9a24 */
    h_C9A24(m, r);
    push_long(m, r, 0x0C9818u);                    /* 0x0C9814 bsr.w $c9a4a */
    h_C9A4A(m, r);
    push_long(m, r, 0x0C981Cu);                    /* 0x0C9818 bsr.w $c9bfc */
    Ea_0C9BFC(m, r);
    push_long(m, r, 0x0C9820u);                    /* 0x0C981C bsr.w $c997e */
    h_C997E(m, r);
    push_long(m, r, 0x0C9824u);                    /* 0x0C9820 bsr.w $c98cc */
    h_C98CC(m, r);
    push_long(m, r, 0x0C9828u);                    /* 0x0C9824 bsr.w $c989a */
    h_C989A(m, r);

    r->a[7] += 4u;                                 /* 0x0C9828 rts */
    return 0;
}
