/* ROM 0x0CB874: one frame of the cinema/scene script driver.  Calls 0x0CBAD0,
 * 0x0CBA74, 0x0CC95C, 0x0CD0BC and 0x0CBA0E (already translated), then the
 * three stage helpers below (0x0CB892, 0x0CBA74 is called here, 0x0CBBA6)
 * which arm script timers, spawn effect slots and append sprite records.
 *
 *   0CB874  bsr.w $cbad0 ; bsr.w $cba74 ; bsr.w $cc95c ; bsr.w $cd0bc
 *   0CB884  bsr.w $cba0e ; bsr.w $cb892 ; bsr.w $cbba6 ; rts
 */
#include "ea_auto.h"

/* 0x0C76EA: find a free 2-byte slot in the A5+0x1B1C table, probing at most 16
 * entries from the cursor A5+0x1CAC in steps of 4 masked to the 0x40-byte
 * table.  On a hit the cursor is stored back, the slot address goes into
 * A5+0x1ADC[counter] (counter A5+0x1CAE incremented) and A0 = the slot.  The Z
 * flag is set only on the failure path (D0 = 0); on success Z reflects the new
 * counter, which is non-zero.  D0/D1/A1 are saved and restored. */
static int s_c76ea(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x1B1Cu;                        /* 0x0C76F0 lea.l $1b1c(a5),a0 */
    uint32_t d0 = 0x0000000Fu;                         /* 0x0C76EE moveq #$f,d0 */
    uint16_t d1 = rd16(m, a5 + 0x1CACu);               /* 0x0C76F4 */
    uint16_t cnt;

    for (;;) {
        d1 = (uint16_t)((uint16_t)(d1 + 4u) & 0x003Cu); /* 0x0C76F8/0x0C76FA */
        if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1) == 0u) /* 0x0C76FE tst.w */
            break;
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 1u); /* 0x0C7704 dbra */
        if ((uint16_t)d0 == 0xFFFFu) {
            r->d[0] = 0u;                              /* 0x0C770C moveq #$0,d0 */
            r->a[7] += 4u;                             /* 0x0C770E rts */
            return 1;                                  /* Z set */
        }
    }

    wr16(m, a5 + 0x1CACu, d1);                         /* 0x0C7710 */
    a0 += (uint32_t)(int32_t)(int16_t)d1;              /* 0x0C7714 lea.l (a0,d1.w),a0 */
    cnt = (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u);      /* 0x0C7718 addq.w #1 */
    wr16(m, a5 + 0x1CAEu, cnt);
    wr32(m, a5 + 0x1ADCu + (uint32_t)(int32_t)(int16_t)cnt * 4, a0); /* 0x0C7724 */
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x0C772C rts */
    return cnt == 0u;                                  /* Z from 0x0C771C move.w */
}

/* 0x00380C: map the 1-based word pushed at 4(SP) to the object pointer at
 * 0x7BC0[index-1] (count word at 0x8334), returned in A0 plus 1; A0 = 0 when
 * the index is out of range.  D0 is saved across the call. */
static void s_380c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t idx;

    r->a[7] = sp - 4u;                                 /* 0x00380C move.l d0,-(a7) */
    wr32(m, r->a[7], r->d[0]);
    idx = (uint16_t)(rd16(m, sp + 4u) - 1u);           /* 0x003814/0x003818 */
    if (idx < rd16(m, 0x008334u)) {                    /* 0x00381A cmp.w ; bcc */
        r->a[0] = rd32(m, 0x00007BC0u + (uint32_t)(int32_t)(int16_t)idx * 4) + 1u;
    } else {                                           /* 0x003822 movea.l ; addq.w #1,a0 */
        r->a[0] = 0u;                                  /* 0x00382A movea.l #$0,a0 */
    }
    r->d[0] = rd32(m, r->a[7]);                        /* 0x003830 move.l (a7)+,d0 */
    r->a[7] += 8u;                                     /* 4 for the save + 4 for the rts */
}

