/* ROM 0x14FA0C: run the child task chained at A4+0x38 - for every node whose
 * +0x3C parent back-pointer is A4 and whose (A0) entry point is set, swap A4/A0
 * around the indirect call and step to the next node; the chain ends at the
 * first node with a null entry or a different parent.
 *
 * The entry point is a scripted task: its (A0) vector is the bytecode runner
 * 0x003A7A, which pumps script opcodes through 0x003B9A until the +0x44 wait
 * counter goes positive, then jumps through the +0xC slot. That jump and the
 * +0x10/+0x14/+0x18 thunk chain it reaches are emulated here for the targets
 * this port has (0x0015CF32 -> 0x003A9A -> 0x003AA0 -> 0x003AA6 -> 0x003AAC). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

static int Sub_3B9A(const f3mem_t *m, f3regs_t *r);
static int Sub_3A7A(const f3mem_t *m, f3regs_t *r);
static int Sub_15CF32(const f3mem_t *m, f3regs_t *r);
static int Sub_Jmp(const f3mem_t *m, f3regs_t *r, uint32_t target);

/* 0x003DC4: a script "set handler" opcode that names the stop vector 0x003B96
 * arms the task's +0x44 wait counter instead. */
static void Sub_3DC4(const f3mem_t *m, uint32_t a4, uint32_t d0)
{
    if (d0 == 0x00003B96u)                           /* 0x003DC4 cmpi.l #$3b96,d0 */
        wr16(m, a4 + 0x44u, 1u);                     /* 0x003DCC move.w #$1,$44(a4) */
}

/* 0x003B9A: run one opcode of the task script at A3. The opcode word selects a
 * handler offset from the word table at 0x003BA6; the handler leaves A3 on the
 * next opcode and 0x003DBE stores it back to A4+0x1C. */
