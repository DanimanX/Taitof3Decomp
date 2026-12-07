/* ROM 0x15ADEA: draw one frame of the scripted object at A4: compute the screen
 * position from +0x46/+0x4A, the extent at *(A4+0xDA) and its sprite record,
 * queue two render records into the 0x409D00 pool (A5+0x1CF2 counters), advance
 * the 12-byte script at A4+0xDA (0x15AF06) and hand over to the object's own
 * handler chain: jmp 0x3AA0 -> (A4+0x14) -> (A4+0x18).
 *
 * The handler slots of the captured object hold 0x14F97C (which runs the linked
 * children's scripts through the 0x3B9A VM) and 0x15B03E (which retires the
 * object once A4+0x56 has run out), both ending in the object kernel 0x003AAC. */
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

static int h_3A9A(const f3mem_t *m, f3regs_t *r);
static int h_3AA0(const f3mem_t *m, f3regs_t *r);
static int h_3AA6(const f3mem_t *m, f3regs_t *r);
static int h_15B03E(const f3mem_t *m, f3regs_t *r);
static int h_14F97C(const f3mem_t *m, f3regs_t *r);
static int h_15CF32(const f3mem_t *m, f3regs_t *r);
static int h_14F348(const f3mem_t *m, f3regs_t *r);
static int h_15AD9A(const f3mem_t *m, f3regs_t *r);
static void h_0039F0(const f3mem_t *m, f3regs_t *r);
static void h_0A6954(const f3mem_t *m, f3regs_t *r);

/* 0x14FA3C: walk the chain at A4+0x38, releasing each node that points back at
 * A4, is live and has its bit 14 set (0x15073C clears its +0x40 pointer). */
static void h_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t p = rd32(m, r->a[4] + 0xD6u);

    if (p != 0u)                                 /* 0x150740 tst.l ; beq $15074e */
        wr32(m, p, 0u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                               /* 0x15075A rts */
}

static int h_14F41E(const f3mem_t *m, f3regs_t *r, uint32_t obj);
static int h_14FA0C(const f3mem_t *m, f3regs_t *r);

static int h_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    int ret = 0;

    if (rd32(m, a4 + 0x40u) != 0u) {             /* 0x14FA3C tst.l $40(a4) ; beq */
        push_long(m, r, 0x0014FA4Au);            /* 0x14FA44 jsr $15073c */
        h_15073C(m, r);
    }
    a0 = rd32(m, a4 + 0x38u);                    /* 0x14FA4A movea.l $38(a4),a0 */
    while (a0 != 0u) {
        uint32_t d0, a0s, a1s;
        int z;

        if (rd32(m, a0 + 0x3Cu) != a4)           /* 0x14FA54 cmpa.l $3c(a0),a4 */
            break;
        if (rd32(m, a0) == 0u)                   /* 0x14FA5C tst.l (a0) */
            break;
        if ((rd8(m, a0 + 0x5Fu) & 0x02u) == 0u)  /* 0x14FA62 bftst $5e(a0){14:1} */
            break;
        d0 = r->d[0];                            /* 0x14FA6C movem.l d0/a0-a1,-(a7) */
        a0s = r->a[0];
        a1s = r->a[1];
        push_long(m, r, 0x0014FA76u);            /* 0x14FA70/0x14FA72 jsr $14f41e */
        z = h_14F41E(m, r, a0);
        r->d[0] = d0;                            /* 0x14FA7A movem.l (a7)+,d0/a0-a1 */
        r->a[0] = a0s;
        r->a[1] = a1s;
        if (z < 0) {
            ret = -1;
            break;
        }
        a0 = rd32(m, a0 + 0x38u);                /* 0x14FA7E movea.l $38(a0),a0 */
    }
    r->a[7] += 4u;                               /* 0x14FA84 rts */
    return ret;
}

/* 0x14F41E: re-enter 0x14FA3C, 0x003B96 and 0x0039F0 with A4 = the linked
 * object at 0x8(A6); A4 is restored afterwards. */