/* 0x0CFB66: append one 18-byte sprite record using the caller's A2 (count
 * word, decremented), D3 (list index), D0/D1/D2 (three payload words) and A0
 * (handler long).  The record is linked into A5+0x1D00[D3] and that slot is
 * updated to point at it. */
static void s_cfb66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2 = r->a[2];
    uint32_t d3;

    if (rd16(m, a2) == 0u) {                           /* 0x0CFB66 tst.w (a2) ; beq */
        r->a[7] += 4u;
        return;
    }
    wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));         /* 0x0CFB6A subq.w #1,(a2) */
    a2 = a5 + 0x1D00u + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[3] * 4); /* 0x0CFB6C */
    d3 = a2;                                           /* 0x0CFB74 move.l a2,d3 */
    a2 = rd32(m, a2);                                  /* 0x0CFB76 movea.l (a2),a2 */
    a2 -= 2u; wr16(m, a2, 0u);                         /* 0x0CFB78 clr.w -(a2) */
    a2 -= 2u; wr16(m, a2, 0u);                         /* 0x0CFB7C clr.w -(a2) */
    a2 -= 2u; wr16(m, a2, (uint16_t)r->d[2]);          /* 0x0CFB80 move.w d2,-(a2) */
    a2 -= 2u; wr16(m, a2, (uint16_t)r->d[1]);          /* 0x0CFB82 move.w d1,-(a2) */
    a2 -= 2u; wr16(m, a2, (uint16_t)r->d[0]);          /* 0x0CFB84 move.w d0,-(a2) */
    a2 -= 2u; wr16(m, a2, 0u);                         /* 0x0CFB86 clr.w -(a2) */
    a2 -= 2u; wr16(m, a2, 0u);                         /* 0x0CFB8A clr.w -(a2) */
    a2 -= 4u; wr32(m, a2, r->a[0]);                    /* 0x0CFB8E move.l a0,-(a2) */
    wr32(m, d3, a2);                                   /* 0x0CFB90 move.l a2,(d3.l) */
    r->d[3] = d3;
    r->a[2] = a2;
    r->a[7] += 4u;                                     /* 0x0CFB94 rts */
}

/* 0x0CBBF8: once A5+0x1C4B is set and A5+0x1C42 holds no pending handler,
 * arm one of the two follow-up scripts 0x0CBC30 / 0x0CBD6C depending on the
 * A5+0x1C32 byte, gated by the low two bits of the A5-0x6108 timer and the
 * A5+0x1C4C word > 0x101. */
static void s_cbbf8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C4Bu) == 0u) {                  /* 0x0CBBF8 tst.b ; beq */
        r->a[7] += 4u;
        return;
    }
    if (rd32(m, a5 + 0x1C42u) != 0u) {                 /* 0x0CBBFE tst.l ; bne */
        r->a[7] += 4u;
        return;
    }
    if ((uint16_t)(rd32(m, a5 - 0x6108u) & 3u) == 0u) { /* 0x0CBC04 andi.w #$3 ; beq */
        r->a[7] += 4u;
        return;
    }
    if (rd8(m, a5 + 0x1C32u) == 0u) {                  /* 0x0CBC0E tst.b ; bne */
        wr32(m, a5 + 0x1C42u, 0x000CBC30u);            /* 0x0CBC14 */
    } else if ((int16_t)rd16(m, a5 + 0x1C4Cu) > 0x101) { /* 0x0CBC1E cmpi.w ; ble */
        wr32(m, a5 + 0x1C42u, 0x000CBD6Cu);            /* 0x0CBC26 */
    }
    r->a[7] += 4u;                                     /* 0x0CBC2E rts */
}

