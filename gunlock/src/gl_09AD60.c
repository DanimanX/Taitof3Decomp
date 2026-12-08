/* ROM 0x09AD60: per-frame update of a falling/rolling object: optionally
 * test the object box against the shot lists (0x03A936 + 0x00B7D2), charge
 * the collision layer, refresh A4+0x0C from the scroll origin, pick the
 * sprite id and queue the sprite with 0x02AA14; tail-calls 0x03058A.
 * The sub-0x70-height branch 0x09ADF0 fires sound 0x27 and switches the
 * state to 0x09AE1E. */
#include "gl_auto.h"

/* 0x03A936: movem.w $24(a4),d0-d1, then fall into 0x03A93C: pick the nearer
 * bullet-list entry for the object box and return its base pointer in A1. */
static void sub_03A936(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint8_t d4;
    uint16_t d1w, d4w;

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x03A936 movem.w $24(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);

    d4 = rd8(m, a5 - 0x34EEu);                     /* 0x03A93C move.b -$34ee(a5),d4 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | d4;
    if (d4 == 0u)                                  /* 0x03A940 beq.b $3a976 */
        goto list_a;
    if ((d4 & 0x02u) == 0u)                        /* 0x03A942 btst.b #$1,d4 ; beq */
        goto list_a;
    if ((d4 & 0x01u) == 0u)                        /* 0x03A948 btst.b #$0,d4 ; beq */
        goto list_b;

    /* 0x03A94E movem.w d0-d1,-(a7) */
    r->a[7] -= 4u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);

    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x34C8u); /* 0x03A952 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x34C6u);

    push_long(m, r, 0x03A95Eu);                    /* 0x03A958 jsr $B7D2 */
    Gl_00B7D2(m, r);

    d4w = (uint16_t)r->d[1];                       /* 0x03A95E move.w d1,d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x03A960 movem.w (a7)+ */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;

    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x33C8u); /* 0x03A964 */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x33C6u);

    push_long(m, r, 0x03A970u);                    /* 0x03A96A jsr $B7D2 */
    Gl_00B7D2(m, r);

    d1w = (uint16_t)r->d[1];                       /* 0x03A970 cmp.w d4,d1 ; bls.b $3a97c */
    if (d1w > (uint16_t)r->d[4])
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[4]; /* 0x03A974 move.w d4,d1 */

list_a:
    r->a[1] = a5 - 0x34ECu;                        /* 0x03A976 lea.l -$34ec(a5),a1 */
    r->a[7] += 4u;                                 /* 0x03A97A rts */
    return;

list_b:
    r->a[1] = a5 - 0x33ECu;                        /* 0x03A97C lea.l -$33ec(a5),a1 */
    r->a[7] += 4u;                                 /* 0x03A980 rts */
}

/* 0x0B562A: sound-request gate; returns 0 when the request must be dropped
 * (muted/disabled) and -1 when the real sound queue path (0x0B563E, not
 * translated) would run. No capture reaches that path. */
static int sub_0B562A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((int8_t)rd8(m, a5 - 0x5D1Cu) < 0)          /* 0x0B562A tst.b -$5d1c(a5) ; bmi */
        return -1;
    if (rd8(m, a5 - 0x5D50u) == 0u) {              /* 0x0B5630 beq.b $b563c */
        r->a[7] += 4u;
        return 0;
    }
    if (rd8(m, a5 - 0x5CF7u) == 0u) {              /* 0x0B5636 bne.b $b563e */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0B563E: real sound queue path, not translated */
    return -1;
}

int Gl_09AD60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    if ((int16_t)rd16(m, a4 + 0x26u) < (int16_t)0x0070) { /* 0x09AD60 cmpi.w #$70,$26(a4) ; bge */
        push_long(m, r, 0x09AD6Eu);                /* 0x09AD68 jsr $3A936 */
        sub_03A936(m, r);

        r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x24u); /* 0x09AD6E movem.w $24(a4) */
        r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x26u);
        r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1] + 0x24u); /* 0x09AD74 */
        r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[1] + 0x26u);

        push_long(m, r, 0x09AD80u);                /* 0x09AD7A jsr $B7D2 */
        Gl_00B7D2(m, r);

        if ((uint16_t)r->d[1] < 0x00B0u)           /* 0x09AD80 cmpi.w #$b0,d1 ; bcs.w */
            goto low_box;
    }

    push_long(m, r, 0x09AD8Eu);                    /* 0x09AD88 jsr $30798 */
    Gl_030798(m, r);

    if ((r->d[1] & 0xFFFFu) != 0u) {               /* 0x09AD8E beq.b $9ada8 */
        w = (uint16_t)(rd16(m, a4 + 0x36u) - (uint16_t)r->d[1]);
        wr16(m, a4 + 0x36u, w);                    /* 0x09AD90 sub.w d1,$36(a4) */
        if ((w & 0x8000u) != 0u)                   /* 0x09AD94 bmi.w $9afc2 */
            return -1;
        if (rd8(m, a4 + 0x3Au) != 0u)              /* 0x09AD98 tst.b $3a(a4) ; bne */
            goto keep_id;
        wr8(m, a4 + 0x3Au, 0xFFu);                 /* 0x09AD9E st.b $3a(a4) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0002u; /* 0x09ADA2 move.w #$2,d3 */
        goto queued;
    }