static int h_14F41E(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    uint32_t a4_save = r->a[4];
    int z;

    r->a[4] = obj;                               /* 0x14F424 movea.l $8(a6),a4 */
    z = h_14FA3C(m, r);                          /* 0x14F428 bsr.w $14fa3c */
    if (z < 0) {
        r->a[4] = a4_save;
        return -1;
    }
    push_long(m, r, 0x0014F42Eu);                /* 0x14F42E jsr $3b96.l */
    if (Ea_003B96(m, r) < 0) {
        r->a[4] = a4_save;
        r->a[7] += 4u;                           /* 0x14F43E rts */
        return -1;
    }
    push_long(m, r, 0x0014F434u);                /* 0x14F434 jsr $39f0.l */
    h_0039F0(m, r);
    r->a[4] = a4_save;                           /* 0x14F43A move.l (a7)+,a4 */
    r->a[7] += 4u;                               /* 0x14F43E rts */
    return 0;
}

/* 0x0039F0: unlink A4 from the list heads at A5-0x60E6 / A5-0x60EE, queue it
 * on the free list and release its pending object. D1 is saved. */
static void h_0039F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1 = r->d[1];
    uint32_t a0;

    d0 = rd32(m, a4 + 0x34u);                    /* 0x0039F4 move.l $34(a4),d0 */
    if (d0 != 0u) {                              /* 0x0039F8 bne.b $3a0a */
        a0 = d0;
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u)); /* 0x003A0C */
    } else {
        d0 = rd32(m, a4 + 0x38u);                /* 0x0039FA */
        wr32(m, a5 - 0x60E6u, d0);               /* 0x0039FE */
        if (d0 == 0u)                            /* 0x003A02 bne.b $3a12 */
            wr32(m, a5 - 0x60E2u, 0u);           /* 0x003A04 clr.l */
    }
    d0 = rd32(m, a4 + 0x38u);                    /* 0x003A12 */
    if (d0 != 0u) {                              /* 0x003A16 beq.b $3a22 */
        a0 = d0;
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u)); /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u)); /* 0x003A22 */
    }
    a0 = rd32(m, a5 - 0x60EEu);                  /* 0x003A28 movea.l -$60ee(a5),a0 */
    a0 -= 4u;                                    /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a0, a4);
    wr32(m, a5 - 0x60EEu, a0);                   /* 0x003A2E */
    if (rd32(m, a4 + 0x04u) != 0u) {             /* 0x003A32 tst.l ; beq $3a40 */
        push_long(m, r, 0x00003A40u);            /* 0x003A3A jsr $a6954.l */
        h_0A6954(m, r);
    }
    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u)); /* 0x003A40 */
    r->d[0] = d0;                                /* 0x003A44 movem.l (a7)+,d1 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x003A48 rts */
}

/* 0x0A6954: push the pending object pointer at A4+0x04 onto the free list at
 * A5-0xAE8 and clear its live byte. */
static void h_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);           /* 0x0A6954 move.l $4(a4),d0 */
    uint32_t a0, a1;

    if (d0 == 0u) {                              /* 0x0A6958 beq.b $a6974 */
        r->a[7] += 4u;                           /* 0x0A6974 rts */
        return;
    }
    a1 = d0;
    a0 = rd32(m, a5 - 0xAE8u);                   /* 0x0A695C movea.l -$ae8(a5),a0 */
    a0 -= 4u;                                    /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a0, a1);
    wr32(m, a5 - 0xAE8u, a0);                    /* 0x0A6962 */
    wr8(m, a1 + 0x13u, 0u);                      /* 0x0A6966 move.b #$0,$13(a1) */
    wr32(m, a4 + 0x04u, 0u);                     /* 0x0A696C move.l #$0,$4(a4) */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                               /* 0x0A6974 rts */
}

/* 0x15AF5A: restart the object's 12-byte script at 0x15AF7A. */
static void h_15AF5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = 0x0015AF7Au;                   /* 0x15AF5A lea.l $15af7a(pc),a0 */

    wr32(m, a4 + 0xDAu, a0);                     /* 0x15AF5E move.l a0,$da(a4) */
    wr16(m, a4 + 0xD8u, rd16(m, a0 + 2u));       /* 0x15AF62 move.w $2(a0),$d8(a4) */
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x15AF68 rts */
}

/* 0x15AF06: count the 12-byte script entry A4+0xDA down; when it expires step
 * to the next entry, reload A4+0xD8 and, at the -1 terminator, restart. */
