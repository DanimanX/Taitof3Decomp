/* ROM 0x157C1C: state-handler front-end: run the object visibility/pause test
 * at 0x14F2E0 (which may arm the teardown step 0x3B96), then continue with a
 * tail jump into the common state handler at 0x3AAC:
 *
 *   157C1C  jsr      $14f2e0.l
 *   157C22  jmp      $3aac.l
 *
 * The jsr pushes 0x157C22 as its return address; 0x14F2E0 pops it itself.
 * The jmp pushes nothing: 0x3AAC's rts pops the caller's return address that
 * is still at the entry SP, so a[7] ends at entry SP + 4 and every register
 * left by 0x3AAC is this routine's result.
 *
 * 0x14F2E0 is inlined here instead of calling the shared Ea_14F2E0 because that
 * file's 0x14F392 helper subtracts the A5 offsets -$1bc6/-$1bc4 (0x40643A/
 * 0x40643C) where the ROM bytes 906d1bc6/906d1bc4 are POSITIVE displacements
 * ($1bc6(a5) = 0x409BC6, $1bc4(a5) = 0x409BC4). With the negative offsets the
 * screen test reads the wrong words and takes the out-of-bounds path (setting
 * +0x5E bit 0x4000), which the capture does not. 0x3AAC does use the positive
 * offsets, and Ea_003AAC is reused for it. */
#include "ea_auto.h"

/* 0x0A6954: put the anim block at A4+4 back on the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                  /* 0x0A6954 move.l $4(a4),d0 */
    if (d0 != 0u) {                                /* 0x0A6958 beq.b $a6974 */
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C */
        r->a[0] -= 4u;                             /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6966 clr.b $13(a1) */
        wr32(m, a4 + 0x0004u, 0u);                 /* 0x0A696C move.l #$0,$4(a4) */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

/* 0x003B96: kill the object at A4 - clear its script/state long. */
static void s_3b96(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4], 0u);                          /* 0x003B96 clr.l (a4) */
    r->a[7] += 4u;                                 /* 0x003B98 rts */
}

/* 0x0039F0: unlink the object at A4 from the A5-0x60E2 list, push its block
 * back onto the A5-0x60EE pool, release its anim block (0xA6954) and drop the
 * A5-0x60F0 object count. Only D1 is preserved. */
static void s_39f0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, a0;

    push_long(m, r, r->d[1]);                      /* 0x0039F0 movem.l d1,-(a7) */
    d0 = rd32(m, a4 + 0x34u);                      /* 0x0039F4 move.l $34(a4),d0 */
    if (d0 == 0u) {                                /* 0x0039F8 bne.b $3a0a */
        d0 = rd32(m, a4 + 0x38u);                  /* 0x0039FA move.l $38(a4),d0 */
        wr32(m, a5 - 0x60E6u, d0);                 /* 0x0039FE */
        if (d0 == 0u)                              /* 0x003A02 bne.b $3a12 */
            wr32(m, a5 - 0x60E2u, 0u);             /* 0x003A04 clr.l -$60e2(a5) */
    } else {
        a0 = d0;                                   /* 0x003A0A movea.l d0,a0 */
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));  /* 0x003A0C */
    }
    d0 = rd32(m, a4 + 0x38u);                      /* 0x003A12 move.l $38(a4),d0 */
    if (d0 != 0u) {                                /* 0x003A16 beq.b $3a22 */
        a0 = d0;                                   /* 0x003A18 movea.l d0,a0 */
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));  /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u)); /* 0x003A22 */
    }
    r->a[0] = rd32(m, a5 - 0x60EEu);               /* 0x003A28 movea.l -$60ee(a5),a0 */
    r->a[0] -= 4u;                                 /* 0x003A2C move.l a4,-(a0) */
    wr32(m, r->a[0], a4);
    wr32(m, a5 - 0x60EEu, r->a[0]);                /* 0x003A2E */
    if (rd32(m, a4 + 0x04u) != 0u) {               /* 0x003A32 tst.l $4(a4) */
        push_long(m, r, 0x003A40u);                /* 0x003A3A jsr $a6954.l */
        s_a6954(m, r);
    }
    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u)); /* 0x003A40 */
    r->d[1] = rd32(m, r->a[7]);                    /* 0x003A44 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x003A48 rts */
}

/* 0x15073C: if the object at A4+0xD6 carries a pointer, clear the long it
 * points at (drop the pending effect). D0-D2/A0-A1 are preserved. */
static void s_15073c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    r->a[7] -= 20u;                                /* 0x15073C movem.l d0-d2/a0-a1 */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);

    if (rd32(m, a4 + 0x00D6u) != 0u) {             /* 0x150740 tst.l $d6(a4) */
        r->a[0] = rd32(m, a4 + 0x00D6u);           /* 0x150748 movea.l $d6(a4),a0 */
        wr32(m, r->a[0], 0u);                      /* 0x15074C clr.l (a0) */
    }

    r->d[0] = d0;                                  /* 0x15074E movem.l (a7)+ */
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                             /* 0x150752 rts */
}

