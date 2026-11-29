/* ROM 0x14F316: "hit against the A4 object's box" tick: refresh the two
 * contact flags at A4+0x5E from 0x14F392, and when both are set run the
 * detach chain 0x14FA3C, point the object at script 0x3B96 and restart its
 * A4+0x34 block. */
#include "ea_auto.h"

/* 0x0039F0 (object retire) is not translated yet: report it upwards. */
static int s_39f0(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                      /* its rts */
    return -1;
}

/* 1-bit field test at byte (base+off>>3), mask 0x80 >> (off & 7). */
static int bit_tst(const f3mem_t *m, uint32_t addr, unsigned off)
{
    return (rd8(m, addr + (off >> 3)) & (0x80u >> (off & 7u))) != 0u;
}

static void bit_set(const f3mem_t *m, uint32_t addr, unsigned off, int on)
{
    uint8_t v = rd8(m, addr + (off >> 3));
    const uint8_t mask = (uint8_t)(0x80u >> (off & 7u));

    v = on ? (uint8_t)(v | mask) : (uint8_t)(v & (uint8_t)~mask);
    wr8(m, addr + (off >> 3), v);
}

/* 0x15073C: drop the object A4+0xD6 points at (clear its first long). */
static void s_15073c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    /* 0x15073C movem.l d0-d2/a0-a1,-(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    if (rd32(m, a4 + 0x00D6u) != 0u) {                  /* 0x150740 beq */
        uint32_t a0 = rd32(m, a4 + 0x00D6u);            /* 0x150748 */
        wr32(m, a0, 0u);                                /* 0x15074C clr.l (a0) */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);                    /* 0x15074E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x150752 rts */
}

/* 0x14FA3C: walk the A4+0x38 chain and detach every linked object whose
 * A0+0x3C points back at A4, whose first long is set and whose A0+0x5E bit 14
 * is set, through 0x14F41E. */
static int s_14fa3c(const f3mem_t *m, f3regs_t *r);

/* 0x14F41E: detach one linked object: 0x14FA3C on it, drop it (0x3B96) and
 * retire it (0x39F0). The argument sits at 8(A6). */
static int s_14f41e(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    /* 0x14F41E link.w a6,#0 */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];
    push_long(m, r, r->a[4]);                           /* 0x14F422 move.l a4,-(a7) */
    r->a[4] = rd32(m, r->a[6] + 8u);                    /* 0x14F424 movea.l 8(a6),a4 */
    push_long(m, r, 0x14F42Eu);                         /* 0x14F428 jsr 0x14FA3C */
    rc = s_14fa3c(m, r);
    push_long(m, r, 0x14F434u);                         /* 0x14F42E jsr 0x3B96 */
    Ea_003B96(m, r);
    push_long(m, r, 0x14F43Au);                         /* 0x14F434 jsr 0x39F0 */
    if (s_39f0(m, r) < 0)
        rc = -1;
    r->a[4] = rd32(m, r->a[7] + 0u);                    /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] += 4u;
    r->a[6] = rd32(m, r->a[7] + 0u);                    /* 0x14F43C unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                      /* 0x14F43E rts */
    return rc;
}

static int s_14fa3c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    int rc = 0;

    if (rd32(m, a4 + 0x0040u) != 0u) {                  /* 0x14FA3C beq */
        push_long(m, r, 0x14FA48u);                     /* 0x14FA44 jsr 0x15073C */
        s_15073c(m, r);
    }
    r->a[0] = rd32(m, a4 + 0x0038u);                    /* 0x14FA4A */
    for (;;) {
        if (r->a[0] == 0u)                              /* 0x14FA4E beq */
            break;
        /* 0x14FA54 cmpa.l $3c(a0),a4 ; bne */
        if (rd32(m, r->a[0] + 0x003Cu) != a4)
            break;
        if (rd32(m, r->a[0]) == 0u)                     /* 0x14FA5C beq */
            break;
        if (!bit_tst(m, r->a[0] + 0x005Eu, 14u))         /* 0x14FA62 beq */
            break;
        /* 0x14FA6C movem.l d0/a0-a1,-(a7) */
        push_long(m, r, r->a[1]);
        push_long(m, r, r->a[0]);
        push_long(m, r, r->d[0]);
        push_long(m, r, r->a[0]);                       /* 0x14FA70 move.l a0,-(a7) */
        push_long(m, r, 0x14FA76u);                     /* 0x14FA72 jsr 0x14F41E */
        if (s_14f41e(m, r) < 0)
            rc = -1;
        r->a[7] += 4u;                                  /* 0x14FA76 lea.l 4(a7),a7 */
        r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x14FA7A movem.l (a7)+ */
        r->a[0] = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        r->a[0] = rd32(m, r->a[0] + 0x0038u);           /* 0x14FA7E */
    }
    r->a[7] += 4u;                                      /* 0x14FA84 rts */
    return rc;
}

