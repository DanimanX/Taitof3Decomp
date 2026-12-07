/* ROM 0x003A7A: the script VM's frame entry. A3 = long[A4+0x1C] is the byte
 * stream; while the wait counter word[A4+0x44] is zero one opcode is executed
 * through 0x003B9A (word opcode -> word offset table at 0x003BA6); then the
 * counter is decremented and the routine tail-jumps through A4+0x0C, the
 * "resume" slot chain (0x3A9A -> +0x10, 0x3AA0 -> +0x14, 0x3AA6 -> +0x18).
 *
 *   003A7A  movea.l $1c(a4),a3
 *   003A7E  tst.w $44(a4) ; bne 0x3A90
 *   003A84  tst.w $44(a4) ; bgt 0x3A90
 *   003A8A  bsr $3B9A ; bra 0x3A84
 *   003A90  subq.w #1,$44(a4) ; movea.l $c(a4),a0 ; jmp (a0) */
#include "ea_auto.h"

/* ROM 0x003DC4: an operand that is the "kill this task" entry 0x3B96 arms the
 * wait counter, so the VM stops after this opcode. */
static void h_3dc4(const f3mem_t *m, f3regs_t *r)
{
    if (r->d[0] == 0x00003B96u)                          /* 0x003DC4 cmpi.l #$3b96,d0 */
        wr16(m, r->a[4] + 0x0044u, 1u);                  /* 0x003DCC move.w #$1,$44(a4) */
}

/* ROM 0x003B9A: one opcode. A3 = the stream pointer in r->a[3]; the opcode
 * word selects the handler at 0x003BA6 + (int16)table[opcode], every handler
 * ends at 0x003DBE (store A3 back to A4+0x1C and rts). Returns -1 for an
 * opcode whose handler is not translated yet. */
static int h_3b9a(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint16_t op = rd16(m, a3);
    int16_t off = (int16_t)rd16(m, 0x003BA6u + (uint32_t)((uint16_t)(op + op) & 0xFFFFu));
    uint32_t h = 0x003BA6u + (uint32_t)(int32_t)off;
    uint32_t a0;

    a3 += 2u;                                            /* 0x003B9A move.w (a3)+,d0 */
    switch (h) {
    case 0x003BD6u:                                      /* opcode 0: jsr (a3)+ */
        a0 = rd32(m, a3);
        a3 += 4u;
        wr32(m, a4 + 0x001Cu, a3);                       /* 0x003BD8 move.l a3,$1c(a4) */
        r->a[3] = a3;
        return -1;                                       /* 0x003BDC jsr (a0), target not decompiled */
    case 0x003BE6u:                                      /* opcode 1: handler slot +0x0C */
        r->d[0] = rd32(m, a3);
        a3 += 4u;
        h_3dc4(m, r);
        wr32(m, a4 + 0x000Cu, r->d[0]);
        break;
    case 0x003BF4u:                                      /* opcode 2: slot +0x10 */
        r->d[0] = rd32(m, a3);
        a3 += 4u;
        h_3dc4(m, r);
        wr32(m, a4 + 0x0010u, r->d[0]);
        break;
    case 0x003C02u:                                      /* opcode 3: slot +0x14 */
        r->d[0] = rd32(m, a3);
        a3 += 4u;
        h_3dc4(m, r);
        wr32(m, a4 + 0x0014u, r->d[0]);
        break;
    case 0x003C10u:                                      /* opcode 4: slot +0x18 */
        r->d[0] = rd32(m, a3);
        a3 += 4u;
        h_3dc4(m, r);
        wr32(m, a4 + 0x0018u, r->d[0]);
        break;
    case 0x003C1Eu:                                      /* opcode 5: A3 = long[A3] */
        a3 = rd32(m, a3);                                /* 0x003C1E movea.l (a3),a3 */
        break;
    case 0x003C24u:                                      /* opcode 6: three words */
        wr16(m, a4 + 0x0070u, rd16(m, a3));
        a3 += 2u;
        wr16(m, a4 + 0x0072u, rd16(m, a3));
        a3 += 2u;
        wr16(m, a4 + 0x0074u, rd16(m, a3));
        a3 += 2u;
        break;
    case 0x003C34u:                                      /* opcode 7: word to +0x96 */
        wr16(m, a4 + 0x0096u, rd16(m, a3));
        a3 += 2u;
        a3 += 2u;                                        /* 0x003C38 tst.w (a3)+ */
        break;
    case 0x003C3Eu:                                      /* opcode 8: two words to +0x76/+0x78 */
        wr16(m, a4 + 0x0076u, rd16(m, a3));
        a3 += 2u;
        wr16(m, a4 + 0x0078u, rd16(m, a3));
        a3 += 2u;
        break;
    case 0x003C4Au:                                      /* opcode 9: call long[A3] */
        r->d[0] = rd32(m, a3);
        a3 += 4u;
        a0 = rd32(m, a4 + 0x0020u);                      /* 0x003C4C movea.l $20(a4),a0 */
        a0 -= 4u;                                        /* 0x003C50 move.l a3,-(a0) */
        wr32(m, a0, a3);
        wr32(m, a4 + 0x0020u, a0);                       /* 0x003C52 */
        a3 = r->d[0];                                    /* 0x003C56 movea.l d0,a3 */
        break;
    case 0x003C5Cu:                                      /* opcode 10: return */
        a0 = rd32(m, a4 + 0x0020u);                      /* 0x003C5C movea.l $20(a4),a0 */
        a3 = rd32(m, a0);                                /* 0x003C60 movea.l (a0)+,a3 */
        a0 += 4u;
        wr32(m, a0 - 4u, 0u);                            /* 0x003C62 clr.l -$4(a0) */
        wr32(m, a4 + 0x0020u, a0);                       /* 0x003C66 */
        break;
    case 0x003C6Eu:                                      /* opcode 11: wait + delay */
        wr16(m, a4 + 0x0044u, rd16(m, a3));              /* 0x003C6E move.w (a3)+,$44(a4) */
        a3 += 2u;
        a3 += 2u;                                        /* 0x003C72 addq.w #$2,a3 */
        wr32(m, a4 + 0x0008u, rd32(m, a3));              /* 0x003C74 move.l (a3)+,$8(a4) */
        a3 += 4u;
        break;
    default:                                             /* opcodes 15/17/19.. not decompiled */
        return -1;
    }
    wr32(m, a4 + 0x001Cu, a3);                           /* 0x003DBE move.l a3,$1c(a4) */
    r->a[3] = a3;
    r->a[7] += 4u;                                       /* 0x003DC2 rts */
    return 0;
}