/* 0x14F41E: kill and free the object passed at 8(A6) - release its own child
 * chain first (recursion via 0x14FA3C), then 0x3B96 and 0x39F0. A4 and A6 are
 * restored. */
static void s_14f41e(const f3mem_t *m, f3regs_t *r);

/* 0x14FA3C: release every child of A4 - drop the A4+0x40 pending effect
 * (0x15073C), then walk the A4+0x38 chain: each child whose +0x3C points back
 * at A4, that is still alive and whose +0x5E bit 0x0200 is set gets 0x14F41E
 * (which calls this routine again, kills it and frees it). */
static void s_14fa3c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd32(m, a4 + 0x40u) != 0u) {               /* 0x14FA3C tst.l $40(a4) */
        push_long(m, r, 0x14FA48u);                /* 0x14FA44 jsr $15073c(pc) */
        s_15073c(m, r);
    }
    r->a[0] = rd32(m, a4 + 0x38u);                 /* 0x14FA4A movea.l $38(a4),a0 */
    for (;;) {
        a0 = r->a[0];
        if (a0 == 0u)                              /* 0x14FA4E tst.l a0 */
            break;
        if (rd32(m, a0 + 0x3Cu) != a4)             /* 0x14FA54 cmpa.l $3c(a0),a4 */
            break;
        if (rd32(m, a0 + 0x00u) == 0u)             /* 0x14FA5C tst.l (a0) */
            break;
        if ((rd16(m, a0 + 0x5Eu) & 0x0200u) == 0u) /* 0x14FA62 bftst $5e(a0){14:1} */
            break;

        r->a[7] -= 12u;                            /* 0x14FA6C movem.l d0/a0-a1,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        wr32(m, r->a[7] + 8u, r->a[1]);
        push_long(m, r, a0);                       /* 0x14FA70 move.l a0,-(a7) */
        push_long(m, r, 0x14FA76u);                /* 0x14FA72 jsr $14f41e(pc) */
        s_14f41e(m, r);
        r->a[7] += 4u;                             /* 0x14FA76 lea.l $4(a7),a7 */
        r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        r->a[0] = rd32(m, r->a[0] + 0x38u);        /* 0x14FA7E movea.l $38(a0),a0 */
    }
    r->a[7] = sp + 4u;                             /* 0x14FA84 rts */
}

static void s_14f41e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t arg = rd32(m, r->a[7] + 8u);          /* 0x14F424 movea.l $8(a6),a4 */
    uint32_t a6 = r->a[6], a4 = r->a[4];

    push_long(m, r, a6);                           /* 0x14F41E link.w a6,#0 */
    r->a[6] = r->a[7];
    push_long(m, r, a4);                           /* 0x14F422 move.l a4,-(a7) */
    r->a[4] = arg;

    push_long(m, r, 0x14F42Eu);                    /* 0x14F428 jsr $14fa3c(pc) */
    s_14fa3c(m, r);
    push_long(m, r, 0x14F434u);                    /* 0x14F42E jsr $3b96.l */
    s_3b96(m, r);
    push_long(m, r, 0x14F43Au);                    /* 0x14F434 jsr $39f0.l */
    s_39f0(m, r);

    r->a[4] = rd32(m, r->a[7]);                    /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[6] = rd32(m, r->a[7]);                    /* 0x14F43C unlk a6 */
    r->a[7] += 4u;
    r->a[7] = sp + 4u;                             /* 0x14F43E rts */
}

/* 0x14F392: test the block at A4+8 against the screen box at
 * A5+0x1BC4/0x1BC6 using the A4+0x46/+0x4A origin. Inside -> clear 0x4000 and
 * set 0x2000 of +0x5E, outside -> set 0x4000. */