static void h_15AF06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    wr16(m, a4 + 0xD8u, (uint16_t)(rd16(m, a4 + 0xD8u) - 1u)); /* 0x15AF06 subi.w */
    if ((uint16_t)rd16(m, a4 + 0xD8u) != 0u) {   /* 0x15AF0C bne.w $15af28 */
        r->a[7] += 4u;                           /* 0x15AF28 rts */
        return;
    }
    wr32(m, a4 + 0xDAu, rd32(m, a4 + 0xDAu) + 0x0Cu); /* 0x15AF10 addi.l #$c */
    a0 = rd32(m, a4 + 0xDAu);                    /* 0x15AF18 movea.l $da(a4),a0 */
    if ((int16_t)rd16(m, a0) < 0) {              /* 0x15AF1C tst.w (a0) ; bmi */
        push_long(m, r, 0x0015AF2Eu);            /* 0x15AF2A bsr.w $15af5a */
        h_15AF5A(m, r);
        r->a[7] += 4u;                           /* 0x15AF2E rts */
        return;
    }
    wr16(m, a4 + 0xD8u, rd16(m, a0 + 2u));       /* 0x15AF22 move.w $2(a0),$d8(a4) */
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x15AF28 rts */
}

/* 0x3DC4: a script argument of 0x3B96 also arms the hold counter. */
static uint32_t h_3DC4(const f3mem_t *m, f3regs_t *r, uint32_t d0)
{
    if (d0 == 0x00003B96u)                       /* 0x3DC4 cmpi.l #$3b96,d0 */
        wr16(m, r->a[4] + 0x44u, 1u);            /* 0x3DCC move.w #$1,$44(a4) */
    r->a[7] += 4u;                               /* 0x3DD2 rts */
    return d0;
}

/* 0x3B9A: interpret one word opcode of the script at A3. Returns 0 (the opcode
 * ran and 0x3DBE stored A3 back into A4+0x1C) or -1 for an opcode this draft
 * does not translate. */
