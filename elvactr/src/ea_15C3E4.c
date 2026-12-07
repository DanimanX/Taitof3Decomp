/* ROM 0x15C3E4: player-object state tail.  With the entry Z flag clear it
 * re-arms the object at state 0x15C7D6, stages six spawn records (0x11D 0x121
 * 0x123 0x120 0x124 0x126) through 0x00393C, weighs the tiles (0x15033C) and
 * falls into the generic step 0x3AAC; with Z set it decrements +0x56 and, once
 * that counter ran out, stages four records (0x11D 0x123 0x126 0x124) and
 * re-arms at 0x15C266.  Either way it ticks the state hooks (0x14F2E0) and
 * tail-jumps into 0x3AAC. */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* 68020 bit-field accesses on Work RAM count the bit from the MSB of the
 * addressed byte. */
static int bftst_b(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    return (rd8(m, addr) & mask) != 0;
}

static void bfset_b(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    wr8(m, addr, (uint8_t)(rd8(m, addr) | mask));
}

static void bfclr_b(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    wr8(m, addr, (uint8_t)(rd8(m, addr) & (uint8_t)~mask));
}

/* 0x0A6954: hand the anim block at $4(A4) back to the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, r->a[4] + 0x04u);        /* 0x0A6954 move.l $4(a4),d0 */

    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x0A6958 beq.b $a6974 */
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C movea.l -$ae8(a5),a0 */
        r->a[0] -= 4u;                             /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 move.l a0,-$ae8(a5) */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6966 move.b #0,$13(a1) */
        wr32(m, r->a[4] + 0x04u, 0u);              /* 0x0A696C move.l #0,$4(a4) */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

static void s_0039f0(const f3mem_t *m, f3regs_t *r);

/* 0x0039F0: unlink the object in A4 from the A5-0x60E2 list, release its anim
 * block and push the slot onto the A5-0x60EE free list. */
static void s_0039f0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0, a0;

    push_long(m, r, r->d[1]);                      /* 0x0039F0 movem.l d1,-(a7) */
    d0 = rd32(m, a4 + 0x34u);                      /* 0x0039F4 move.l $34(a4),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x0039F8 bne.b $3a0a */
        r->a[0] = d0;                              /* 0x003A0A movea.l d0,a0 */
        wr32(m, d0 + 0x38u, rd32(m, a4 + 0x38u));  /* 0x003A0C */
    } else {
        d0 = rd32(m, a4 + 0x38u);                  /* 0x0039FA move.l $38(a4),d0 */
        r->d[0] = d0;
        wr32(m, a5 - 0x60E6u, d0);                 /* 0x0039FE move.l d0,-$60e6(a5) */
        if (d0 == 0u)                              /* 0x003A02 bne.b $3a12 */
            wr32(m, a5 - 0x60E2u, 0u);             /* 0x003A04 clr.l -$60e2(a5) */
    }
    d0 = rd32(m, a4 + 0x38u);                      /* 0x003A12 move.l $38(a4),d0 */
    r->d[0] = d0;
    if (d0 != 0u) {                                /* 0x003A16 beq.b $3a22 */
        r->a[0] = d0;                              /* 0x003A18 movea.l d0,a0 */
        wr32(m, d0 + 0x34u, rd32(m, a4 + 0x34u));  /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u)); /* 0x003A22 */
    }
    a0 = rd32(m, a5 - 0x60EEu);                    /* 0x003A28 movea.l -$60ee(a5),a0 */
    a0 -= 4u;                                      /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a0, a4);
    wr32(m, a5 - 0x60EEu, a0);                     /* 0x003A2E move.l a0,-$60ee(a5) */
    r->a[0] = a0;
    if (rd32(m, a4 + 0x04u) != 0u) {               /* 0x003A32 tst.l $4(a4) ; beq.w */
        push_long(m, r, 0x003A40u);                /* 0x003A3A jsr $a6954.l */
        s_a6954(m, r);
    }
    wr16(m, a5 - 0x60F0u,                          /* 0x003A40 subq.w #1,-$60f0(a5) */
         (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u));
    r->d[1] = rd32(m, r->a[7]);                    /* 0x003A44 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x003A48 rts */
}

/* 0x15073C: clear the long word the object points at through $D6(A4). */
static void s_15073c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    /* 0x15073C movem.l d0-d2/a0-a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if (rd32(m, r->a[4] + 0xD6u) != 0u) {          /* 0x150740 tst.l $d6(a4) */
        a0 = rd32(m, r->a[4] + 0xD6u);             /* 0x150748 movea.l $d6(a4),a0 */
        r->a[0] = a0;
        wr32(m, a0, 0u);                           /* 0x15074C clr.l (a0) */
    }
    /* 0x15074E movem.l (a7)+,d0-d2/a0-a1 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                 /* 0x150752 rts */
}

