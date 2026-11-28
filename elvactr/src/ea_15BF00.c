/* ROM 0x15BF00: per-frame step of a scripted object (tail of the chain at
 * 0x15BEDE, which dispatches on the object's flag byte A0+0x10). If the
 * object's bit 6 is set the script restarts at 0x15BE34; otherwise A4+0x56 is
 * counted down and, at zero, the object is retired: credit the collected item
 * (0x15033C), free the pending object (0x0A6954), clear A4+0x04 and re-arm the
 * script at 0x15BD88. Both ends run the collision cleanup 0x14F2E0 and hand
 * over to the object kernel 0x003AAC.
 *
 * Reached by fall-through from 0x15BEFA (btst.b #6,$10(a0)), so the branch at
 * 0x15BF00 tests the object's flag byte, not entry condition codes. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static uint32_t s16(uint16_t w)
{
    return (uint32_t)(int32_t)(int16_t)w;
}

/* 0x15039A: is the map cell at 0x40CA68 + (D0.w - 0x40643A) * 2 a background
 * tile? D0 = 0 yes, -1 no (and always -1 while A5+0x3790 is set). */
static void h_15039A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0, cell;

    if (rd16(m, a5 + 0x3790u) != 0u) {           /* 0x15039A tst.w ; bne $1503be */
        r->d[0] = 0xFFFFFFFFu;                   /* 0x1503BE moveq #$ff,d0 */
        return;
    }
    a0 = a5 + 0x4A68u;                           /* 0x1503A2 lea.l $4a68(a5),a0 */
    d0 = wset(d0, (uint16_t)(d0 - rd16(m, a5 + 0x1BC6u))); /* 0x1503A6 sub.w */
    cell = rd16(m, a0 + s16((uint16_t)d0) * 2u); /* 0x1503AA cmpi.w #$bbbb */
    if (cell == 0xBBBBu || cell == 0x0B0Bu) {    /* 0x1503B4 cmpi.w #$b0b */
        r->d[0] = 0u;                            /* 0x1503C2 moveq #$0,d0 */
        return;
    }
    r->d[0] = 0xFFFFFFFFu;                       /* 0x1503BE moveq #$ff,d0 */
}

/* 0x15033C: add one bonus item of kind (A4+0x5A - 0x101) from the 0x783C table
 * to the score long at A1+0x62 (A1 = 0x4077BE, or 0x40809A for 2-player runs).
 * D0 and A1 are saved and restored; A0 is left at the 0x783C table base. */
static void h_15033C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0_in = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t a0, a1;

    a0 = rd32(m, a4 + 0x04u);                    /* 0x150340 movea.l $4(a4),a0 */
    a1 = a5 - 0x842u;                            /* 0x150344 lea.l -$842(a5),a1 */
    if ((rd8(m, a0 + 0x10u) & 0x20u) == 0u) {    /* 0x150348 btst.b #$5 ; bne $150394 */
        uint32_t d0;

        if ((rd8(m, a0 + 0x10u) & 0x08u) != 0u)  /* 0x150350 btst.b #$3 ; beq */
            a1 = a5 + 0x9Au;                     /* 0x150358 lea.l $9a(a5),a1 */
        a0 = 0x0000783Cu;                        /* 0x15035C lea.l $783c.l,a0 */
        d0 = rd16(m, a4 + 0x05Au);               /* 0x150362/64 moveq #0 ; move.w */
        d0 = (uint16_t)(d0 - 0x101u);            /* 0x150368 subi.w #$101,d0 */
        d1 = rd32(m, 0x0000783Cu + s16((uint16_t)d0) * 4u); /* 0x15036C */
        d0 = rd16(m, a4 + 0x04Au);               /* 0x150370 move.w $4a(a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (d0 & 0xFFFFu);
        h_15039A(m, r);                          /* 0x150378 bsr.w $15039a */
        if ((uint16_t)r->d[0] != 0u)             /* 0x150380 beq.w $150386 */
            d1 = d1 << 1;                        /* 0x150384 asl.l #$1,d1 */
        if ((rd8(m, a0 + 0x10u) & 0x80u) != 0u)  /* 0x150386 btst.b #$7,$10(a0) */
            d1 = d1 << 1;                        /* 0x15038E asl.l #$1,d1 */
        wr32(m, a1 + 0x62u, rd32(m, a1 + 0x62u) + d1); /* 0x150390 add.l d1,$62(a1) */
    }
    r->d[0] = d0_in;                             /* 0x150394 movem.l (a7)+,d0/a1 */
    r->d[1] = d1;
    r->a[0] = a0;
}