/* 0x14F392: refresh the A4+0x5E contact flags from the box record A4+0x8. */
static void s_14f392(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1 = (uint16_t)r->d[1], a0 = r->a[0];

    d0 = rd32(m, a4 + 0x0008u);                         /* 0x14F392 move.l */
    r->d[0] = d0;
    if ((int32_t)d0 <= 0) {                             /* 0x14F396 ble */
        r->d[0] = d0;                                   /* move.l: the whole long */
        r->a[7] += 4u;                                  /* 0x14F3F6 rts */
        return;
    }
    a0 = d0;                                            /* 0x14F39A movea.l d0,a0 */
    d0 = (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u)); /* 0x14F39C */
    d1 = (uint16_t)(rd16(m, a0) + 1u);                  /* 0x14F3A4 */
    d1 = (uint16_t)(d1 << 4);                           /* 0x14F3A8 asl.w #4 */
    if ((int16_t)d0 < (int16_t)0xFF18)                  /* 0x14F3AE blt */
        goto away;
    d0 = (uint16_t)(d0 + d1);                           /* 0x14F3B2 */
    if ((int16_t)d0 > (int16_t)0x01D0)                  /* 0x14F3B8 bgt */
        goto away;
    d0 = (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u)); /* 0x14F3BC */
    d1 = (uint16_t)(rd16(m, a0 + 2u) + 1u);             /* 0x14F3C4 */
    d1 = (uint16_t)(d1 << 3);                           /* 0x14F3CA asl.w #3 */
    d0 = (uint16_t)(d0 - d1);                           /* 0x14F3CC */
    if ((int16_t)d0 < (int16_t)0xFF18)                  /* 0x14F3D2 blt */
        goto away;
    d0 = (uint16_t)(d0 + d1);                           /* 0x14F3D6 */
    d0 = (uint16_t)(d0 + d1);                           /* 0x14F3D8 */
    if ((int16_t)d0 > (int16_t)0x0228)                  /* 0x14F3DE bgt */
        goto away;
    bit_set(m, a4 + 0x005Eu, 1u, 0);                    /* 0x14F3E2 bfclr */
    bit_set(m, a4 + 0x005Eu, 2u, 1);                    /* 0x14F3E8 bfset */
    goto out;
away:
    bit_set(m, a4 + 0x005Eu, 1u, 1);                    /* 0x14F3F0 bfset */
out:
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x14F3F6 rts */
}

int Ea_14F316(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    push_long(m, r, 0x14F31Au);                         /* 0x14F316 bsr 0x14F392 */
    s_14f392(m, r);
    if (!bit_tst(m, a4 + 0x005Eu, 1u))                  /* 0x14F31A beq */
        goto done;
    if (!bit_tst(m, a4 + 0x005Eu, 2u))                  /* 0x14F322 beq */
        goto done;
    push_long(m, r, 0x14F330u);                         /* 0x14F32C bsr 0x14FA3C */
    if (s_14fa3c(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x000Cu, 0x00003B96u);                 /* 0x14F330 */
    r->a[0] = a4 + 0x0034u;                             /* 0x14F338 lea.l */
    wr32(m, a4 + 0x0020u, r->a[0]);                     /* 0x14F33C */
    wr16(m, a4 + 0x0044u, 1u);                          /* 0x14F340 */
done:
    r->a[7] += 4u;                                      /* 0x14F346 rts */
    return 0;
}