static void s_14fa3c(const f3mem_t *m, f3regs_t *r);

/* 0x14F41E: retire the object passed on the stack: re-run 0x14FA3C on it,
 * clear it (0x3B96) and unlink it (0x39F0). */
static void s_14f41e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    push_long(m, r, r->a[6]);                      /* 0x14F41E link.w a6,#0 */
    a6 = r->a[7];
    r->a[6] = a6;
    push_long(m, r, r->a[4]);                      /* 0x14F422 move.l a4,-(a7) */
    r->a[4] = rd32(m, a6 + 0x08u);                 /* 0x14F424 movea.l $8(a6),a4 */
    push_long(m, r, 0x14F42Eu);                    /* 0x14F428 jsr $14fa3c(pc) */
    s_14fa3c(m, r);
    push_long(m, r, 0x14F434u);                    /* 0x14F42E jsr $3b96.l */
    (void)Ea_003B96(m, r);
    push_long(m, r, 0x14F43Au);                    /* 0x14F434 jsr $39f0.l */
    s_0039f0(m, r);
    r->a[4] = rd32(m, r->a[7]);                    /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[7] = a6 + 4u;                             /* 0x14F43C unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;                                 /* 0x14F43E rts */
}

/* 0x14FA3C: drop the pointer record at $40(A4) and walk the child chain at
 * $38(A4), retiring every child that points back at A4 and is still armed. */
static void s_14fa3c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd32(m, a4 + 0x40u) != 0u) {               /* 0x14FA3C tst.l $40(a4) */
        push_long(m, r, 0x14FA48u);                /* 0x14FA44 jsr $15073c(pc) */
        s_15073c(m, r);
    }
    r->a[0] = rd32(m, a4 + 0x38u);                 /* 0x14FA4A movea.l $38(a4),a0 */
    for (;;) {
        if (r->a[0] == 0u)                         /* 0x14FA4E tst.l a0 ; beq */
            break;
        if (rd32(m, r->a[0] + 0x3Cu) != a4)        /* 0x14FA54 cmpa.l $3c(a0),a4 */
            break;
        if (rd32(m, r->a[0]) == 0u)                /* 0x14FA5C tst.l (a0) */
            break;
        if (!bftst_b(m, r->a[0] + 0x5Fu, 0x02u))   /* 0x14FA62 bftst $5e(a0){14:1} */
            break;
        /* 0x14FA6C movem.l d0/a0-a1,-(a7) */
        push_long(m, r, r->a[1]);
        push_long(m, r, r->a[0]);
        push_long(m, r, r->d[0]);
        push_long(m, r, r->a[0]);                  /* 0x14FA70 move.l a0,-(a7) */
        push_long(m, r, 0x14FA76u);                /* 0x14FA72 jsr $14f41e(pc) */
        s_14f41e(m, r);
        r->a[7] += 4u;                             /* 0x14FA76 lea.l $4(a7),a7 */
        /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        r->a[0] = rd32(m, r->a[0] + 0x38u);        /* 0x14FA7E movea.l $38(a0),a0 */
    }
    r->a[7] += 4u;                                 /* 0x14FA84 rts */
}

/* 0x14F392: keep the object marked visible when its clipped box is on screen,
 * otherwise set the "offscreen" bit $5e{1:1} (byte mask 0x40) and clear
 * $5e{2:1} (mask 0x20). */