/* 0x0CB892: three one-shot stage triggers, each latched by a bit of the
 * A5+0x1C84 byte and gated on the A5+0x1BAC / A5+0x1C02 timers.  Bit 6 spawns
 * the 0x1D8 / 0x1C1 (A5+0x1C38 selects) effect at Y = 0xFF6A; bit 5 arms four
 * 0xA0-wide slots at Y 0x78/0xD2/0x168/0x1C2 and queues sound 0x1D9; bit 4
 * queues 0x1D8/0x1DA sounds once the A5+0x1BAC timer passes 0xCD8. */
static void s_cb892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d7;

    if ((rd8(m, a5 + 0x1C84u) & 0x40u) == 0u) {        /* 0x0CB892 btst.b #6 ; bne */
        if ((int16_t)rd16(m, a5 + 0x1BACu) > 0x898) {  /* 0x0CB89C cmpi.w ; ble */
            uint8_t f = (uint8_t)(rd8(m, a5 + 0x1C84u) | 0x40u);
            wr8(m, a5 + 0x1C84u, f);                   /* 0x0CB8A4 bset.b #6 */
            if (rd16(m, a5 + 0x1C38u) == 0u) {         /* 0x0CB8AA tst.w ; bne */
                if (!s_c76ea(m, r)) {                  /* 0x0CB8B0 bsr / beq */
                    wr16(m, r->a[0] + 2u, 0x01D8u);    /* 0x0CB8B6 */
                    wr16(m, r->a[0], 0xFF6Au);         /* 0x0CB8BC */
                }
                push_word(m, r, 0x01D8u);              /* 0x0CB8C0 */
                push_long(m, r, 0x0CB8CAu);            /* 0x0CB8C4 jsr $380c.l */
                s_380c(m, r);
                r->a[7] += 2u;                         /* 0x0CB8CA addq.w #2,a7 */
                d7 = (r->d[7] & 0xFFFF0000u) |         /* 0x0CB8CC move.b $1(a0),d7 */
                     (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u);
                r->d[7] = d7;                          /* 0x0CB8D0 ext.w d7 */
                push_word(m, r, 0u);                   /* 0x0CB8D2 */
                push_word(m, r, (uint16_t)d7);         /* 0x0CB8D6 */
                push_word(m, r, 0x0035u);              /* 0x0CB8D8 */
                push_word(m, r, 0x01D8u);              /* 0x0CB8DC */
                push_long(m, r, 0x0CB8E6u);            /* 0x0CB8E0 jsr $32ca.l */
                Ea_0032CA(m, r);
                r->a[7] += 8u;                         /* 0x0CB8E6 addq.l #8,a7 */
            } else {
                if (!s_c76ea(m, r)) {                  /* 0x0CB8EA bsr / beq */
                    wr16(m, r->a[0] + 2u, 0x01C1u);    /* 0x0CB8F0 */
                    wr16(m, r->a[0], 0xFF6Au);         /* 0x0CB8F6 */
                }
                push_word(m, r, 0x01C1u);              /* 0x0CB8FA */
                push_long(m, r, 0x0CB904u);            /* 0x0CB8FE jsr $380c.l */
                s_380c(m, r);
                r->a[7] += 2u;                         /* 0x0CB904 addq.w #2,a7 */
                d7 = (r->d[7] & 0xFFFF0000u) |         /* 0x0CB906 move.b $1(a0),d7 */
                     (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u);
                r->d[7] = d7;                          /* 0x0CB90A ext.w d7 */
                push_word(m, r, 0u);                   /* 0x0CB90C */
                push_word(m, r, (uint16_t)d7);         /* 0x0CB910 */
                push_word(m, r, 0x0035u);              /* 0x0CB912 */
                push_word(m, r, 0x01C1u);              /* 0x0CB916 */
                push_long(m, r, 0x0CB920u);            /* 0x0CB91A jsr $32ca.l */
                Ea_0032CA(m, r);
                r->a[7] += 8u;                         /* 0x0CB920 addq.l #8,a7 */
            }
        }
    }

    if ((rd8(m, a5 + 0x1C84u) & 0x20u) == 0u) {        /* 0x0CB922 btst.b #5 ; bne */
        if ((int16_t)rd16(m, a5 + 0x1C02u) >= 5) {     /* 0x0CB92C cmpi.w ; blt */
            uint8_t f = (uint8_t)(rd8(m, a5 + 0x1C84u) | 0x20u);
            wr8(m, a5 + 0x1C84u, f);                   /* 0x0CB934 bset.b #5 */

            if (!s_c76ea(m, r)) {                      /* 0x0CB93A */
                wr16(m, r->a[0] + 2u, 0x00A0u);        /* 0x0CB940 */
                wr16(m, r->a[0], 0x0078u);             /* 0x0CB946 */
            }
            if (!s_c76ea(m, r)) {                      /* 0x0CB94A */
                wr16(m, r->a[0] + 2u, 0x00A0u);        /* 0x0CB950 */
                wr16(m, r->a[0], 0x00D2u);             /* 0x0CB956 */
            }
            if (!s_c76ea(m, r)) {                      /* 0x0CB95A */
                wr16(m, r->a[0] + 2u, 0x00A0u);        /* 0x0CB960 */
                wr16(m, r->a[0], 0x0168u);             /* 0x0CB966 */
            }
            if (!s_c76ea(m, r)) {                      /* 0x0CB96A */
                wr16(m, r->a[0] + 2u, 0x00A0u);        /* 0x0CB970 */
                wr16(m, r->a[0], 0x01C2u);             /* 0x0CB976 */
            }

            if (rd8(m, a5 + 0x1C4Bu) == 0u) {          /* 0x0CB97A tst.b ; bne */
                push_word(m, r, 0x01D9u);              /* 0x0CB980 */
                push_long(m, r, 0x0CB98Au);            /* 0x0CB984 jsr $380c.l */
                s_380c(m, r);
                r->a[7] += 2u;                         /* 0x0CB98A addq.w #2,a7 */
                d7 = (r->d[7] & 0xFFFF0000u) |         /* 0x0CB98C move.b $1(a0),d7 */
                     (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u);
                r->d[7] = d7;                          /* 0x0CB990 ext.w d7 */
                push_word(m, r, (uint16_t)d7);         /* 0x0CB992 */
                push_word(m, r, 0x01D9u);              /* 0x0CB994 */
                push_long(m, r, 0x0CB99Eu);            /* 0x0CB998 jsr $342e.l */
                Ea_00342E(m, r);
                r->a[7] += 4u;                         /* 0x0CB99E addq.l #4,a7 */
                push_word(m, r, 0x01D9u);              /* 0x0CB9A0 */
                push_long(m, r, 0x0CB9AAu);            /* 0x0CB9A4 jsr $2f3a.l */
                Ea_002F3A(m, r);
                r->a[7] += 2u;                         /* 0x0CB9AA addq.l #2,a7 */
                wr16(m, a5 + 0x1C86u, 0x01D9u);        /* 0x0CB9AC */
            }
        }
    }

    if ((rd8(m, a5 + 0x1C84u) & 0x10u) == 0u) {        /* 0x0CB9B2 btst.b #4 ; bne */
        if ((int16_t)rd16(m, a5 + 0x1BACu) >= 0x0CD8) { /* 0x0CB9BA cmpi.w ; blt */
            uint8_t f = (uint8_t)(rd8(m, a5 + 0x1C84u) | 0x10u);
            wr8(m, a5 + 0x1C84u, f);                   /* 0x0CB9C2 bset.b #4 */
            push_word(m, r, 0x01D9u);                  /* 0x0CB9C8 */
            push_long(m, r, 0x0CB9D2u);                /* 0x0CB9CC jsr $3136.l */
            Ea_003136(m, r);
            r->a[7] += 2u;                             /* 0x0CB9D2 addq.l #2,a7 */

            if (rd8(m, a5 + 0x1C4Bu) == 0u) {          /* 0x0CB9D4 tst.b ; bne */
                push_word(m, r, 0x01DAu);              /* 0x0CB9DA */
                push_long(m, r, 0x0CB9E4u);            /* 0x0CB9DE jsr $380c.l */
                s_380c(m, r);
                r->a[7] += 2u;                         /* 0x0CB9E4 addq.w #2,a7 */
                d7 = (r->d[7] & 0xFFFF0000u) |         /* 0x0CB9E6 move.b $1(a0),d7 */
                     (uint32_t)(uint16_t)(int16_t)(int8_t)rd8(m, r->a[0] + 1u);
                r->d[7] = d7;                          /* 0x0CB9EA ext.w d7 */
                push_word(m, r, (uint16_t)d7);         /* 0x0CB9EC */
                push_word(m, r, 0x01DAu);              /* 0x0CB9EE */
                push_long(m, r, 0x0CB9F8u);            /* 0x0CB9F2 jsr $342e.l */
                Ea_00342E(m, r);
                r->a[7] += 4u;                         /* 0x0CB9F8 addq.l #4,a7 */
                push_word(m, r, 0x01DAu);              /* 0x0CB9FA */
                push_long(m, r, 0x0CBA04u);            /* 0x0CB9FE jsr $2f3a.l */
                Ea_002F3A(m, r);
                r->a[7] += 2u;                         /* 0x0CBA04 addq.l #2,a7 */
                wr16(m, a5 + 0x1C86u, 0x01DAu);        /* 0x0CBA06 */
            }
        }
    }
    r->a[7] += 4u;                                     /* 0x0CBA0C rts */
}