/* ROM 0x0014F392: the child record at long[A4+8] defines a screen box; D0 is
 * the vertical position relative to the scroll origin and D1 its height. Bits
 * {1:1}/{2:1} of A4+0x5E flag "above"/"inside" the box. */
static void h_14f392(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x0008u);                 /* 0x14F392 move.l $8(a4),d0 */
    uint32_t a0;
    uint16_t d1w, w;

    r->d[0] = d0;
    if ((int32_t)d0 <= 0)                                /* 0x14F396 ble.w $14f3f6 */
        return;
    a0 = d0;                                             /* 0x14F39A movea.l d0,a0 */
    r->a[0] = a0;

    d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u)));
    r->d[0] = d0;                                        /* 0x14F39C/0x14F3A0 */
    d1w = (uint16_t)((uint16_t)(rd16(m, a0) + 1u) << 4); /* 0x14F3A4..0x14F3A8 asl.w #4 */
    r->d[1] = set_word(r->d[1], d1w);
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18)         /* 0x14F3AA cmpi.w #$ff18 / blt */
        goto set_above;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + d1w));   /* 0x14F3B2 add.w d1,d0 */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 > 0x01D0)                  /* 0x14F3B4 cmpi.w #$1d0 / bgt */
        goto set_above;

    d0 = set_word(d0, (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u)));
    r->d[0] = d0;                                        /* 0x14F3BC/0x14F3C0 */
    d1w = (uint16_t)((uint16_t)(rd16(m, a0 + 0x0002u) + 1u) << 3); /* 0x14F3C4..0x14F3CA */
    r->d[1] = set_word(r->d[1], d1w);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - d1w));   /* 0x14F3CC sub.w d1,d0 */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 < (int16_t)0xFF18)         /* 0x14F3CE blt */
        goto set_above;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + d1w));   /* 0x14F3D6 add.w d1,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + d1w));   /* 0x14F3D8 add.w d1,d0 */
    r->d[0] = d0;
    if ((int16_t)(uint16_t)d0 > 0x0228)                  /* 0x14F3DA bgt */
        goto set_above;

    w = rd16(m, a4 + 0x005Eu);
    wr16(m, a4 + 0x005Eu, (uint16_t)(w & 0xBFFFu));      /* 0x14F3E2 bfclr {1:1} */
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x2000u)); /* 0x14F3E8 bfset {2:1} */
    return;

