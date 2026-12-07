/* ROM 0x15C3BA: step of the second sliding-door object at A4 (the door pair
 * that opens with 0x15C53A). It watches the door sprite block (+4, flags at
 * +0x10): bit 4/bit 6 mean the door reached its end pose, so it restarts the
 * anim step at 0x15C7D6 and clears the +0x56 delay; otherwise it ticks that
 * delay down. When the delay expires it stages the closed door through 0x393C,
 * adds the door speed (0x15033C) and restarts the anim at 0x15C266; it always
 * ends in 0x14F2E0 and the render step 0x3AAC. */
#include "ea_auto.h"

/* 0x15033C: add the per-door speed term to the A5+0x9A / A5-0x842 accumulator
 * (+0x62): ROM entry 0x783C[type-0x101], doubled when the floor tile under
 * the object is walkable (0x15039A) and when the sprite block has bit 7. */
static int Sub_15039A(const f3mem_t *m, f3regs_t *r);

static void Sub_15033C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, a1, d1;
    uint16_t d0;

    r->a[7] -= 8u;                                 /* 0x15033C movem.l d0/a1,-(a7) */
    wr32(m, r->a[7], r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    a0 = rd32(m, a4 + 0x04u);                      /* 0x150340 movea.l $4(a4),a0 */
    a1 = a5 - 0x0842u;                             /* 0x150344 lea -$842(a5),a1 */
    if ((rd8(m, a0 + 0x10u) & 0x20u) == 0u) {      /* 0x150348 btst.b #5,$10(a0) */
        if ((rd8(m, a0 + 0x10u) & 0x08u) != 0u)    /* 0x150350 btst.b #3,$10(a0) */
            a1 = a5 + 0x009Au;                     /* 0x150358 lea $9a(a5),a1 */
        a0 = 0x0000783Cu;                          /* 0x15035C lea $783C.l,a0 */
        d0 = rd16(m, a4 + 0x005Au);                /* 0x150362/0x150364 */
        d0 = (uint16_t)(d0 - 0x0101u);             /* 0x150368 subi.w #$101,d0 */
        d1 = rd32(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x15036C */
        d0 = rd16(m, a4 + 0x004Au);                /* 0x150370 move.w $4a(a4),d0 */
        push_long(m, r, a0);                       /* 0x150374 movem.l a0,-(a7) */
        push_long(m, r, 0x0015037Cu);              /* 0x150378 bsr $15039A */
        r->d[1] = d1;
        if (Sub_15039A(m, r))                      /* 0x150380 beq.b $150386 */
            d1 = d1 << 1;                          /* 0x150384 asl.l #1,d1 */
        a0 = rd32(m, r->a[7]);                     /* 0x15037C movem.l (a7)+,a0 */
        r->a[7] += 4u;
        if ((rd8(m, a0 + 0x10u) & 0x80u) != 0u)    /* 0x150386 btst.b #7,$10(a0) */
            d1 = d1 << 1;                          /* 0x15038E asl.l #1,d1 */
        wr32(m, a1 + 0x0062u,                      /* 0x150390 add.l d1,$62(a1) */
             rd32(m, a1 + 0x0062u) + d1);
        r->a[0] = a0;
        r->a[1] = a1;
        r->d[1] = d1;
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x150394 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;                                 /* 0x150398 rts */
}

/* 0x15039A: is the floor tile under D0.w (offset by A5+0x1BC6, read from the
 * map at A5+0x4A68) the walkable id 0xBBBB or 0x0B0B? Z set (D0 = 0) when yes. */
static int Sub_15039A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0;

    r->a[7] += 4u;                                 /* the callee's rts pops its frame */
    if (rd16(m, a5 + 0x3790u) != 0u) {             /* 0x15039A tst.w $3790(a5) */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x1503BE moveq #$ff,d0 */
        return 0;
    }
    a0 = a5 + 0x4A68u;                             /* 0x1503A2 lea $4a68(a5),a0 */
    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)); /* 0x1503A6 sub.w */
    r->a[0] = a0;
    if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u) == 0xBBBBu) { /* 0x1503AA */
        r->d[0] = 0u;                              /* 0x1503C2 moveq #0,d0 */
        return 1;
    }
    if (rd16(m, a0 + (uint32_t)(int32_t)(int16_t)d0 * 2u) == 0x0B0Bu) { /* 0x1503B4 */
        r->d[0] = 0u;
        return 1;
    }
    r->d[0] = 0xFFFFFFFFu;                         /* 0x1503BE moveq #$ff,d0 */
    return 0;
}



