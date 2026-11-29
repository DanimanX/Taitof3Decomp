/* ROM 0x0C37F4: pick the object's next animation frame and re-run its draw
 * setup. If the entry flags say "not equal" it stores the sprite attribute
 * pair (0x42 at A0+2, 8 at A0) for the current frame; the 0x0C76EA allocator
 * then hands back a free animation slot and, when it found one, the pair is
 * rewritten with the next frame index 0x0C. 0x0C205A refreshes the view block,
 * 0x0C2416 drives the frame's draw block and sound, 0x0C2706 offers the object
 * to the recycler, and the body tail-jumps into 0x0C24D4 (floor-contact sound)
 * whose rts returns to this routine's caller.
 *
 *   0C37F4  beq.b 0C3800
 *   0C37F6  move.w #$42,$2(a0) ; 0C37FC move.w #$8,(a0)
 *   0C3800  jsr $c76ea.l ; 0C3806 beq.b 0C3812
 *   0C3808  move.w #$42,$2(a0) ; 0C380E move.w #$c,(a0)
 *   0C3812  jsr $c205a.l
 *   0C3818  jsr $c2416.l ; 0C381E jsr $c2706.l ; 0C3824 jmp $c24d4.l
 *
 * The body has no rts of its own: it falls through 0x0C3818 and the final jmp
 * hands the caller's return address to 0x0C24D4. */
#include "ea_auto.h"

/* 0x0C76EA: take the next free slot of the 16-entry word array at A5+0x1B1C,
 * walking from the saved cursor A5+0x1CAC in steps of 4 within 0x3C. On a free
 * slot it saves the cursor, points A0 at the slot, bumps the count at
 * A5+0x1CAE and records the pointer at A5+0x1ADC+4*count; otherwise it gives
 * up after 16 tries. D0/D1/A1 are restored, so the caller sees the entry D0 and
 * this returns the Z flag its `beq` needs (1 = no slot found). */
static int s_0C76EA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t d0s = r->d[0], d1s = r->d[1], a1s = r->a[1];
    uint32_t a0 = a5 + 0x1B1Cu;                    /* 0x0C76F0 lea.l $1b1c(a5),a0 */
    uint32_t d1 = rd16(m, a5 + 0x1CACu);           /* 0x0C76F4 move.w $1cac(a5),d1 */
    unsigned n = 15u;

    push_long(m, r, a1s);                          /* 0x0C76EA movem.l d0-d1/a1,-(a7) */
    push_long(m, r, d1s);
    push_long(m, r, d0s);

    for (;;) {
        d1 = (d1 + 4u) & 0x003Cu;                  /* 0x0C76F8 addq.w #4 ; 0x0C76FA andi.w */
        if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d1) == 0u)
            break;                                 /* 0x0C76FE tst.w / 0x0C7702 beq */
        if (n == 0u)                               /* 0x0C7704 dbra d0 */
            goto fail;
        n--;
    }

    /* 0x0C7710: slot found. */
    wr16(m, a5 + 0x1CACu, (uint16_t)d1);
    a0 += (uint32_t)(int32_t)(int16_t)d1;          /* 0x0C7714 lea.l (a0,d1.w),a0 */
    {
        uint16_t cnt = (uint16_t)(rd16(m, a5 + 0x1CAEu) + 1u); /* 0x0C7718 addq.w #1 */
        uint32_t a1;

        wr16(m, a5 + 0x1CAEu, cnt);
        a1 = a5 + 0x1ADCu;                         /* 0x0C7720 lea.l $1adc(a5),a1 */
        r->a[1] = a1;
        wr32(m, a1 + (uint32_t)((int32_t)(int16_t)cnt * 4), a0); /* 0x0C7724 */
    }
    r->a[0] = a0;
    r->d[0] = d0s;                                 /* 0x0C7728 movem.l (a7)+ */
    r->d[1] = d1s;
    r->a[1] = a1s;
    r->a[7] += 12u;
    r->a[7] += 4u;                                 /* 0x0C772C rts */
    return 0;                                      /* move.l set Z clear */

fail:                                              /* 0x0C7708 */
    r->a[0] = a0;
    r->d[0] = d0s;
    r->d[1] = d1s;
    r->a[1] = a1s;
    r->a[7] += 12u;
    r->d[0] = 0u;                                  /* 0x0C770C moveq #0,d0 */
    r->a[7] += 4u;                                 /* 0x0C770E rts */
    return 1;                                      /* Z set */
}

/* 0x0C205A: clear the A4+0x814 word and fall into the 0x0C2080 view-block
 * refresh (the body verified as Ea_0C2062). */