/* 0x0CBA74: once A5+0x1C61 is still clear and the A5+0x1BAC timer reaches
 * 0x5E8, latch it and install the grid map (four row pointers, origin and
 * dimensions, the byte map, and the handler 0x0CD138). */
static void s_cba74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C61u) != 0u) {                  /* 0x0CBA74 tst.b ; bne */
        r->a[7] += 4u;
        return;
    }
    if ((int16_t)rd16(m, a5 + 0x1BACu) < 0x5E8) {      /* 0x0CBA7A cmpi.w ; blt */
        r->a[7] += 4u;
        return;
    }
    wr8(m, a5 + 0x1C61u, 0xFFu);                       /* 0x0CBA82 st.b $1c61(a5) */
    wr32(m, a5 + 0x0984u, 0x001279D4u);                /* 0x0CBA86 */
    wr32(m, a5 + 0x0988u, 0x00127BD6u);                /* 0x0CBA8E */
    wr32(m, a5 + 0x098Cu, 0x00127DDAu);                /* 0x0CBA96 */
    wr32(m, a5 + 0x0990u, 0x00128178u);                /* 0x0CBA9E */
    wr16(m, a5 + 0x0998u, 0x0000u);                    /* 0x0CBAA6 */
    wr16(m, a5 + 0x099Au, 0x0380u);                    /* 0x0CBAAC */
    wr16(m, a5 + 0x099Cu, 0x00D8u);                    /* 0x0CBAB2 */
    wr16(m, a5 + 0x099Eu, 0x01A8u);                    /* 0x0CBAB8 */
    wr32(m, a5 + 0x0994u, 0x001295D8u);                /* 0x0CBABE */
    wr32(m, a5 + 0x1C7Eu, 0x000CD138u);                /* 0x0CBAC6 */
    r->a[7] += 4u;                                     /* 0x0CBACE rts */
}