static int h_3B9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint32_t d0;
    int z = 0;

    d0 = rd16(m, a3);                            /* 0x3B9A move.w (a3)+,d0 */
    a3 += 2u;
    switch (d0) {
    case 0u:                                     /* 0x3BD6: jsr (a3)+ */
        r->a[3] = a3;
        d0 = rd32(m, a3);
        a3 += 4u;
        wr32(m, a4 + 0x1Cu, a3);                 /* 0x3BD8 move.l a3,$1c(a4) */
        r->a[3] = a3;
        if (d0 != 0x0015CF32u)                   /* 0x3BDC jsr (a0) */
            return -1;
        push_long(m, r, 0x00003BDEu);
        z = h_15CF32(m, r);
        r->a[4] = a4;
        a3 = rd32(m, a4 + 0x1Cu);                 /* 0x3BDE movea.l $1c(a4),a3 */
        break;
    case 1u:                                     /* 0x3BE6: A4+0x0C = (a3)+ */
        d0 = rd32(m, a3);
        a3 += 4u;
        push_long(m, r, 0x0u);                   /* bsr.w $3dc4 */
        d0 = h_3DC4(m, r, d0);
        wr32(m, a4 + 0x0Cu, d0);
        break;
    case 2u:                                     /* 0x3BF4: A4+0x10 */
        d0 = rd32(m, a3);
        a3 += 4u;
        push_long(m, r, 0x0u);                   /* bsr.w $3dc4 */
        d0 = h_3DC4(m, r, d0);
        wr32(m, a4 + 0x10u, d0);
        break;
    case 3u:                                     /* 0x3C02: A4+0x14 */
        d0 = rd32(m, a3);
        a3 += 4u;
        push_long(m, r, 0x0u);                   /* bsr.w $3dc4 */
        d0 = h_3DC4(m, r, d0);
        wr32(m, a4 + 0x14u, d0);
        break;
    case 4u:                                     /* 0x3C10: A4+0x18 */
        d0 = rd32(m, a3);
        a3 += 4u;
        push_long(m, r, 0x0u);                   /* bsr.w $3dc4 */
        d0 = h_3DC4(m, r, d0);
        wr32(m, a4 + 0x18u, d0);
        break;
    case 5u:                                     /* 0x3C1E: jump to *(a3) */
        a3 = rd32(m, a3);
        break;
    case 6u:                                     /* 0x3C24: extent +0x70..0x74 */
        wr16(m, a4 + 0x70u, rd16(m, a3)); a3 += 2u;
        wr16(m, a4 + 0x72u, rd16(m, a3)); a3 += 2u;
        wr16(m, a4 + 0x74u, rd16(m, a3)); a3 += 2u;
        break;
    case 7u:                                     /* 0x3C34: sprite id +0x96 */
        wr16(m, a4 + 0x96u, rd16(m, a3)); a3 += 2u;
        a3 += 2u;
        break;
    case 8u:                                     /* 0x3C3E: extent +0x76/+0x78 */
        wr16(m, a4 + 0x76u, rd16(m, a3)); a3 += 2u;
        wr16(m, a4 + 0x78u, rd16(m, a3)); a3 += 2u;
        break;
    case 9u:                                     /* 0x3C4A: push a3, jump to d0 */
        d0 = rd32(m, a3);
        a3 += 4u;
        {
            uint32_t a0 = rd32(m, a4 + 0x20u);

            wr32(m, a0 - 4u, a3);                /* 0x3C50 move.l a3,-(a0) */
            wr32(m, a4 + 0x20u, a0 - 4u);        /* 0x3C52 */
        }
        a3 = d0;                                 /* 0x3C56 movea.l d0,a3 */
        break;
    case 10u:                                    /* 0x3C5C: return */
        {
            uint32_t a0 = rd32(m, a4 + 0x20u);

            a3 = rd32(m, a0);                    /* 0x3C60 movea.l (a0)+,a3 */
            wr32(m, a0, 0u);                     /* 0x3C62 clr.l -$4(a0) */
            wr32(m, a4 + 0x20u, a0 + 4u);        /* 0x3C66 */
        }
        break;
    case 11u:                                    /* 0x3C6E: hold + sprite block */
        wr16(m, a4 + 0x44u, rd16(m, a3)); a3 += 2u;  /* 0x3C6E */
        a3 += 2u;                                /* 0x3C72 addq.w #$2,a3 */
        wr32(m, a4 + 0x08u, rd32(m, a3)); a3 += 4u;  /* 0x3C74 move.l (a3)+,$8(a4) */
        break;
    default:
        return -1;
    }
    wr32(m, a4 + 0x1Cu, a3);                     /* 0x3DBE move.l a3,$1c(a4) */
    r->a[3] = a3;
    r->a[7] += 4u;                               /* 0x3DC2 rts */
    return z < 0 ? -1 : 0;
}

/* 0x3A7A: the object's script loop - run opcodes while A4+0x44 is zero, then
 * drop the hold counter and jump through the A4+0x0C handler. */
static int h_3A7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int z;

    r->a[3] = rd32(m, a4 + 0x1Cu);               /* 0x003A7A movea.l $1c(a4),a3 */
    if ((int16_t)rd16(m, a4 + 0x44u) == 0) {     /* 0x003A7E tst.w ; bne $3a90 */
        while ((int16_t)rd16(m, a4 + 0x44u) <= 0) {   /* 0x003A84 tst.w ; bgt */
            push_long(m, r, 0x003A8Eu);          /* 0x003A8A bsr.w $3b9a */
            z = h_3B9A(m, r);
            if (z < 0)
                return -1;
        }
    }
    wr16(m, a4 + 0x44u, (uint16_t)(rd16(m, a4 + 0x44u) - 1u)); /* 0x003A90 subq.w */
    /* 0x003A94 movea.l $0c(a4),a0 ; 0x003A98 jmp (a0) */
    r->a[0] = rd32(m, a4 + 0x0Cu);
    switch (r->a[0]) {
    case 0x0015CF32u: return h_15CF32(m, r);
    default: return -1;
    }
}

/* 0x15CF32: adopt the parent's screen position and continue in its handler. */
static int h_15CF32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x3Cu);           /* 0x15CF32 movea.l $3c(a4),a0 */

    wr16(m, a4 + 0x46u, rd16(m, a0 + 0x46u));    /* 0x15CF36 */
    wr16(m, a4 + 0x4Au, rd16(m, a0 + 0x4Au));    /* 0x15CF3C */
    r->a[0] = a0;
    return h_3A9A(m, r);                         /* 0x15CF42 jmp $3a9a.l */
}