static int Sub_3B9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], a0;
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t op = rd16(m, a3);                       /* 0x003B9A move.w (a3)+,d0 */
    uint16_t idx = (uint16_t)(op + op);              /* 0x003B9C add.w d0,d0 */
    uint16_t off;                                    /* 0x003B9E move.w $3ba6(pc,d0.w),d0 */
    uint32_t target;

    a3 += 2u;
    off = rd16(m, 0x003BA6u + (uint32_t)(int32_t)(int16_t)idx);
    target = 0x003BA6u + (uint32_t)(int32_t)(int16_t)off; /* 0x003BA2 jmp $3ba6(pc,d0.w) */

    switch (target) {
    case 0x003BE6:                                   /* 1: A4+0x0C = handler */
        d0 = rd32(m, a3);
        a3 += 4u;
        Sub_3DC4(m, a4, d0);
        wr32(m, a4 + 0x000Cu, d0);
        break;
    case 0x003BF4:                                   /* 2: A4+0x10 = handler */
        d0 = rd32(m, a3);
        a3 += 4u;
        Sub_3DC4(m, a4, d0);
        wr32(m, a4 + 0x0010u, d0);
        break;
    case 0x003C02:                                   /* 3: A4+0x14 = handler */
        d0 = rd32(m, a3);
        a3 += 4u;
        Sub_3DC4(m, a4, d0);
        wr32(m, a4 + 0x0014u, d0);
        break;
    case 0x003C10:                                   /* 4: A4+0x18 = handler */
        d0 = rd32(m, a3);
        a3 += 4u;
        Sub_3DC4(m, a4, d0);
        wr32(m, a4 + 0x0018u, d0);
        break;
    case 0x003C1E:                                   /* 5: a3 = long (a3) */
        a3 = rd32(m, a3);
        break;
    case 0x003C24:                                   /* 6: box +0x70..+0x74 */
        wr16(m, a4 + 0x0070u, rd16(m, a3));
        wr16(m, a4 + 0x0072u, rd16(m, a3 + 2u));
        wr16(m, a4 + 0x0074u, rd16(m, a3 + 4u));
        a3 += 6u;
        break;
    case 0x003C34:                                   /* 7: sprite word + skip */
        wr16(m, a4 + 0x0096u, rd16(m, a3));
        a3 += 4u;
        break;
    case 0x003C3E:                                   /* 8: size +0x76/+0x78 */
        wr16(m, a4 + 0x0076u, rd16(m, a3));
        wr16(m, a4 + 0x0078u, rd16(m, a3 + 2u));
        a3 += 4u;
        break;
    case 0x003C4A:                                   /* 9: push script return */
        d0 = rd32(m, a3);
        a3 += 4u;
        a0 = rd32(m, a4 + 0x0020u);
        a0 -= 4u;
        wr32(m, a0, a3);
        wr32(m, a4 + 0x0020u, a0);
        a3 = d0;
        r->a[0] = a0;
        break;
    case 0x003C5C:                                   /* 10: pop script return */
        a0 = rd32(m, a4 + 0x0020u);
        a3 = rd32(m, a0);
        a0 += 4u;
        wr32(m, a0 - 4u, 0u);
        wr32(m, a4 + 0x0020u, a0);
        r->a[0] = a0;
        break;
    case 0x003C6E:                                   /* 11: wait + +8 pointer */
        wr16(m, a4 + 0x0044u, rd16(m, a3));
        a3 += 4u;
        wr32(m, a4 + 0x0008u, rd32(m, a3));
        a3 += 4u;
        break;
    case 0x003C7C:                                   /* 15: +0x86..+0x8A */
        wr16(m, a4 + 0x0086u, rd16(m, a3));
        wr16(m, a4 + 0x0088u, rd16(m, a3 + 2u));
        wr16(m, a4 + 0x008Au, rd16(m, a3 + 4u));
        a3 += 6u;
        break;
    case 0x003CDE:                                   /* 19: nudge the origin */
        d0 = rd16(m, a3);
        d1 = rd16(m, a3 + 2u);
        a3 += 4u;
        if ((int16_t)rd16(m, a4 + 0x00ACu) != 0)     /* 0x003CE2 tst.w $ac(a4) */
            d0 = wset(d0, (uint16_t)d1);             /* 0x003CE8 move.w d1,d0 */
        wr16(m, a4 + 0x0046u, (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)d0));
        d0 = wset(d0, rd16(m, a3));
        a3 += 2u;
        wr16(m, a4 + 0x004Au, (uint16_t)(rd16(m, a4 + 0x004Au) + (uint16_t)d0));
        break;
    case 0x003CF8:                                   /* 20: +0x7A..+0x7E */
        wr16(m, a4 + 0x007Au, rd16(m, a3));
        wr16(m, a4 + 0x007Cu, rd16(m, a3 + 2u));
        wr16(m, a4 + 0x007Eu, rd16(m, a3 + 4u));
        a3 += 6u;
        break;
    case 0x003D08:                                   /* 21: +0x80/+0x82 */
        wr16(m, a4 + 0x0080u, rd16(m, a3));
        wr16(m, a4 + 0x0082u, rd16(m, a3 + 2u));
        a3 += 4u;
        break;
    case 0x003D14:                                   /* 22: translated handler */
        push_long(m, r, 0x003A8Eu);                  /* the bsr slot it returns through */
        r->a[3] = a3;
        r->a[4] = a4;
        (void)Ea_003D14(m, r);
        return 0;
    case 0x003D68:                                   /* 23: translated handler */
        push_long(m, r, 0x003A8Eu);
        r->a[3] = a3;
        r->a[4] = a4;
        (void)Ea_003D68(m, r);
        return 0;
    default:
        /* 0: jsr (a3)+ script call, 17: sound (0x150B26 / 0xBDE8C), and the
         * 0xFFFF gap entries: no translated target on this path. */
        return -1;
    }

    wr32(m, a4 + 0x001Cu, a3);                       /* 0x003DBE move.l a3,$1c(a4) */
    r->a[3] = a3;
    r->d[0] = d0;
    r->d[1] = d1;
    return 0;
}

/* jmp (An) targets of the task-entry thunk chain 0x003A9A / 0x003AA0 / 0x003AA6
 * and the two task bodies this port can follow. */
static int Sub_Jmp(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    uint32_t a4 = r->a[4];

    switch (target) {
    case 0x003A9A:                                   /* a0 = $10(a4) ; jmp (a0) */
        r->a[0] = 0x003A9Au;
        return Sub_Jmp(m, r, rd32(m, a4 + 0x0010u));
    case 0x003AA0:                                   /* a0 = $14(a4) ; jmp (a0) */
        r->a[0] = 0x003AA0u;
        return Sub_Jmp(m, r, rd32(m, a4 + 0x0014u));
    case 0x003AA6:                                   /* a0 = $18(a4) ; jmp (a0) */
        r->a[0] = 0x003AA6u;
        return Sub_Jmp(m, r, rd32(m, a4 + 0x0018u));
    case 0x003AAC:                                   /* translated task step */
        r->a[0] = 0x003AACu;
        (void)Ea_003AAC(m, r);
        return 0;
    case 0x003B96:                                   /* clear (a4), then rts */
        r->a[0] = 0x003B96u;
        (void)Ea_003B96(m, r);
        return 0;
    case 0x0015CF32:
        r->a[0] = 0x0015CF32u;
        return Sub_15CF32(m, r);
    default:
        return -1;
    }
}