static void s_14f392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, a0;
    uint16_t f;

    d0 = rd32(m, a4 + 0x08u);                      /* 0x14F392 move.l $8(a4),d0 */
    r->d[0] = d0;
    if ((int32_t)d0 <= 0) {                        /* 0x14F396 ble.w $14f3f6 */
        r->a[7] += 4u;
        return;
    }
    a0 = d0;                                       /* 0x14F39A movea.l d0,a0 */
    d0 = set_word(d0, rd16(m, a4 + 0x4Au));        /* 0x14F39C move.w $4a(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC6u))); /* 0x14F3A0 */
    d1 = set_word(r->d[1], rd16(m, a0 + 0x00u));   /* 0x14F3A4 move.w (a0),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x14F3A6 addq.w #1,d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4)); /* 0x14F3A8 asl.w #4,d1 */

    for (;;) {
        if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18) /* 0x14F3AA cmpi.w #$ff18,d0 */
            break;                                 /* 0x14F3AE blt -> $14f3f0 */
        d0 = set_word(d0, (uint16_t)(d0 + d1));    /* 0x14F3B2 add.w d1,d0 */
        if ((int16_t)(uint16_t)d0 > (int16_t)0x01D0) /* 0x14F3B4 cmpi.w #$1d0,d0 */
            break;                                 /* 0x14F3B8 bgt */
        d0 = set_word(d0, rd16(m, a4 + 0x46u));    /* 0x14F3BC move.w $46(a4),d0 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u))); /* 0x14F3C0 */
        d1 = set_word(r->d[1], rd16(m, a0 + 0x02u)); /* 0x14F3C4 move.w $2(a0),d1 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x14F3C8 addq.w #1,d1 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 3)); /* 0x14F3CA asl.w #3,d1 */
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - (uint16_t)d1)); /* 0x14F3CC */
        if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18) /* 0x14F3CE cmpi.w #$ff18,d0 */
            break;                                 /* 0x14F3D2 blt */
        d0 = set_word(d0, (uint16_t)(d0 + d1));    /* 0x14F3D6 add.w d1,d0 */
        d0 = set_word(d0, (uint16_t)(d0 + d1));    /* 0x14F3D8 add.w d1,d0 */
        if ((int16_t)(uint16_t)d0 > (int16_t)0x0228) /* 0x14F3DA cmpi.w #$228,d0 */
            break;                                 /* 0x14F3DE bgt */
        f = (uint16_t)(rd16(m, a4 + 0x5Eu) & ~0x4000u); /* 0x14F3E2 bfclr $5e{1:1} */
        wr16(m, a4 + 0x005Eu, f);
        wr16(m, a4 + 0x005Eu, (uint16_t)(f | 0x2000u)); /* 0x14F3E8 bfset $5e{2:1} */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        r->a[7] += 4u;                             /* 0x14F3EE bra.b $14f3f6 */
        return;
    }
    /* 0x14F3F0 bfset $5e{1:1} */
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x5Eu) | 0x4000u));
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x14F3F6 rts */
}

/* 0x14F3F8: force the 0x4000/0x2000 flags on while the A5+0x1BD9 pause byte is
 * set or while A4+0xD2 + 0x200 is past the A5+0x1BAC edge. */
static void s_14f3f8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;
    uint16_t f;

    if (rd8(m, a5 + 0x1BD9u) != 0u) {              /* 0x14F3F8 tst.b $1bd9(a5) */
        r->a[7] += 4u;                             /* 0x14F3FC bne.w $14f41c */
        return;
    }
    d0 = set_word(r->d[0], rd16(m, a4 + 0x00D2u)); /* 0x14F400 move.w $d2(a4),d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + 0x0200u)); /* 0x14F404 addi.w #$200 */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 >= (int16_t)rd16(m, a5 + 0x1BACu)) { /* 0x14F408 */
        r->a[7] += 4u;                             /* 0x14F40C bge.w $14f41c */
        return;
    }
    f = (uint16_t)(rd16(m, a4 + 0x5Eu) | 0x4000u); /* 0x14F410 bfset $5e{1:1} */
    wr16(m, a4 + 0x005Eu, f);
    wr16(m, a4 + 0x005Eu, (uint16_t)(f | 0x2000u)); /* 0x14F416 bfset $5e{2:1} */
    r->a[7] += 4u;                                 /* 0x14F41C rts */
}

/* 0x14F2E0: visibility/pause front-end for the object at A4. */
static void s_14f2e0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t f;

    push_long(m, r, 0x14F2E4u);                    /* 0x14F2E0 bsr.w $14f392 */
    s_14f392(m, r);
    push_long(m, r, 0x14F2E8u);                    /* 0x14F2E4 bsr.w $14f3f8 */
    s_14f3f8(m, r);

    f = rd16(m, a4 + 0x005Eu);
    if ((f & 0x4000u) != 0u &&                     /* 0x14F2E8 bftst $5e{1:1} */
        (f & 0x2000u) != 0u) {                     /* 0x14F2F0 bftst $5e{2:1} */
        push_long(m, r, 0x14F2FEu);                /* 0x14F2FA bsr.w $14fa3c */
        s_14fa3c(m, r);
        wr32(m, a4 + 0x000Cu, 0x00003B96u);        /* 0x14F2FE move.l #$3b96,$c(a4) */
        r->a[0] = a4 + 0x34u;                      /* 0x14F306 lea.l $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);            /* 0x14F30A move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 1u);                 /* 0x14F30E move.w #$1,$44(a4) */
    }

    r->a[7] = sp + 4u;                             /* 0x14F314 rts */
}

int Ea_157C1C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00157C22u);                  /* 0x157C1C jsr $14f2e0.l */
    s_14f2e0(m, r);                                /* callee pops the return address */

    Ea_003AAC(m, r);                               /* 0x157C22 jmp $3aac.l (tail call) */
    return 0;
}