static void s_0C205A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0, d1;
    uint16_t d2, d3;
    unsigned i;

    wr16(m, a4 + 0x0814u, 0u);                     /* 0x0C205A clr.w $814(a4) */

    /* ---- 0x0C2080: four 16.16 adds of (dX,dY) into the view block ---------- */
    d2 = rd16(m, a4 + 0x00A0u);                    /* 0x0C2080 */
    d3 = rd16(m, a4 + 0x00A4u);                    /* 0x0C2084 */

    for (i = 0; i < 2u; i++) {
        uint32_t src = (i == 0u) ? 0xE6u : 0xEEu;
        uint32_t dst = (i == 0u) ? 0x816u : 0x81Eu;

        d0 = rd32(m, a4 + src);                    /* 0x0C2088 / 0x0C20A8 */
        d1 = rd32(m, a4 + src + 4u);               /* 0x0C208C / 0x0C20AC */
        d0 = (d0 & 0xFFFF0000u) | ((d0 + d2) & 0xFFFFu);   /* 0x0C2090 add.w */
        d1 = (d1 & 0xFFFF0000u) | ((d1 + d3) & 0xFFFFu);   /* 0x0C2092 add.w */
        d0 = (d0 << 16) | (d0 >> 16);                      /* 0x0C2094 swap */
        d1 = (d1 << 16) | (d1 >> 16);                      /* 0x0C2096 swap */
        d0 = (d0 & 0xFFFF0000u) | ((d0 + d2) & 0xFFFFu);   /* 0x0C2098 add.w */
        d1 = (d1 & 0xFFFF0000u) | ((d1 + d3) & 0xFFFFu);   /* 0x0C209A add.w */
        d0 = (d0 << 16) | (d0 >> 16);                      /* 0x0C209C swap */
        d1 = (d1 << 16) | (d1 >> 16);                      /* 0x0C209E swap */
        wr32(m, a4 + dst, d0);                     /* 0x0C20A0 / 0x0C20C0 */
        wr32(m, a4 + dst + 4u, d1);                /* 0x0C20A4 / 0x0C20C4 */
    }

    wr16(m, a4 + 0x0826u, 0u);                     /* 0x0C20C8 clr.w */
    wr32(m, a4 + 0x005Au, 0u);                     /* 0x0C20CC clr.l */
    wr8(m, a4 + 0x0828u, 0u);                      /* 0x0C20D0 clr.b */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[7] += 4u;                                 /* 0x0C20D4 rts */
}

/* 0x0034A0 (not translated yet): play sound `id` (word argument at 4(SP)) with
 * the pitch byte at 7(SP), keyed by the sound record's second/third bytes and
 * the note table at A5-0x6171; the command block is built at A5-0x7E2C and sent
 * through 0x002E8C. D0, D1, A0, A1 and A2 are saved and restored. */
static void s_0034A0(const f3mem_t *m, f3regs_t *r, uint32_t a5)
{
    const uint16_t id = rd16(m, r->a[7] + 4u);       /* 0x0034A4 move.w $18(a7),d0 */
    const uint8_t pitch = rd8(m, r->a[7] + 7u);      /* 0x0034EC move.b $1b(a7) */
    uint32_t d0s = r->d[0], d1s = r->d[1];
    uint32_t a0s = r->a[0], a1s = r->a[1], a2s = r->a[2];
    uint32_t a0, a1;
    uint16_t d1, d0;

    push_movem(m, r, 0x0703u);                     /* 0x0034A0 movem.l d0-d1/a0-a2,-(a7) */
    a0 = rd32(m, a5 - 0x7EB4u);                     /* 0x0034A8 movea.l -$7eb4(a5),a0 */
    a1 = 0x00C00000u;                               /* 0x0034D0 lea.l $c00000,a1 */
    d1 = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);    /* 0x0034D6/0x0034DA */

    a0 = rd32(m, a0 + 4u * (uint32_t)(int32_t)(int16_t)id); /* 0x0034AC */
    a0 += 1u;                                        /* 0x0034B0 adda.w #$1 */
    d0 = (uint16_t)((uint16_t)rd8(m, a0) - 1u);      /* 0x0034B4/0x0034B8 */
    d0 = (uint16_t)(d0 << 3);                        /* 0x0034BC asl.w #3 */
    d0 = (uint16_t)((d0 & 0xFF00u) |
                    (uint8_t)((uint8_t)d0 + rd8(m, a0 + 2u))); /* add.b $2(a0) */
    d0 = (uint16_t)rd8(m, a5 - 0x6171u + (uint32_t)(int32_t)(int16_t)d0); /* 0x0034C2 */
    if (d0 == 0u)                                    /* 0x0034C8 beq 0x0034F8 */
        goto restore;
    if ((uint8_t)d0 != rd8(m, a0 + 5u))              /* 0x0034CA cmp.b $5(a0) */
        goto restore;
    wr16(m, a5 - 0x7E2Cu, 0x058Bu);                  /* 0x0034E0 move.w #$58b,(a2)+ */
    wr8(m, a5 - 0x7E2Au, rd8(m, a0));                /* 0x0034E4 */
    wr8(m, a5 - 0x7E29u, rd8(m, a0 + 2u));           /* 0x0034E6 */
    wr8(m, a5 - 0x7E28u, pitch);                     /* 0x0034EA */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1);
    push_long(m, r, 0x0034F2u);                      /* 0x0034EE bsr.w $2e8c */
    Ea_002E8C(m, r);
    d1 = (uint16_t)(r->d[1] + r->d[1]);              /* 0x0034F2 add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1);                       /* 0x0034F4 */