/* 0x14F97C: run the linked child scripts, then the A4+0x18 handler. */
static int h_14F97C(const f3mem_t *m, f3regs_t *r)
{
    int z = h_14FA0C(m, r);                      /* 0x14F97C jsr $14fa0c.l */

    if (z < 0)
        return -1;
    return h_3AA6(m, r);                         /* 0x14F982 jmp $3aa6.l */
}

/* 0x14FA0C: for each node of the chain at A4+0x38 that belongs to A4, call its
 * step hook (A0 = the node's *(A0), i.e. 0x3A7A). */
static int h_14FA0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[4] + 0x38u);      /* 0x14FA0C movea.l $38(a4),a0 */

    for (;;) {
        uint32_t a4s = r->a[4];
        uint32_t call, pushed, node;

        if (a0 == 0u)                            /* 0x14FA10 tst.l a0 ; beq */
            break;
        if (rd32(m, a0 + 0x3Cu) != a4s)          /* 0x14FA16 cmpa.l $3c(a0),a4 */
            break;
        if (rd32(m, a0) == 0u)                   /* 0x14FA1E tst.l (a0) ; beq $14fa34 */
            goto next;
        node = a0;
        r->a[4] = node;                          /* 0x14FA24 exg.l a0,a4 */
        pushed = a4s;                            /* 0x14FA26 movem.l a0,-(a7) */
        call = rd32(m, node);                    /* 0x14FA2A movea.l (a4),a6 */
        {
            int z;

            if (call != 0x00003A7Au)             /* 0x14FA2C jsr (a6) */
                return -1;
            push_long(m, r, 0x0014FA2Eu);
            z = h_3A7A(m, r);
            if (z < 0)
                return -1;
        }
        r->a[4] = pushed;                        /* 0x14FA2E movem.l (a7)+,a0 */
        a0 = node;                               /* 0x14FA32 exg.l a0,a4 */
    next:
        a0 = rd32(m, a0 + 0x38u);                /* 0x14FA34 movea.l $38(a0),a0 */
    }
    return 0;                                    /* 0x14FA3A rts */
}

/* 0x3AA6: jmp ([$18,a4]) */
static int h_3AA6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[4] + 0x18u);         /* 0x003AA6 movea.l $18(a4),a0 */
    switch (r->a[0]) {
    case 0x00003AACu: return Ea_003AAC(m, r);
    case 0x0015B03Eu: return h_15B03E(m, r);
    default: return -1;
    }
}

/* 0x3AA0: jmp ([$14,a4]) */
static int h_3AA0(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[4] + 0x14u);         /* 0x003AA0 movea.l $14(a4),a0 */
    switch (r->a[0]) {
    case 0x00003AA6u: return h_3AA6(m, r);
    case 0x0014F97Cu: return h_14F97C(m, r);
    default: return -1;
    }
}

/* 0x3A9A: jmp ([$10,a4]) */
static int h_3A9A(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = rd32(m, r->a[4] + 0x10u);         /* 0x003A9A movea.l $10(a4),a0 */
    switch (r->a[0]) {
    case 0x00003AA0u: return h_3AA0(m, r);
    default: return -1;
    }
}

/* 0x15AD9A: per-state pre-hook dispatch (all 8 table entries share 0x15ADC6,
 * which calls 0x0BF810 - not translated here). */
static int h_15AD9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd16(m, a4 + 0x5Au);           /* 0x15AD9A move.w $5a(a4),d0 */
    uint32_t d1;

    d0 = (uint16_t)(d0 - 0x141u);                /* 0x15AD9E subi.w #$141 */
    d1 = rd16(m, 0x0015ADAEu + s16((uint16_t)d0) * 2u); /* 0x15ADA2 */
    if (0x0015ADAEu + d1 != 0x0015ADC6u)         /* 0x15ADAA jmp $15adae(pc,d1.w) */
        return -1;
    /* 0x15ADC6: push.word d0 ; push.long $d4(a4) ; jsr $0bf810 ; a7 += 6 */
    r->a[7] += 4u;                               /* 0x15ADC6's rts */
    return -1;                                   /* 0x0BF810 is not translated */
}