/* 0x0A6954: push the pending object pointer at A4+0x04 onto the free list at
 * A5-0xAE8 and clear its "live" byte A0+0x13. */
static void h_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);           /* 0x0A6954 move.l $4(a4),d0 */
    uint32_t a0, a1;

    if (d0 == 0u)                                /* 0x0A6958 beq.b $a6974 */
        return;
    a1 = d0;                                     /* 0x0A695A movea.l d0,a1 */
    a0 = rd32(m, a5 - 0xAE8u);                   /* 0x0A695C movea.l -$ae8(a5),a0 */
    a0 -= 4u;                                    /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a0, a1);
    wr32(m, a5 - 0xAE8u, a0);                    /* 0x0A6962 */
    wr8(m, a1 + 0x13u, 0u);                      /* 0x0A6966 move.b #$0,$13(a1) */
    wr32(m, a4 + 0x04u, 0u);                      /* 0x0A696C move.l #$0,$4(a4) */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
}

/* 0x15073C: clear the long a pointer field A4+0xD6 points at. */
static void h_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t p = rd32(m, r->a[4] + 0xD6u);

    if (p != 0u)                                 /* 0x150740 tst.l ; beq $15074e */
        wr32(m, p, 0u);                          /* 0x15074C clr.l (a0) */
    r->d[0] = d0;                                /* 0x15074E movem.l (a7)+,d0-d2/a0-a1 */
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
}

/* 0x0039F0: unlink A4 from the object lists at A5-0x60E6 / A5-0x60EE, queue it
 * on the free list and release its pending object. */
static void h_0039F0(const f3mem_t *m, f3regs_t *r);

/* 0x14FA3C forward declaration (0x14F41E re-enters it). */
static void h_14FA3C(const f3mem_t *m, f3regs_t *r);

/* 0x14F41E: run 0x14FA3C, 0x003B96 and 0x0039F0 with A4 switched to the linked
 * object at 0x8(A6), restoring A4 afterwards. */
static void h_14F41E(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    uint32_t a4_save = r->a[4];

    r->a[4] = obj;                               /* 0x14F424 movea.l $8(a6),a4 */
    h_14FA3C(m, r);                              /* 0x14F428 bsr.w $14fa3c */
    push_long(m, r, 0x0014F42Eu);                /* 0x14F42E jsr $3b96.l */
    Ea_003B96(m, r);
    push_long(m, r, 0x0014F434u);                /* 0x14F434 jsr $39f0.l */
    h_0039F0(m, r);
    r->a[4] = a4_save;                           /* 0x14F43A move.l (a7)+,a4 */
}

/* 0x14FA3C: walk the chain at A4+0x38, releasing each node that points back at
 * A4, is live and has its bit 14 set. */
static void h_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd32(m, a4 + 0x40u) != 0u) {             /* 0x14FA3C tst.l $40(a4) ; beq */
        h_15073C(m, r);                          /* 0x14FA44 jsr $15073c */
    }
    a0 = rd32(m, a4 + 0x38u);                    /* 0x14FA4A movea.l $38(a4),a0 */
    while (a0 != 0u) {                           /* 0x14FA4E tst.l a0 ; beq */
        uint32_t d0, a0s, a1s;

        if (rd32(m, a0 + 0x3Cu) != a4)           /* 0x14FA54 cmpa.l $3c(a0),a4 */
            break;
        if (rd32(m, a0) == 0u)                   /* 0x14FA5C tst.l (a0) */
            break;
        if ((rd8(m, a0 + 0x5Fu) & 0x02u) == 0u)  /* 0x14FA62 bftst $5e(a0){14:1} */
            break;
        d0 = r->d[0];                            /* 0x14FA6C movem.l d0/a0-a1,-(a7) */
        a0s = r->a[0];
        a1s = r->a[1];
        h_14F41E(m, r, a0);                      /* 0x14FA70/0x14FA72 jsr $14f41e */
        r->d[0] = d0;                            /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        r->a[0] = a0s;
        r->a[1] = a1s;
        a0 = rd32(m, a0 + 0x38u);                /* 0x14FA7E movea.l $38(a0),a0 */
    }
}

/* 0x14F392: set/clear the "inside the play field" bits of A4+0x5E from the
 * object's extent rectangle at 0x8(A4) against the screen origin. */