/* 0x0015CF32: take the origin words +0x46/+0x4A from the +0x3C parent, then
 * continue through the thunk chain at 0x003A9A. */
static int Sub_15CF32(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x003Cu);             /* 0x0015CF32 movea.l $3c(a4),a0 */

    wr16(m, a4 + 0x0046u, rd16(m, a0 + 0x0046u));    /* 0x0015CF36 */
    wr16(m, a4 + 0x004Au, rd16(m, a0 + 0x004Au));    /* 0x0015CF3C */
    r->a[0] = a0;
    return Sub_Jmp(m, r, 0x003A9Au);                 /* 0x0015CF42 jmp $3a9a.l */
}

/* 0x003A7A: task entry - pump the script at A4+0x1C until the +0x44 wait
 * counter is positive, then jump through A4+0x0C. */
static int Sub_3A7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[3] = rd32(m, a4 + 0x001Cu);                 /* 0x003A7A movea.l $1c(a4),a3 */

    if ((int16_t)rd16(m, a4 + 0x0044u) == 0) {       /* 0x003A7E tst.w $44(a4) */
        while ((int16_t)rd16(m, a4 + 0x0044u) <= 0) { /* 0x003A84 tst.w ; bgt */
            if (Sub_3B9A(m, r) < 0)                  /* 0x003A8A bsr.w $3b9a */
                return -1;
        }
    }

    wr16(m, a4 + 0x0044u, (uint16_t)(rd16(m, a4 + 0x0044u) - 1u)); /* 0x003A90 subq.w #1 */
    r->a[0] = rd32(m, a4 + 0x000Cu);                 /* 0x003A94 movea.l $c(a4),a0 */
    return Sub_Jmp(m, r, r->a[0]);                    /* 0x003A98 jmp (a0) */
}

/* (A4) entry points 0x14FA0C can call through jsr (a6). */
static int Sub_TaskFn(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    if (fn == 0x003A7Au)
        return Sub_3A7A(m, r);
    return -1;
}

int Ea_14FA0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4], a0, a6, tmp;
    int rc = 0;

    a0 = rd32(m, a4 + 0x0038u);                      /* 0x14FA0C movea.l $38(a4),a0 */
    for (;;) {
        r->a[0] = a0;
        if (a0 == 0u)                                /* 0x14FA10 tst.l a0 ; beq */
            break;
        if (rd32(m, a0 + 0x003Cu) != a4)             /* 0x14FA16 cmpa.l $3c(a0),a4 ; bne */
            break;
        if (rd32(m, a0) != 0u) {                     /* 0x14FA1E tst.l (a0) ; beq */
            tmp = a0;                                /* 0x14FA24 exg.l a0,a4 */
            a0 = a4;
            a4 = tmp;
            r->a[0] = a0;
            r->a[4] = a4;
            push_long(m, r, a0);                     /* 0x14FA26 movem.l a0,-(a7) */
            a6 = rd32(m, a4);                        /* 0x14FA2A movea.l (a4),a6 */
            r->a[6] = a6;
            push_long(m, r, 0x0014FA2Eu);            /* 0x14FA2C jsr (a6) */
            rc = Sub_TaskFn(m, r, a6);
            if (rc < 0)
                return -1;
            a0 = rd32(m, r->a[7]);                   /* 0x14FA2E movem.l (a7)+,a0 */
            r->a[7] += 4u;
            tmp = a0;                                /* 0x14FA32 exg.l a0,a4 */
            a0 = a4;
            a4 = tmp;
        }
        a0 = rd32(m, a0 + 0x0038u);                  /* 0x14FA34 movea.l $38(a0),a0 */
    }

    r->a[0] = a0;
    r->a[4] = a4;
    r->a[7] = sp + 4u;                               /* 0x14FA3A rts */
    return 0;
}