/* 0x14F348: screen-bounds test; out of range it switches A4 to handler 0x3B96
 * with sub-state A4+0x34 and returns -1. */
static int h_14F348(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0;

    d0 = rd16(m, a4 + 0x46u);                    /* 0x14F348 move.w $46(a4),d0 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u)); /* 0x14F34C sub.w */
    /* 0x14F350 cmp2.w $14f38a(pc),d0: bounds 0xFFF0..0x0150 */
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFFF0 || (int16_t)(uint16_t)d0 > 0x0150)
        goto out;
    d0 = rd16(m, a4 + 0x4Au);                    /* 0x14F358 */
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC6u)); /* 0x14F35C */
    /* 0x14F360 cmp2.w $14f38e(pc),d0: bounds 0xFFF0..0x00EF */
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFFF0 || (int16_t)(uint16_t)d0 > 0x00EF)
        goto out;
    r->d[0] &= 0xFFFF0000u;                      /* 0x14F368 moveq #$0,d0 */
    return 0;                                    /* 0x14F36A rts */
out:
    push_long(m, r, 0x0014F370u);                /* 0x14F36C bsr.w $14fa3c */
    if (h_14FA3C(m, r) < 0) {
        r->a[7] += 4u;
        return -1;
    }
    wr32(m, a4 + 0x0Cu, 0x00003B96u);            /* 0x14F370 move.l #$3b96,$c(a4) */
    wr32(m, a4 + 0x20u, a4 + 0x34u);             /* 0x14F378/0x14F37C */
    wr16(m, a4 + 0x44u, 1u);                     /* 0x14F380 move.w #$1,$44(a4) */
    r->d[0] = 0xFFFFFFFFu;                       /* 0x14F386 moveq #$ff,d0 */
    r->a[7] += 4u;                               /* 0x14F388 rts */
    return 0;
}

/* 0x15B03E: pending-object ownership step; with A4+0x56 exhausted it retires the
 * object and installs the next script from the 0x15B07E table. */
static int h_15B03E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    if ((int16_t)rd16(m, a4 + 0x56u) <= 0) {     /* 0x15B03E tst.w ; bgt $15b072 */
        push_long(m, r, 0x0015B04Au);            /* 0x15B044 jsr $14fa3c */
        if (h_14FA3C(m, r) < 0)
            return -1;
        push_long(m, r, 0x0015B04Eu);            /* 0x15B04A bsr.w $15ad9a */
        if (h_15AD9A(m, r) < 0)
            return -1;
        d0 = rd16(m, a4 + 0x5Au);                /* 0x15B04E move.w $5a(a4),d0 */
        d0 = (uint16_t)(d0 - 0x141u);            /* 0x15B052 subi.w #$141 */
        wr32(m, a4 + 0x1Cu, rd32(m, 0x0015B07Eu + s16((uint16_t)d0) * 4u)); /* 0x15B056 */
        wr32(m, a4 + 0x20u, a4 + 0x34u);         /* 0x15B060/0x15B064 */
        wr16(m, a4 + 0x44u, 0u);                 /* 0x15B068 clr.w $44(a4) */
        return Ea_003AAC(m, r);                  /* 0x15B06C jmp $3aac.l */
    }
    push_long(m, r, 0x0015B078u);                /* 0x15B072 jsr $14f348 */
    if (h_14F348(m, r) < 0)
        return -1;
    return Ea_003AAC(m, r);                      /* 0x15B078 jmp $3aac.l */
}