restore:                                             /* 0x0034F8 movem.l (a7)+ */
    r->d[0] = d0s;
    r->d[1] = d1s;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[2] = a2s;
    r->a[7] += 24u;                                  /* 20 saved + the rts pop */
}

/* 0x0C2416: drive the object's current animation frame. Refreshes the HUD
 * strip (0x0C25A6), ticks the A4+0x70 pose timer, and for a live object whose
 * anim record has the 0x20 flag word's bit 9 set picks the frame row out of the
 * record's +0x2A table, samples the floor tile under it (0x0BDE8C), plays the
 * contact sound (0x002F3A) and, when the record's +0x30 word is negative, the
 * pitched follow-up (0x0034A0). Ends by mirroring A4+0x80 into A4+0x830. */
static int s_0C2416(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t a1, d0, d1;

    push_long(m, r, 0x000C241Au);                  /* 0x0C2416 bsr.w $c25a6 */
    Ea_0C25A6(m, r);

    wr16(m, a4 + 0x0846u, 0u);                     /* 0x0C241A clr.w */
    if ((int16_t)rd16(m, a4 + 0x0070u) >= 0)       /* 0x0C241E tst.w / 0x0C2422 bmi */
        wr16(m, a4 + 0x0070u, (uint16_t)(rd16(m, a4 + 0x0070u) - 1u)); /* 0x0C2424 */

    if (rd16(m, a4 + 0x0080u) == 0u)               /* 0x0C2428 tst.w / beq.w */
        goto tail;
    /* 0x0C2430 bftst ([$9c,a4],$20){9:1}: bit 9 from the MSB of the record */
    if ((rd8(m, rd32(m, a4 + 0x009Cu) + 0x0020u + 1u) & 0x40u) == 0u)
        goto tail;                                 /* 0x0C243A beq.w */

    a1 = rd32(m, a4 + 0x009Cu);                    /* record pointer */
    if ((int16_t)rd16(m, a1 + 0x002Eu) < 0) {      /* 0x0C243E tst.w / 0x0C2446 bpl */
        if ((int16_t)rd16(m, a4 + 0x0070u) < 0)    /* 0x0C2448 tst.w / 0x0C244C bmi.w */
            goto tail;
        wr16(m, a4 + 0x082Cu, rd16(m, a4 + 0x00BAu)); /* 0x0C2450 */
        wr16(m, a4 + 0x082Eu, rd16(m, a4 + 0x00BEu)); /* 0x0C2456 */
        wr16(m, a4 + 0x0070u, 0xFFFFu);            /* 0x0C245C */
    }

    a1 = a1 + 0x002Au;                             /* 0x0C2462 movea.l ([$9c,a4],$2a),a1 */
    d1 = rd16(m, a1);                              /* 0x0C246A move.w (a1)+,d1 */
    a1 += 2u;
    if ((uint16_t)d1 != 0u) {                      /* 0x0C246C beq.b 0x0C2484 */
        d0 = rd16(m, a5 - 0x785Eu);                /* 0x0C246E */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)((((uint16_t)d0 << 8) | ((uint16_t)d0 >> 8))); /* 0x0C2472 rol.w #8 */
        d0 = ((uint16_t)d0) * ((uint16_t)d1);      /* 0x0C2474 mulu.w d1,d0 */
        d0 = (d0 << 16) | (d0 >> 16);              /* 0x0C2476 swap d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 << 3); /* 0x0C2478 lsl.w #3 */
        /* 0x0C247A tst.l (a1,d0.w) ; 0x0C247E ble.w */
        if ((int32_t)rd32(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0) <= 0)
            goto tail;
        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x0C2482 adda.w d0,a1 */
    }

    d0 = rd16(m, a4 + 0x0004u);                    /* 0x0C2484 move.w $4(a4),d0 */
    a1 = rd32(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x0C2488 */

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x082Eu)); /* 0x0C248C */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x082Cu)); /* 0x0C2490 */
    push_long(m, r, 0x000C249Au);                  /* 0x0C2494 jsr $bde8c.l */
    (void)Ea_0BDE8C(m, r);

    r->d[3] = set_word(r->d[3], rd16(m, a1 + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2))); /* 0x0C249A */
    r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x082Cu)); /* 0x0C249E */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - rd16(m, a5 + 0x1BC8u))); /* 0x0C24A2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - 0x00A0u)); /* 0x0C24A6 */
    r->d[2] = set_word(r->d[2], (uint16_t)((int16_t)(uint16_t)r->d[2] >> 1)); /* 0x0C24AA */

    push_word(m, r, (uint16_t)r->d[3]);            /* 0x0C24AC move.w d3,-(a7) */
    push_long(m, r, 0x000C24B4u);                  /* 0x0C24AE jsr $2f3a.l */
    if (Ea_002F3A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                 /* 0x0C24B4 addq.l #2,a7 */

    if ((int16_t)rd16(m, rd32(m, a4 + 0x009Cu) + 0x0030u) < 0) { /* 0x0C24B6 tst.w */
        push_word(m, r, (uint16_t)r->d[2]);        /* 0x0C24C0 move.w d2,-(a7) */
        push_word(m, r, (uint16_t)r->d[3]);        /* 0x0C24C2 move.w d3,-(a7) */
        push_long(m, r, 0x000C24CAu);              /* 0x0C24C4 jsr $34a0.l */
        s_0034A0(m, r, a5);
        r->a[7] += 4u;                             /* 0x0C24CA addq.l #4,a7 */
    }

tail:                                              /* 0x0C24CC */
    wr16(m, a4 + 0x0830u, rd16(m, a4 + 0x0080u));
    r->a[7] += 4u;                                 /* 0x0C24D2 rts */
    return 0;
}