/* 0x0CBBA6: while A5+0x1C4A is set, arm the A5-0x60FA handler at 0x1C20, tick
 * the A5+0x1C5C/A5+0x1C5A frame counters every fourth A5-0x6108 step and run
 * the nine per-frame emitters (0x0CFB66 with the caller's A2/D3, then the
 * translated 0x0CBFA0..0x0CC740 chain and 0x0CBBF8). */
static void s_cbba6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x1C4Au) == 0u) {                  /* 0x0CBBA6 tst.b ; beq */
        r->a[7] += 4u;
        return;
    }
    wr8(m, a5 - 0x60FAu, 0xFFu);                       /* 0x0CBBAC st.b -$60fa(a5) */
    wr32(m, a5 - 0x60F8u, 0x00001C20u);                /* 0x0CBBB0 */

    if ((uint16_t)(rd32(m, a5 - 0x6108u) & 3u) != 0u) { /* 0x0CBBB8 andi.w #$3 ; beq */
        uint16_t v = (uint16_t)(rd16(m, a5 + 0x1C5Cu) - 1u);
        wr16(m, a5 + 0x1C5Cu, v);                      /* 0x0CBBC2 subq.w #1 */
        if ((int16_t)v < 0) {                          /* 0x0CBBC6 bpl */
            wr16(m, a5 + 0x1C5Au, (uint16_t)(rd16(m, a5 + 0x1C5Au) - 1u)); /* 0x0CBBC8 */
            wr16(m, a5 + 0x1C5Cu, 0x003Bu);            /* 0x0CBBCC */
        }
    }

    push_long(m, r, 0x0CBBD6u);                        /* 0x0CBBD2 bsr.w $cfb66 */
    s_cfb66(m, r);
    push_long(m, r, 0x0CBBDAu);                        /* 0x0CBBD6 bsr.w $cbfa0 */
    Ea_0CBFA0(m, r);
    push_long(m, r, 0x0CBBDEu);                        /* 0x0CBBDA bsr.w $cc17c */
    Ea_0CC17C(m, r);
    push_long(m, r, 0x0CBBE2u);                        /* 0x0CBBDE bsr.w $cc1ba */
    Ea_0CC1BA(m, r);
    push_long(m, r, 0x0CBBE6u);                        /* 0x0CBBE2 bsr.w $cc3b4 */
    Ea_0CC3B4(m, r);
    push_long(m, r, 0x0CBBEAu);                        /* 0x0CBBE6 bsr.w $cc4e4 */
    Ea_0CC4E4(m, r);
    push_long(m, r, 0x0CBBEEu);                        /* 0x0CBBEA bsr.w $cc684 */
    Ea_0CC684(m, r);
    push_long(m, r, 0x0CBBF2u);                        /* 0x0CBBEE bsr.w $cc740 */
    Ea_0CC740(m, r);
    push_long(m, r, 0x0CBBF6u);                        /* 0x0CBBF2 bsr.w $cbbf8 */
    s_cbbf8(m, r);
    r->a[7] += 4u;                                     /* 0x0CBBF6 rts */
}

int Ea_0CB874(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0CB878u);                        /* 0x0CB874 bsr.w $cbad0 */
    Ea_0CBAD0(m, r);
    push_long(m, r, 0x0CB87Cu);                        /* 0x0CB878 bsr.w $cba74 */
    s_cba74(m, r);
    push_long(m, r, 0x0CB880u);                        /* 0x0CB87C bsr.w $cc95c */
    Ea_0CC95C(m, r);
    push_long(m, r, 0x0CB884u);                        /* 0x0CB880 bsr.w $cd0bc */
    Ea_0CD0BC(m, r);
    push_long(m, r, 0x0CB888u);                        /* 0x0CB884 bsr.w $cba0e */
    Ea_0CBA0E(m, r);
    push_long(m, r, 0x0CB88Cu);                        /* 0x0CB888 bsr.w $cb892 */
    s_cb892(m, r);
    push_long(m, r, 0x0CB890u);                        /* 0x0CB88C bsr.w $cbba6 */
    s_cbba6(m, r);
    r->a[7] += 4u;                                     /* 0x0CB890 rts */
    return 0;
}