set_above:
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x4000u)); /* 0x14F3F0 bfset {1:1} */
}

/* ROM 0x0014F3F8: off-screen objects that are more than one screen behind the
 * scroll position (A5+0x1BAC) get both flags set. */
static void h_14f3f8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    if (rd8(m, a5 + 0x1BD9u) != 0u)                      /* 0x14F3F8 tst.b / bne */
        return;
    d0 = (uint16_t)(rd16(m, a4 + 0x00D2u) + 0x0200u);    /* 0x14F400/0x14F404 */
    r->d[0] = set_word(r->d[0], d0);
    if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x1BACu))   /* 0x14F408 cmp.w / bge */
        return;
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x4000u)); /* bfset {1:1} */
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x2000u)); /* bfset {2:1} */
}

/* ROM 0x0014F2E0: refresh the visibility flags, then retire the task (drop the
 * children through 0x14FA3C and park the stream on 0x3B96) when it has left
 * the screen. */
static int h_14f2e0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    h_14f392(m, r);                                      /* 0x14F2E0 bsr.w $14f392 */
    h_14f3f8(m, r);                                      /* 0x14F2E4 bsr.w $14f3f8 */
    if ((rd16(m, a4 + 0x005Eu) & 0x4000u) == 0u) {       /* 0x14F2E8 bftst {1:1} */
        r->a[7] += 4u;
        return 0;
    }
    if ((rd16(m, a4 + 0x005Eu) & 0x2000u) == 0u) {       /* 0x14F2F0 bftst {2:1} */
        r->a[7] += 4u;
        return 0;
    }
    return -1;                                           /* 0x14F2FA bsr.w $14fa3c not decompiled */
}

/* The A4+0x0C resume chain and the routines it reaches. A tail jump never
 * pushes a return address, so the final rts pops the caller's PC. */
static int tail_jump(const f3mem_t *m, f3regs_t *r, uint32_t t)
{
    const uint32_t a4 = r->a[4];

    for (int hop = 0; hop < 8; ++hop) {
        switch (t) {
        case 0x003A9Au:                                  /* 0x003A9A jmp ([$10,a4]) */
            t = rd32(m, a4 + 0x0010u);
            r->a[0] = t;                                      /* movea.l d(a4),a0 */
            break;
        case 0x003AA0u:                                  /* 0x003AA0 jmp ([$14,a4]) */
            t = rd32(m, a4 + 0x0014u);
            r->a[0] = t;                                      /* movea.l d(a4),a0 */
            break;
        case 0x003AA6u:                                  /* 0x003AA6 jmp ([$18,a4]) */
            t = rd32(m, a4 + 0x0018u);
            r->a[0] = t;                                      /* movea.l d(a4),a0 */
            break;
        case 0x0014F988u:                                /* 0x14F988 bsr $14f2e0 ; jmp $3aac */
            push_long(m, r, 0x0014F98Cu);
            if (h_14f2e0(m, r) < 0)
                return -1;
            t = 0x003AACu;
            break;
        case 0x003AACu:
            return Ea_003AAC(m, r);
        case 0x003B96u:                                  /* 0x003B96 clr.l (a4) ; rts */
            wr32(m, a4, 0u);
            r->a[7] += 4u;
            return 0;
        default:
            return -1;                                   /* slot target not decompiled */
        }
    }
    return -1;
}

int Ea_003A7A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    r->a[3] = rd32(m, a4 + 0x001Cu);                     /* 0x003A7A movea.l $1c(a4),a3 */
    for (;;) {
        if (rd16(m, a4 + 0x0044u) != 0)                  /* 0x003A7E tst.w / bne */
            break;
        if (rd16(m, a4 + 0x0044u) > 0)                   /* 0x003A84 tst.w / bgt */
            break;
        push_long(m, r, 0x003A8Eu);                      /* 0x003A8A bsr.w $3b9a */
        if (h_3b9a(m, r) < 0)
            return -1;
    }
    wr16(m, a4 + 0x0044u, (uint16_t)(rd16(m, a4 + 0x0044u) - 1u)); /* 0x003A90 subq.w #1 */
    r->a[0] = rd32(m, a4 + 0x000Cu);                     /* 0x003A94 movea.l $c(a4),a0 */
    return tail_jump(m, r, r->a[0]);                     /* 0x003A98 jmp (a0) */
}