/* 0x0C2706: offer the object to the recycler. The owner block at *(A4+0x72)
 * carries a flag long at +0xC; when its 0x1000 bit is set the object is handed
 * to 0x14FD52 (argument A4), with D1-D3/A0/A1/A4 preserved. */
static void s_0C2706(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, rd32(m, a4 + 0x0072u));  /* 0x0C2706 movea.l ([$72,a4]),a0 */
    uint32_t d0 = rd32(m, a0 + 0x000Cu);           /* 0x0C270C move.l $c(a0),d0 */

    r->a[0] = a0;
    r->d[0] = d0;
    if ((d0 & 0x1000u) == 0u) {                    /* 0x0C2710 andi.l / 0x0C2716 beq */
        r->a[7] += 4u;                             /* 0x0C272A rts */
        return;
    }

    push_movem(m, r, 0x130Eu);                     /* 0x0C2718 movem.l d1-d3/a0-a1/a4 */
    push_long(m, r, a4);                           /* 0x0C271C move.l a4,-(a7) */
    push_long(m, r, 0x000C2724u);                  /* 0x0C271E jsr $14fd52.l */
    (void)Ea_14FD52(m, r);
    r->a[7] += 4u;                                 /* 0x0C2724 addq.w #4,a7 */

    r->d[1] = rd32(m, r->a[7] + 0u);               /* 0x0C2726 movem.l (a7)+ */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->d[3] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[4] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[7] += 4u;                                 /* 0x0C272A rts */
}

int Ea_0C37F4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0];

    /* 0x0C37F4 beq.b 0x0C3800: Z comes from the caller (r->sr bit 2). */
    if ((r->sr & 0x0004u) == 0u) {
        wr16(m, a0 + 0x0002u, 0x0042u);            /* 0x0C37F6 */
        wr16(m, a0 + 0x0000u, 0x0008u);            /* 0x0C37FC */
    }

    push_long(m, r, 0x000C3806u);                  /* 0x0C3800 jsr $c76ea.l */
    if (s_0C76EA(m, r) == 0) {                     /* 0x0C3806 beq.b */
        const uint32_t a0b = r->a[0];

        wr16(m, a0b + 0x0002u, 0x0042u);           /* 0x0C3808 */
        wr16(m, a0b + 0x0000u, 0x000Cu);           /* 0x0C380E */
    }

    push_long(m, r, 0x000C3818u);                  /* 0x0C3812 jsr $c205a.l */
    s_0C205A(m, r);

    push_long(m, r, 0x000C381Eu);                  /* 0x0C3818 jsr $c2416.l */
    if (s_0C2416(m, r) < 0)
        return -1;

    push_long(m, r, 0x000C3824u);                  /* 0x0C381E jsr $c2706.l */
    s_0C2706(m, r);

    /* 0x0C3824 jmp $c24d4.l: tail call, its rts pops the caller's PC. */
    return Ea_0C24D4(m, r);
}