static void s_14f392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;

    d0 = rd32(m, a4 + 0x08u);                      /* 0x14F392 move.l $8(a4),d0 */
    r->d[0] = d0;
    if ((int32_t)d0 <= 0) {                        /* 0x14F396 ble.w $14f3f6 */
        r->a[7] += 4u;
        return;
    }
    r->a[0] = d0;                                  /* 0x14F39A movea.l d0,a0 */
    d0 = set_word(d0, rd16(m, a4 + 0x004Au));      /* 0x14F39C move.w $4a(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC6u))); /* 0x14F3A0 */
    d1 = set_word(r->d[1], rd16(m, r->a[0] + 0x00u)); /* 0x14F3A4 move.w (a0),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x14F3A6 addq.w #1,d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4)); /* 0x14F3A8 asl.w #4,d1 */
    r->d[1] = d1;
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18) { /* 0x14F3AA cmpi.w #$ff18 ; blt */
        bfset_b(m, a4 + 0x5Eu, 0x40u);             /* 0x14F3F0 */
        r->a[7] += 4u;
        return;
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x14F3B2 */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 > 0x01D0) {          /* 0x14F3B4 cmpi.w #$1d0 ; bgt */
        bfset_b(m, a4 + 0x5Eu, 0x40u);
        r->a[7] += 4u;
        return;
    }
    d0 = set_word(d0, rd16(m, a4 + 0x0046u));      /* 0x14F3BC move.w $46(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x14F3C0 */
    d1 = set_word(d1, rd16(m, r->a[0] + 0x02u));   /* 0x14F3C4 move.w $2(a0),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x14F3C8 addq.w #1,d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 3)); /* 0x14F3CA asl.w #3,d1 */
    r->d[1] = d1;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - (uint16_t)d1)); /* 0x14F3CC */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18) { /* 0x14F3CE blt */
        bfset_b(m, a4 + 0x5Eu, 0x40u);
        r->a[7] += 4u;
        return;
    }
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x14F3D6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x14F3D8 */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 > 0x0228) {          /* 0x14F3DA cmpi.w #$228 ; bgt */
        bfset_b(m, a4 + 0x5Eu, 0x40u);
        r->a[7] += 4u;
        return;
    }
    bfclr_b(m, a4 + 0x5Eu, 0x40u);                 /* 0x14F3E2 bfclr {1:1} */
    bfset_b(m, a4 + 0x5Eu, 0x20u);                 /* 0x14F3E8 bfset {2:1} */
    r->a[7] += 4u;                                 /* 0x14F3F6 rts */
}

/* 0x14F3F8: before the first frame line is reached, force the object visible
 * when its $D2 word is more than a screen width ahead of the camera. */
static void s_14f3f8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;

    if (rd8(m, a5 + 0x1BD9u) != 0u) {              /* 0x14F3F8 tst.b $1bd9(a5) */
        r->a[7] += 4u;
        return;
    }
    d0 = set_word(r->d[0], rd16(m, a4 + 0x00D2u)); /* 0x14F400 move.w $d2(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0200u)); /* 0x14F404 addi.w */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 >= (int16_t)rd16(m, a5 + 0x1BACu)) { /* 0x14F408 bge */
        r->a[7] += 4u;
        return;
    }
    bfset_b(m, a4 + 0x5Eu, 0x40u);                 /* 0x14F410 bfset {1:1} */
    bfset_b(m, a4 + 0x5Eu, 0x20u);                 /* 0x14F416 bfset {2:1} */
    r->a[7] += 4u;                                 /* 0x14F41C rts */
}

/* 0x14F2E0: per-state update.  Refresh both visibility marks and, when the
 * object ended up both on screen and "live", run the child retirement and park
 * it in its slot state (handler 0x3B96, +0x44 = 1). */
static void s_14f2e0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x14F2E4u);                    /* 0x14F2E0 bsr.w $14f392 */
    s_14f392(m, r);
    push_long(m, r, 0x14F2E8u);                    /* 0x14F2E4 bsr.w $14f3f8 */
    s_14f3f8(m, r);
    if (!bftst_b(m, a4 + 0x5Eu, 0x40u)) {          /* 0x14F2E8 beq.b $14f314 */
        r->a[7] += 4u;
        return;
    }
    if (!bftst_b(m, a4 + 0x5Eu, 0x20u)) {          /* 0x14F2F0 beq.w $14f314 */
        r->a[7] += 4u;
        return;
    }
    push_long(m, r, 0x14F2FEu);                    /* 0x14F2FA bsr.w $14fa3c */
    s_14fa3c(m, r);
    wr32(m, a4 + 0x000Cu, 0x00003B96u);            /* 0x14F2FE move.l #$3b96,$c(a4) */
    r->a[0] = a4 + 0x0034u;                        /* 0x14F306 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x14F30A move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 1u);                     /* 0x14F30E move.w #1,$44(a4) */
    r->a[7] += 4u;                                 /* 0x14F314 rts */
}

/* 0x15039A: 0 when the tile under D0.w is the walkable 0xBBBB/0x0B0B one,
 * -1 (D0 = 0xFF) otherwise. */