/* 0x0A6954: put the anim block at A4+4 back on the A5-0xAE8 free list. */
static void Sub_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                  /* 0x0A6954 move.l $4(a4),d0 */
    if (d0 != 0u) {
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
static void Sub_003B96(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4], 0u);                          /* 0x003B96 clr.l (a4) */
    r->a[7] += 4u;                                 /* 0x003B98 rts */
}

/* 0x0039F0: unlink the object at A4 from the A5-0x60E2 list, push its block
 * back onto the A5-0x60EE pool, release its anim block (0xA6954) and drop the
 * A5-0x60F0 object count. Only D1 is preserved. */
static void Sub_0039F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, a0;

    push_long(m, r, r->d[1]);                      /* 0x0039F0 movem.l d1,-(a7) */
    d0 = rd32(m, a4 + 0x34u);                      /* 0x0039F4 move.l $34(a4),d0 */
    if (d0 == 0u) {                                /* 0x0039F8 bne.b $3A0A */
        d0 = rd32(m, a4 + 0x38u);                  /* 0x0039FA move.l $38(a4),d0 */
        wr32(m, a5 - 0x60E6u, d0);                 /* 0x0039FE */
        if (d0 == 0u)                              /* 0x003A02 bne.b $3A12 */
            wr32(m, a5 - 0x60E2u, 0u);             /* 0x003A04 clr.l -$60e2(a5) */
    } else {
        a0 = d0;                                   /* 0x003A0A movea.l d0,a0 */
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));  /* 0x003A0C */
    }
    d0 = rd32(m, a4 + 0x38u);                      /* 0x003A12 move.l $38(a4),d0 */
    if (d0 != 0u) {                                /* 0x003A16 beq.b $3A22 */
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
        Sub_0A6954(m, r);
    }
    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u)); /* 0x003A40 */
    r->d[1] = rd32(m, r->a[7]);                    /* 0x003A44 movem.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x003A48 rts */
}

/* 0x15073C: if the object at A4+0xD6 carries a pointer, clear the long it
 * points at (drop the pending effect). D0-D2/A0-A1 are preserved. */
static void Sub_15073C(const f3mem_t *m, f3regs_t *r)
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

/* 0x14FA3C: release every child of A4 - drop the A4+0x40 pending effect
 * (0x15073C), then walk the A4+0x38 chain: each child whose +0x3C points back
 * at A4, that is still alive and whose +0x5E bit 0x0200 is set gets 0x14F41E
 * (which calls this routine again, kills it and frees it). */
static void Sub_14FA3C(const f3mem_t *m, f3regs_t *r);

static void Sub_14FA3C(const f3mem_t *m, f3regs_t *r);

/* 0x14F41E: kill and free the object passed at 4(SP) - release its own child
 * chain first (recursion), then 0x3B96 and 0x39F0. A4 and A6 are restored. */
static void Sub_14F41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t arg = rd32(m, r->a[7] + 4u);          /* 0x14F424 movea.l $8(a6),a4 */
    uint32_t a6 = r->a[6], a4 = r->a[4];

    push_long(m, r, a6);                           /* 0x14F41E link.w a6,#0 */
    r->a[6] = r->a[7];
    push_long(m, r, a4);                           /* 0x14F422 move.l a4,-(a7) */
    r->a[4] = arg;

    push_long(m, r, 0x14F42Eu);                    /* 0x14F428 jsr $14fa3c(pc) */
    Sub_14FA3C(m, r);
    push_long(m, r, 0x14F434u);                    /* 0x14F42E jsr $3b96.l */
    Sub_003B96(m, r);
    push_long(m, r, 0x14F43Au);                    /* 0x14F434 jsr $39f0.l */
    Sub_0039F0(m, r);

    r->a[4] = rd32(m, r->a[7]);                    /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[6] = rd32(m, r->a[7]);                    /* 0x14F43C unlk a6 */
    r->a[7] += 4u;
    r->a[7] = sp + 4u;                             /* 0x14F43E rts */
}