static int ea_15adea_body(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1, d3, d4, d5;
    uint32_t a0, a3;

    /* 0x15ADEA..0x15ADFC: screen position from +0x46/+0x4A and the sheet offset */
    d0 = rd16(m, a4 + 0x46u);
    d0 = (uint16_t)(d0 - rd16(m, a5 + 0x1BC4u));
    d0 = (uint16_t)(d0 - 4u);                    /* 0x15ADF2 subq.w #$4,d0 */
    d1 = rd16(m, a4 + 0x4Au);
    d1 = (uint16_t)(d1 - rd16(m, a5 + 0x1BC6u));
    d1 = (uint16_t)(d1 - 0x12u);                 /* 0x15ADFC subi.w #$12,d1 */
    a0 = rd32(m, a4 + 0xDAu);                    /* 0x15AE00 movea.l $da(a4),a0 */
    d3 = rd16(m, a0);                            /* 0x15AE04 move.w (a0),d3 */
    d5 = rd16(m, a0 + 4u);                       /* 0x15AE06 move.w $4(a0),d5 */
    d4 = rd16(m, a0 + 6u);                       /* 0x15AE0A move.w $6(a0),d4 */
    d0 = (uint16_t)(d0 + d5);                    /* 0x15AE0E add.w d5,d0 */
    d1 = (uint16_t)(d1 + d4);                    /* 0x15AE10 add.w d4,d1 */
    a0 = rd32(m, a0 + 8u);                       /* 0x15AE12 movea.l $8(a0),a0 */

    /* 0x15AE16 tst.w $1cf2(a5) ; beq.b $15ae38 */
    if ((int16_t)rd16(m, a5 + 0x1CF2u) != 0) {
        a3 = rd32(m, a5 + 0x1D04u);              /* 0x15AE1C movea.l $1d04(a5),a3 */
        wr16(m, a3 - 2u, 0u);                    /* 0x15AE20 clr.w -(a3) */
        wr16(m, a3 - 4u, 0u);                    /* 0x15AE22 */
        wr16(m, a3 - 6u, (uint16_t)r->d[2]);     /* 0x15AE24 move.w d2,-(a3) */
        wr16(m, a3 - 8u, (uint16_t)d1);          /* 0x15AE26 */
        wr16(m, a3 - 10u, (uint16_t)d0);         /* 0x15AE28 */
        wr16(m, a3 - 12u, 0u);                   /* 0x15AE2A */
        wr16(m, a3 - 14u, (uint16_t)d3);         /* 0x15AE2C move.w d3,-(a3) */
        wr32(m, a3 - 18u, a0);                   /* 0x15AE2E move.l a0,-(a3) */
        a3 -= 18u;
        wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u)); /* 0x15AE30 */
        wr32(m, a5 + 0x1D04u, a3);               /* 0x15AE34 move.l a3,$1d04(a5) */
        r->a[3] = a3;
    }
    d0 = (uint16_t)(d0 - d5);                    /* 0x15AE38 sub.w d5,d0 */
    d1 = (uint16_t)(d1 - d4);                    /* 0x15AE3A sub.w d4,d1 */
    /* 0x15AE3C tst.w $1cf2(a5) ; beq.b $15ae64 */
    if ((int16_t)rd16(m, a5 + 0x1CF2u) != 0) {
        a3 = rd32(m, a5 + 0x1D04u);              /* 0x15AE42 movea.l $1d04(a5),a3 */
        wr16(m, a3 - 2u, 0u);                    /* 0x15AE46 clr.w -(a3) */
        wr16(m, a3 - 4u, 0u);                    /* 0x15AE48 */
        wr16(m, a3 - 6u, 0x0048u);               /* 0x15AE4A move.w #$48,-(a3) */
        wr16(m, a3 - 8u, (uint16_t)d1);          /* 0x15AE4E */
        wr16(m, a3 - 10u, (uint16_t)d0);         /* 0x15AE50 */
        wr16(m, a3 - 12u, 0u);                   /* 0x15AE52 */
        wr16(m, a3 - 14u, 0u);                   /* 0x15AE56 */
        wr32(m, a3 - 18u, a0);                   /* 0x15AE5A move.l a0,-(a3) */
        a3 -= 18u;
        wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u)); /* 0x15AE5C */
        wr32(m, a5 + 0x1D04u, a3);               /* 0x15AE60 */
        r->a[3] = a3;
    }

    push_long(m, r, 0x0015AE68u);                /* 0x15AE64 bsr.w $15af06 */
    h_15AF06(m, r);
    r->d[0] = wset(r->d[0], (uint16_t)d0);
    r->d[1] = wset(r->d[1], (uint16_t)d1);
    r->d[3] = wset(r->d[3], (uint16_t)d3);
    r->d[4] = wset(r->d[4], (uint16_t)d4);
    r->d[5] = wset(r->d[5], (uint16_t)d5);
    r->a[0] = a0;
    return h_3AA0(m, r);                         /* 0x15AE68 jmp $3aa0.l */
}

/* 0x15ADEA leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_15ADEA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_15adea_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