static uint32_t s_15039a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, a0;
    uint32_t idx;

    if (rd16(m, a5 + 0x3790u) != 0u) {              /* 0x15039A tst.w $3790(a5) */
        r->d[0] = set_word(r->d[0], 0x00FFu);       /* 0x1503BE moveq #$ff,d0 */
        r->a[7] += 4u;
        return 0xFFFFFFFFu;
    }
    a0 = a5 + 0x4A68u;                              /* 0x1503A2 lea.l $4a68(a5),a0 */
    r->a[0] = a0;
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u))); /* 0x1503A6 */
    r->d[0] = d0;
    idx = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 2);
    if (rd16(m, a0 + idx) == 0xBBBBu) {              /* 0x1503AA cmpi.w #$bbbb */
        r->d[0] = set_word(d0, 0u);                 /* 0x1503C2 moveq #0,d0 */
        r->a[7] += 4u;
        return 0u;
    }
    if (rd16(m, a0 + idx) == 0x0B0Bu) {              /* 0x1503B4 cmpi.w #$b0b */
        r->d[0] = set_word(d0, 0u);
        r->a[7] += 4u;
        return 0u;
    }
    r->d[0] = set_word(d0, 0x00FFu);                /* 0x1503BE moveq #$ff,d0 */
    r->a[7] += 4u;
    return 0xFFFFFFFFu;
}

/* 0x15033C: add the object's tile weight (ROM table 0x783C indexed by the
 * +0x5A type) to the accumulator word at (A5-0x842 [+0xDC])+0x62, doubled when
 * the tile probe reports a wall and again when bit 7 of *(A4+4)+0x10 is set. */
static void s_15033c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a1, d0, d1, tile;

    /* 0x15033C movem.l d0/a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[0]);
    a0 = rd32(m, a4 + 0x04u);                       /* 0x150340 movea.l $4(a4),a0 */
    r->a[0] = a0;
    a1 = a5 - 0x0842u;                              /* 0x150344 lea.l -$842(a5),a1 */
    r->a[1] = a1;
    if ((rd8(m, a0 + 0x10u) & 0x04u) != 0u) {       /* 0x150348 btst.b #5,$10(a0) */
        /* 0x150394 movem.l (a7)+,d0/a1 */
        r->d[0] = rd32(m, r->a[7] + 0u);
        r->a[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->a[7] += 4u;
        return;
    }
    if ((rd8(m, a0 + 0x10u) & 0x10u) != 0u) {       /* 0x150350 btst.b #3,$10(a0) */
        a1 = a5 + 0x009Au;                          /* 0x150358 lea.l $9a(a5),a1 */
        r->a[1] = a1;
    }
    a0 = 0x0000783Cu;                               /* 0x15035C lea.l $783c.l,a0 */
    r->a[0] = a0;
    d0 = 0u;                                        /* 0x150362 moveq #0,d0 */
    d0 = set_word(d0, rd16(m, a4 + 0x005Au));       /* 0x150364 move.w $5a(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 0x0101u)); /* 0x150368 subi.w #$101 */
    r->d[0] = d0;
    d1 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0x15036C */
    r->d[1] = d1;
    d0 = set_word(d0, rd16(m, a4 + 0x004Au));       /* 0x150370 move.w $4a(a4),d0 */
    r->d[0] = d0;
    push_long(m, r, a0);                            /* 0x150374 movem.l a0,-(a7) */
    push_long(m, r, 0x15037Cu);                     /* 0x150378 bsr.w $15039a */
    tile = s_15039a(m, r);
    r->a[0] = rd32(m, r->a[7]);                     /* 0x15037C movem.l (a7)+,a0 */
    r->a[7] += 4u;
    if (tile != 0u)                                 /* 0x150380 beq.w $150386 */
        r->d[1] = r->d[1] << 1;                     /* 0x150384 asl.l #1,d1 */
    if ((rd8(m, r->a[0] + 0x10u) & 0x01u) != 0u) {  /* 0x150386 btst.b #7,$10(a0) */
        r->d[1] = r->d[1] << 1;                     /* 0x15038E asl.l #1,d1 */
    }
    wr32(m, r->a[1] + 0x0062u,                       /* 0x150390 add.l d1,$62(a1) */
         rd32(m, r->a[1] + 0x0062u) + r->d[1]);
    r->d[0] = rd32(m, r->a[7] + 0u);                 /* 0x150394 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                   /* 0x150398 rts */
}

/* One staged spawn record: -0x60C6 = D3.w, -0x60C4 = D1.w, -0x60C2 = id, then
 * jsr 0x393C (and the type initialiser its table dispatch reaches). */
static void stage_record(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint16_t id)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, id);
    push_long(m, r, ret);
    if (Ea_00393C(m, r) != 0) ea_callee_bailed = 1;
}