static void Sub_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd32(m, a4 + 0x40u) != 0u) {               /* 0x14FA3C tst.l $40(a4) */
        push_long(m, r, 0x14FA48u);                /* 0x14FA44 jsr $15073c(pc) */
        Sub_15073C(m, r);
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
        Sub_14F41E(m, r);
        r->a[7] += 4u;                             /* 0x14FA76 lea.l $4(a7),a7 */
        r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        r->a[0] = rd32(m, r->a[0] + 0x38u);        /* 0x14FA7E movea.l $38(a0),a0 */
    }
    r->a[7] = sp + 4u;                             /* 0x14FA84 rts */
}

/* 0x14F392: test the block at A4+8 against the screen box at A5-0x1BC4/0x1BC6
 * using the A4+0x46/+0x4A origin. Inside -> clear 0x4000 and set 0x2000 of
 * +0x5E, outside -> set 0x4000. */
static void Sub_14F392(const f3mem_t *m, f3regs_t *r)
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

/* 0x14F3F8: force the 0x4000/0x2000 flags on while the A5+0x1BD9 byte is set
 * or while A4+0xD2 + 0x200 is past the A5+0x1BAC edge. */
static void Sub_14F3F8(const f3mem_t *m, f3regs_t *r)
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

/* 0x14F2E0: visibility test - 0x14F392 checks the sprite block at +0x8
 * against the screen box at A5+0x1BC4/0x1BC6 (setting/clearing the +0x5E flags
 * 0x4000 "hidden" and 0x2000 "on screen"), 0x14F3F8 forces both while the
 * A5+0x1BD9 pause byte is set or the object sits past the A5+0x1BAC edge; when
 * both flags end up set the child chain of +0x38 is released (0x14FA3C) and
 * the object is armed with the teardown step 0x3B96 and a +0x44 delay of 1. */
static void Sub_14F2E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t f;

    push_long(m, r, 0x14F2E4u);                    /* 0x14F2E0 bsr.w $14f392 */
    Sub_14F392(m, r);
    push_long(m, r, 0x14F2E8u);                    /* 0x14F2E4 bsr.w $14f3f8 */
    Sub_14F3F8(m, r);

    f = rd16(m, a4 + 0x005Eu);
    if ((f & 0x4000u) != 0u &&                     /* 0x14F2E8 bftst $5e{1:1} */
        (f & 0x2000u) != 0u) {                     /* 0x14F2F0 bftst $5e{2:1} */
        push_long(m, r, 0x14F2FEu);                /* 0x14F2FA bsr.w $14fa3c */
        Sub_14FA3C(m, r);
        wr32(m, a4 + 0x000Cu, 0x00003B96u);        /* 0x14F2FE */
        r->a[0] = a4 + 0x0034u;                    /* 0x14F306 lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);            /* 0x14F30A move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 1u);                 /* 0x14F30E move.w #1,$44(a4) */
    }

    r->a[7] = sp + 4u;                             /* 0x14F314 rts */
}