static void h_14F392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t d0w = (uint16_t)d0, d1w = (uint16_t)d1;

    d0 = rd32(m, a4 + 0x08u);                    /* 0x14F392 move.l $8(a4),d0 */
    if ((int32_t)d0 <= 0)                        /* 0x14F396 ble.w $14f3f6 */
        goto done;
    a0 = d0;                                     /* 0x14F39A movea.l d0,a0 */
    d0w = rd16(m, a4 + 0x4Au);                   /* 0x14F39C move.w $4a(a4),d0 */
    d0w = (uint16_t)(d0w - rd16(m, a5 + 0x1BC6u)); /* 0x14F3A0 sub.w */
    d1w = rd16(m, a0);                           /* 0x14F3A4 move.w (a0),d1 */
    d1w = (uint16_t)(d1w + 1u);                  /* 0x14F3A6 addq.w #1 */
    d1w = (uint16_t)(d1w << 4);                  /* 0x14F3A8 asl.w #4 */
    if ((int16_t)d0w < (int16_t)0xFF18)          /* 0x14F3AA cmpi.w #$ff18 ; blt */
        goto set_bit1;
    d0w = (uint16_t)(d0w + d1w);                 /* 0x14F3B2 add.w d1,d0 */
    if ((int16_t)d0w > (int16_t)0x01D0)          /* 0x14F3B4 cmpi.w #$1d0 ; bgt */
        goto set_bit1;
    d0w = rd16(m, a4 + 0x46u);                   /* 0x14F3BC move.w $46(a4),d0 */
    d0w = (uint16_t)(d0w - rd16(m, a5 + 0x1BC4u)); /* 0x14F3C0 sub.w */
    d1w = rd16(m, a0 + 2u);                      /* 0x14F3C4 move.w $2(a0),d1 */
    d1w = (uint16_t)(d1w + 1u);                  /* 0x14F3C8 addq.w #1 */
    d1w = (uint16_t)(d1w << 3);                  /* 0x14F3CA asl.w #3 */
    d0w = (uint16_t)(d0w - d1w);                 /* 0x14F3CC sub.w d1,d0 */
    if ((int16_t)d0w < (int16_t)0xFF18)          /* 0x14F3CE cmpi.w #$ff18 ; blt */
        goto set_bit1;
    d0w = (uint16_t)(d0w + d1w);                 /* 0x14F3D6 add.w d1,d0 */
    d0w = (uint16_t)(d0w + d1w);                 /* 0x14F3D8 add.w d1,d0 */
    if ((int16_t)d0w > (int16_t)0x0228)          /* 0x14F3DA cmpi.w #$228 ; bgt */
        goto set_bit1;
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & 0xBFu)); /* 0x14F3E2 bfclr {1:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x20u)); /* 0x14F3E8 bfset {2:1} */
    d0 = wset(d0, d0w);
    goto done;

set_bit1:
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x40u)); /* 0x14F3F0 bfset {1:1} */
done:
    r->d[0] = d0;
    r->d[1] = (d1 & 0xFFFF0000u) | d1w;
    r->a[0] = a0;
}

/* 0x14F3F8: a new object that is still left of the screen edge (A4+0xD2 + 0x200
 * under 0x406454) starts with both in-field bits set. */
static void h_14F3F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;

    if (rd8(m, a5 + 0x1BD9u) != 0u)              /* 0x14F3F8 tst.b ; bne $14f41c */
        return;
    d0 = rd16(m, a4 + 0xD2u);                    /* 0x14F400 move.w $d2(a4),d0 */
    d0 = (uint16_t)(d0 + 0x200u);                /* 0x14F404 addi.w #$200 */
    if ((int16_t)(uint16_t)d0 >= (int16_t)rd16(m, a5 + 0x1BACu)) /* 0x14F408 bge */
        return;
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x40u)); /* 0x14F410 bfset {1:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x20u)); /* 0x14F416 bfset {2:1} */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
}

/* 0x14F2E0: collision/visibility housekeeping; once both in-field bits are set
 * the object switches to handler 0x3B96 with sub-state record A4+0x34. */
static void h_14F2E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    h_14F392(m, r);                              /* 0x14F2E0 bsr.w $14f392 */
    h_14F3F8(m, r);                              /* 0x14F2E4 bsr.w $14f3f8 */
    if ((rd8(m, a4 + 0x5Eu) & 0x40u) == 0u)      /* 0x14F2E8 bftst $5e(a4){1:1} */
        return;
    if ((rd8(m, a4 + 0x5Eu) & 0x20u) == 0u)      /* 0x14F2F0 bftst $5e(a4){2:1} */
        return;
    h_14FA3C(m, r);                              /* 0x14F2FA bsr.w $14fa3c */
    wr32(m, a4 + 0x0Cu, 0x00003B96u);            /* 0x14F2FE move.l #$3b96,$c(a4) */
    wr32(m, a4 + 0x20u, a4 + 0x34u);             /* 0x14F306/0x14F30A */
    wr16(m, a4 + 0x44u, 1u);                     /* 0x14F30E move.w #$1,$44(a4) */
}