int Ea_15C3E4(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    uint32_t a4 = r->a[4];
    uint32_t d1, d2, d3;
    /* 0x15C3E4 is the fall-through of the 0x15C3C2 driver block (it only got
     * its own entry because MAME executed a PC there), so the bne.w branches on
     * the CCR the caller left - the Z flag of 0x15C3DE's btst.b #6,$10(a0).
     * That CCR is part of the entry register file: r->sr.  A capture that
     * records SR without a PC column (F3_SRCOL=1 without F3_EXITPC) is parsed by
     * tests/test_fn.c into r->pc and leaves r->sr 0, so take the CCR from
     * wherever the runner put it. */
    if ((((r->sr != 0u) ? r->sr : r->pc) & 0x4u) != 0u) {
        /* 0x15C3E8 subq.w #1,$56(a4) ; moveq #0,d0 ; bra $15c40c */
        wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
        r->d[0] = 0u;
        /* 0x15C40C bne.w $15c4a2 - D0 = 0, so not taken */
        if ((int16_t)rd16(m, a4 + 0x0056u) > 0) {   /* 0x15C410 tst.w ; bgt */
            goto txt_14f2e0;
        }
        /* 0x15C418..0x15C47C: four records, tail 0x15C266 */
        d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));
        d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->a[1] = rd32(m, a4 + 0x0008u);
        d2 = set_word(r->d[2], rd16(m, r->a[1]));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 2));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d2));
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        stage_record(m, r, 0x15C440u, 0x011Du);     /* 0x15C43A */
        stage_record(m, r, 0x15C454u, 0x0123u);     /* 0x15C44E */
        stage_record(m, r, 0x15C468u, 0x0126u);     /* 0x15C462 */
        stage_record(m, r, 0x15C47Cu, 0x0124u);     /* 0x15C476 */
        push_long(m, r, 0x15C482u);                 /* 0x15C47C jsr $15033c */
        s_15033c(m, r);
        wr32(m, a4 + 0x001Cu, 0x0015C266u);         /* 0x15C482 */
        r->a[0] = a4 + 0x0034u;                     /* 0x15C48A lea.l $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x15C48E */
        wr16(m, a4 + 0x0044u, 0u);                  /* 0x15C492 clr.w $44(a4) */
    } else {
        /* 0x15C3F0: re-arm at 0x15C7D6 and fall through to the six-record
         * path because D0 = 1 makes 0x15C40C's bne.w taken. */
        wr32(m, a4 + 0x001Cu, 0x0015C7D6u);         /* 0x15C3F0 */
        r->a[0] = a4 + 0x0034u;                     /* 0x15C3F8 lea.l $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x15C3FC */
        wr16(m, a4 + 0x0044u, 0u);                  /* 0x15C400 clr.w $44(a4) */
        wr16(m, a4 + 0x0056u, 0u);                  /* 0x15C404 move.w #0,$56(a4) */
        r->d[0] = 1u;                               /* 0x15C40A moveq #1,d0 */
        /* 0x15C4A2: six records */
        d3 = set_word(r->d[3], rd16(m, a4 + 0x0046u));
        d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));
        r->a[1] = rd32(m, a4 + 0x0008u);
        d2 = set_word(r->d[2], rd16(m, r->a[1]));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u));
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 2));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - (uint16_t)d2));
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        stage_record(m, r, 0x15C4CAu, 0x011Du);     /* 0x15C4C4 */
        stage_record(m, r, 0x15C4DEu, 0x0121u);     /* 0x15C4D8 */
        stage_record(m, r, 0x15C4F2u, 0x0123u);     /* 0x15C4EC */
        stage_record(m, r, 0x15C506u, 0x0120u);     /* 0x15C500 */
        stage_record(m, r, 0x15C51Au, 0x0124u);     /* 0x15C514 */
        stage_record(m, r, 0x15C52Eu, 0x0126u);     /* 0x15C528 */
        push_long(m, r, 0x15C534u);                 /* 0x15C52E jsr $15033c */
        s_15033c(m, r);
        /* 0x15C534 jmp $3aac.l */
        { int ea_rc = (Ea_003AAC(m, r)); return ea_callee_bailed ? -1 : ea_rc; }
    }

    /* 0x15C496 jsr $14f2e0 ; 0x15C49C jmp $3aac.l */
txt_14f2e0:
    push_long(m, r, 0x15C49Cu);
    s_14f2e0(m, r);
    { int ea_rc = (Ea_003AAC(m, r)); return ea_callee_bailed ? -1 : ea_rc; }
}