keep_id:
    wr8(m, a4 + 0x3Au, 0u);                        /* 0x09ADA8 sf.b $3a(a4) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, a4 + 0x46u); /* 0x09ADAC */

queued:
    r->d[0] = rd32(m, a4 + 0x14u) - rd32(m, a5 - 0x2964u); /* 0x09ADB0/0x09ADB4 */
    wr32(m, a4 + 0x0Cu, r->d[0]);                  /* 0x09ADB8 move.l d0,$c(a4) */

    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x48u); /* 0x09ADBC movem.w $48(a4) */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x4Au);
    r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u);  /* 0x09ADC2 move.w $44(a4),d4 */
    r->d[5] = 0u;                                  /* 0x09ADC6 moveq #$0,d5 */
    r->a[0] = 0x000C483Au;                         /* 0x09ADC8 lea.l $c483a.l,a0 */

    push_long(m, r, 0x09ADD4u);                    /* 0x09ADCE jsr $2AA14 */
    Gl_02AA14(m, r);

    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);        /* 0x09ADD4 movem.w d0-d1,$24(a4) */
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    if ((int16_t)(uint16_t)r->d[1] > (int16_t)0xFF48) { /* 0x09ADDA cmpi.w #$ff48 ; ble */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | rd16(m, a4 + 0x44u); /* 0x09ADE2 move.w $44(a4),d4 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0004u;             /* 0x09ADE6 move.w #$4,d2 */
        Gl_03058A(m, r);                                         /* 0x09ADEA jmp $3058a.l */
        return 0;
    }

    /* 0x09B01A epilogue */
    r->a[0] = a4 + 0x3Cu;                          /* 0x030880 lea.l $3c(a4),a0 */
    push_long(m, r, 0x00030884u);                  /* dummy: Gl_030884 pops it */
    Gl_030884(m, r);
    wr16(m, a4, 0u);                               /* 0x09B020 clr.w (a4) */
    r->a[7] += 4u;                                 /* 0x09B022 rts */
    return 0;

low_box:
    /* 0x09ADF0..0x09AE1C (no capture reaches it yet, not counted): the
     * code below follows the ROM bytes but the five captures never take the
     * D1 < 0xB0 branch. */
    /* 0x09ADF0: sound 0x27 then switch the state to 0x09AE1E */
    r->a[7] -= 2u;                                 /* 0x09ADF0 move.w #$27,-(a7) */
    wr16(m, r->a[7], 0x0027u);
    push_long(m, r, 0x09ADFAu);                    /* 0x09ADF4 jsr $B562A */
    if (sub_0B562A(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                 /* 0x09ADFA addq.l #$2,a7 */

    wr32(m, a4 + 0x68u, 0x0000C000u);              /* 0x09ADFC move.l #$c000,$68(a4) */
    r->d[0] = 0x000002E0u;                         /* 0x09AE04 move.l #$2e0,d0 */
    if ((rd32(m, a4 + 0x08u) & 0x80000000u) == 0u) /* 0x09AE0A tst.l $8(a4) ; bmi */
        r->d[0] = (uint32_t)(-(int32_t)r->d[0]);   /* 0x09AE10 neg.l d0 */
    wr32(m, a4 + 0x18u, r->d[0]);                  /* 0x09AE12 move.l d0,$18(a4) */
    wr32(m, a4 + 0x04u, 0x0009AE1Eu);              /* 0x09AE16 move.l #$9ae1e,$4(a4) */
    r->a[7] += 4u;                                 /* 0x09AE1C rts */
    return 0;
}