int Ea_15C3BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    int z;

    if ((int16_t)rd16(m, a4 + 0x0096u) == 0) {     /* 0x15C3BA tst.w $96(a4) */
        z = 1;
        goto L15C40C;                              /* 0x15C3BE beq.w $15C40C */
    }
    r->a[0] = rd32(m, a4 + 0x0004u);               /* 0x15C3C2 movea.l $4(a4),a0 */
    if (r->a[0] == 0u) {                           /* 0x15C3C6 tst.l a0 */
        z = 1;
        goto L15C40C;
    }
    if ((int16_t)rd16(m, r->a[0] + 0x0010u) == 0) { /* 0x15C3CC tst.w $10(a0) */
        z = 1;
        goto L15C40C;
    }
    if ((rd8(m, r->a[0] + 0x0010u) & 0x10u) != 0u ||   /* 0x15C3D4 btst.b #4 */
        (rd8(m, r->a[0] + 0x0010u) & 0x40u) != 0u) {   /* 0x15C3DE btst.b #6 */
        wr32(m, a4 + 0x001Cu, 0x0015C7D6u);        /* 0x15C3F0 */
        r->a[0] = a4 + 0x0034u;                    /* 0x15C3F8 lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, r->a[0]);            /* 0x15C3FC */
        wr16(m, a4 + 0x0044u, 0u);                 /* 0x15C400 */
        wr16(m, a4 + 0x0056u, 0u);                 /* 0x15C404 */
        r->d[0] = 1u;                              /* 0x15C40A moveq #1,d0 */
        z = 0;
    } else {
        wr16(m, a4 + 0x0056u,                      /* 0x15C3E8 subq.w #1,$56(a4) */
             (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
        r->d[0] = 0u;                              /* 0x15C3EC moveq #0,d0 */
        z = 1;
    }

L15C40C:
    if (!z)
        goto L15C4A2;                              /* 0x15C40C bne.w $15C4A2 */

    if ((int16_t)rd16(m, a4 + 0x0056u) > 0)        /* 0x15C410 tst.w $56(a4) */
        goto L15C496;                              /* 0x15C414 bgt.w $15C496 */

    /* 0x15C418: closed door - frame plus three panels. */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));  /* 0x15C418 move.w $46(a4),d3 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));  /* 0x15C41C move.w $4a(a4),d1 */
    r->a[1] = rd32(m, a4 + 0x0008u);                     /* 0x15C420 movea.l $8(a4),a1 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[1]));       /* 0x15C424 move.w (a1),d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u)); /* 0x15C426 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] << 2)); /* 0x15C428 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[2]));

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C42C */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x011Du);
    push_long(m, r, 0x0015C440u);                  /* 0x15C43A jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C440 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x0123u);
    push_long(m, r, 0x0015C454u);                  /* 0x15C44E jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C454 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x0126u);
    push_long(m, r, 0x0015C468u);                  /* 0x15C462 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C468 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x0124u);
    push_long(m, r, 0x0015C47Cu);                  /* 0x15C476 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    push_long(m, r, 0x0015C482u);                  /* 0x15C47C jsr $15033C */
    Sub_15033C(m, r);
    wr32(m, a4 + 0x001Cu, 0x0015C266u);            /* 0x15C482 */
    r->a[0] = a4 + 0x0034u;                        /* 0x15C48A lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x15C48E */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x15C492 */

L15C496:
    push_long(m, r, 0x0015C49Cu);                  /* 0x15C496 jsr $14F2E0 */
    Sub_14F2E0(m, r);
    Ea_003AAC(m, r);                               /* 0x15C49C jmp $3AAC (tail) */
    return 0;

L15C4A2:
    /* 0x15C4A2: door sliding - six overlapping panels. */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));  /* 0x15C4A2 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));  /* 0x15C4A6 */
    r->a[1] = rd32(m, a4 + 0x0008u);                     /* 0x15C4AA */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[1]));       /* 0x15C4AE */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + 1u)); /* 0x15C4B0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] << 2)); /* 0x15C4B2 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - (uint16_t)r->d[2]));

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C4B6 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x011Du);
    push_long(m, r, 0x0015C4CAu);                  /* 0x15C4C4 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C4CA */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x0121u);
    push_long(m, r, 0x0015C4DEu);                  /* 0x15C4D8 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C4DE */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x0123u);
    push_long(m, r, 0x0015C4F2u);                  /* 0x15C4EC jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C4F2 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x0120u);
    push_long(m, r, 0x0015C506u);                  /* 0x15C500 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C506 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x0124u);
    push_long(m, r, 0x0015C51Au);                  /* 0x15C514 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    wr16(m, a5 - 0x60C6u, (uint16_t)r->d[3]);      /* 0x15C51A */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[1]);
    wr16(m, a5 - 0x60C2u, 0x0126u);
    push_long(m, r, 0x0015C52Eu);                  /* 0x15C528 jsr $393C */
    if (Ea_00393C(m, r) != 0) return -1;

    push_long(m, r, 0x0015C534u);                  /* 0x15C52E jsr $15033C */
    Sub_15033C(m, r);
    Ea_003AAC(m, r);                               /* 0x15C534 jmp $3AAC (tail) */
    return 0;
}