int Ea_15BF00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x04u);
    uint32_t d0;

    /* 0x15BF00 btst.b #$6,$10(a0) ; bne.w $15bf0c */
    if ((rd8(m, a0 + 0x10u) & 0x40u) != 0u) {
        wr32(m, a4 + 0x1Cu, 0x0015BE34u);        /* 0x15BF0C */
        wr32(m, a4 + 0x20u, a4 + 0x34u);         /* 0x15BF14/0x15BF18 */
        wr16(m, a4 + 0x44u, 0u);                 /* 0x15BF1C clr.w $44(a4) */
        wr16(m, a4 + 0x56u, 0u);                 /* 0x15BF20 move.w #$0,$56(a4) */
        d0 = 1u;                                 /* 0x15BF26 moveq #$1,d0 */
    } else {
        /* 0x15BF04 subq.w #$1,$56(a4) ; 0x15BF08 moveq #$0,d0 */
        wr16(m, a4 + 0x56u, (uint16_t)(rd16(m, a4 + 0x56u) - 1u));
        d0 = 0u;
    }

    /* 0x15BF28 bne.w $15bf68: taken exactly when the moveq above loaded 1 */
    if (d0 != 0u)
        goto restart;

    /* 0x15BF2C tst.w $56(a4) ; 0x15BF30 bgt.w $15bf5c */
    if ((int16_t)rd16(m, a4 + 0x56u) <= 0) {
        /* 0x15BF34..0x15BF58: retire and re-arm the script */
        h_15033C(m, r);
        h_0A6954(m, r);
        wr32(m, a4 + 0x04u, 0u);
        wr32(m, a4 + 0x1Cu, 0x0015BD88u);
        wr32(m, a4 + 0x20u, a4 + 0x34u);
        wr16(m, a4 + 0x44u, 0u);
    }
    h_14F2E0(m, r);                              /* 0x15BF5C bsr.w $14f2e0 */
    return Ea_003AAC(m, r);                      /* 0x15BF62 jmp $3aac.l */

restart:
    /* 0x15BF68..0x15BF7C */
    h_15033C(m, r);
    h_0A6954(m, r);
    wr32(m, a4 + 0x04u, 0u);
    h_14F2E0(m, r);                              /* 0x15BF7C bsr.w $14f2e0 */
    return Ea_003AAC(m, r);                      /* 0x15BF82 jmp $3aac.l */
}

/* 0x0039F0: unlink A4 from the object lists at A5-0x60E6 / A5-0x60EE, queue it
 * on the list head at A5-0x60F0's owner and release its pending object. */
static void h_0039F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0;

    d0 = rd32(m, a4 + 0x34u);                    /* 0x0039F4 move.l $34(a4),d0 */
    if (d0 != 0u) {                              /* 0x0039F8 bne.b $3a0a */
        a0 = d0;                                 /* 0x003A0A movea.l d0,a0 */
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u)); /* 0x003A0C */
    } else {
        d0 = rd32(m, a4 + 0x38u);                /* 0x0039FA */
        wr32(m, a5 - 0x60E6u, d0);               /* 0x0039FE */
        if (d0 == 0u)                            /* 0x003A02 bne.b $3a12 */
            wr32(m, a5 - 0x60E2u, 0u);           /* 0x003A04 clr.l */
    }
    d0 = rd32(m, a4 + 0x38u);                     /* 0x003A12 */
    if (d0 != 0u) {                               /* 0x003A16 beq.b $3a22 */
        a0 = d0;                                  /* 0x003A18 movea.l d0,a0 */
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u)); /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u)); /* 0x003A22 */
    }
    a0 = rd32(m, a5 - 0x60EEu);                   /* 0x003A28 movea.l -$60ee(a5),a0 */
    a0 -= 4u;                                     /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a0, a4);
    wr32(m, a5 - 0x60EEu, a0);                    /* 0x003A2E */
    if (rd32(m, a4 + 0x04u) != 0u) {              /* 0x003A32 tst.l ; beq $3a40 */
        push_long(m, r, 0x00003A40u);             /* 0x003A3A jsr $a6954.l */
        h_0A6954(m, r);
    }
    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u)); /* 0x003A40 */
    r->d[0] = d0;                                 /* 0x003A44 movem.l (a7)+,d1 */
    r->d[1] = d1;
}
