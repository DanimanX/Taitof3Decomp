/* ROM 0x003FBE: per-frame body of a script-driven object.  It reloads the
 * script cursor A3 from A4+0x1C, runs script commands (0x4070) while the
 * delay counter word at A4+0x44 is not positive, ticks that counter down by
 * one and hands the frame over to the phase slot long at A4+0x0C, whose value
 * in this game is the 0x003FD8 stub ("jmp ([$10,a4])", the object's AI slot).
 *
 *   003FBE  movea.l $1c(a4),a3
 *   003FC2  tst.w   $44(a4)
 *   003FC6  bgt.b   $3fce
 *   003FC8  bsr.w   $4070             ; one script command, rts to 0x3FCC
 *   003FCC  bra.b   $3fc2
 *   003FCE  subq.w  #1,$44(a4)
 *   003FD2  jmp     ([$c,a4])         ; tail call: pops the caller's PC itself
 *
 * 0x003FD8 is a two-word stub, "jmp ([$10,a4])", so the A4+0x0C slot goes to
 * the AI body in A4+0x10 (0x0A86A8 here); that body's own 0x003FDE/0x003FE4
 * hops live in the already translated Ea_0A86A8/Ea_0A8A7A.  Only A3, D0 and
 * the object fields the script writes change before the hand-over; the frame's
 * visible work (D0/D1/A0/A1, the sprite list) comes from that chain.
 *
 * The 0x4070 dispatcher is written here as a static helper (it is not
 * translated elsewhere): D0.w = opcode word, then a word table at 0x407E maps
 * it to a byte offset, and 0x407E + that offset is the handler address, i.e.
 * "jmp $407e(pc,d0.w)" with a scale-1 brief extension word.  Handlers already
 * translated are called; the rest are reproduced here as static helpers.  All
 * of them end either at 0x41FE (shared tail: save the cursor, and when flag
 * bit 13 of the word at A4+0x5E is set load D0.w with the delay and add it to
 * A4+0xB6 when positive) or straight at the rts, and every one of them pops
 * the return address 0x3FCC that the bsr pushed. */
#include "ea_auto.h"

/* ---- 0x0041FE: shared tail of the 0x41xx script handlers ---------------- */
/* 0x004202 bftst $5E(A4){13:1}: memory bit fields count from the MSB of the
 * first byte, so offset 13 is bit 2 of the byte at A4+0x5F (0x04). */
static void vm_tail(const f3mem_t *m, f3regs_t *r, uint32_t sp)
{
    uint32_t a4 = r->a[4];
    uint16_t v;

    wr32(m, a4 + 0x1Cu, r->a[3]);                  /* 0x0041FE move.l a3,$1c(a4) */

    if ((rd8(m, a4 + 0x5Fu) & 0x04u) != 0u) {      /* 0x004202 bftst ; 0x004208 beq */
        v = rd16(m, a4 + 0x44u);                   /* 0x00420A move.w $44(a4),d0 */
        r->d[0] = set_word(r->d[0], v);
        if ((int16_t)v > 0)                        /* 0x00420E ble.b $4214 */
            wr16(m, a4 + 0xB6u,                    /* 0x004210 add.w d0,$b6(a4) */
                 (uint16_t)(rd16(m, a4 + 0xB6u) + v));
    }

    r->a[7] = sp + 4u;                             /* 0x004214 rts pops 0x3FCC */
}

/* ---- 0x0040C2 / 0x0040D0 / 0x0040DE: slot setters ---------------------- */
/* "move.l (a3)+,d0 ; bsr.w $4216 ; move.l d0,d16(a4) ; bra.w $41fe".  The
 * 0x4216 guard only arms A4+0x44 with 1 when the long is the 0x3FF0
 * terminator.  0x0040EC (slot 0x18) is the translated Ea_0040EC. */
static int h_40c2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, r->a[3]);                /* 0x0040C2 move.l (a3)+,d0 */

    r->a[3] += 4u;
    r->d[0] = d0;

    push_long(m, r, 0x0040C8u);                    /* 0x0040C4 bsr.w $4216 */
    Ea_004216(m, r);                               /* pops the 0x40C8 frame */

    wr32(m, a4 + 0x0Cu, d0);                       /* 0x0040C8 move.l d0,$c(a4) */
    vm_tail(m, r, sp);                             /* 0x0040CC bra.w $41fe */
    return 0;
}

static int h_40d0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, r->a[3]);                /* 0x0040D0 move.l (a3)+,d0 */

    r->a[3] += 4u;
    r->d[0] = d0;

    push_long(m, r, 0x0040D6u);                    /* 0x0040D2 bsr.w $4216 */
    Ea_004216(m, r);

    wr32(m, a4 + 0x10u, d0);                       /* 0x0040D6 move.l d0,$10(a4) */
    vm_tail(m, r, sp);                             /* 0x0040DA bra.w $41fe */
    return 0;
}

static int h_40de(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, r->a[3]);                /* 0x0040DE move.l (a3)+,d0 */

    r->a[3] += 4u;
    r->d[0] = d0;

    push_long(m, r, 0x0040E4u);                    /* 0x0040E0 bsr.w $4216 */
    Ea_004216(m, r);

    wr32(m, a4 + 0x14u, d0);                       /* 0x0040E4 move.l d0,$14(a4) */
    vm_tail(m, r, sp);                             /* 0x0040E8 bra.w $41fe */
    return 0;
}

/* ---- 0x0040FA: script jump -------------------------------------------- */
/* "movea.l (a3),a3" peeks the long at the cursor without advancing it. */
static int h_40fa(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[3] = rd32(m, r->a[3]);                    /* 0x0040FA movea.l (a3),a3 */
    vm_tail(m, r, sp);                             /* 0x0040FC bra.w $41fe */
    return 0;
}

/* ---- 0x004138: script return ------------------------------------------ */
/* Pop the cursor held on the stack rooted at A4+0x20 and clear the slot. */
static int h_4138(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x20u);             /* 0x004138 movea.l $20(a4),a0 */
    uint32_t a3 = rd32(m, a0);                     /* 0x00413C movea.l (a0)+,a3 */

    a0 += 4u;
    wr32(m, a0 - 4u, 0u);                          /* 0x00413E clr.l -$4(a0) */
    wr32(m, a4 + 0x20u, a0);                       /* 0x004142 move.l a0,$20(a4) */
    r->a[0] = a0;
    r->a[3] = a3;

    vm_tail(m, r, sp);                             /* 0x004146 bra.w $41fe */
    return 0;
}

/* ---- 0x00414A: delay from the script ---------------------------------- */
/* "move.w (a3)+,$44(a4)" then the common 0x4164: skip one word and load the
 * next long into the data pointer A4+0x08. */
static int h_414a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];

    wr16(m, a4 + 0x44u, rd16(m, a3));              /* 0x00414A move.w (a3)+,$44(a4) */
    a3 += 2u;

    /* 0x00414E bra.b $4164 */
    a3 += 2u;                                      /* 0x004164 lea.l $2(a3),a3 */
    wr32(m, a4 + 0x08u, rd32(m, a3));              /* 0x004168 move.l (a3)+,$8(a4) */
    a3 += 4u;
    r->a[3] = a3;

    vm_tail(m, r, sp);                             /* 0x00416C bra.w $41fe */
    return 0;
}

/* ---- 0x004150: delay from the script, biased by A4+0xB2 ----------------- */
/* sub.w on memory: D0 is not written; the bgt is on the signed 16-bit result. */
static int h_4150(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint16_t v = rd16(m, a3);                      /* 0x004150 move.w (a3)+,$44(a4) */

    a3 += 2u;
    wr16(m, a4 + 0x44u, v);

    v = (uint16_t)(v - rd16(m, a4 + 0xB2u));       /* 0x004154/0x004158 */
    wr16(m, a4 + 0x44u, v);
    if ((int16_t)v <= 0)                           /* 0x00415C bgt.b $4164 */
        wr16(m, a4 + 0x44u, 1u);                   /* 0x00415E move.w #1,$44(a4) */

    a3 += 2u;                                      /* 0x004164 lea.l $2(a3),a3 */
    wr32(m, a4 + 0x08u, rd32(m, a3));              /* 0x004168 move.l (a3)+,$8(a4) */
    a3 += 4u;
    r->a[3] = a3;

    vm_tail(m, r, sp);                             /* 0x00416C bra.w $41fe */
    return 0;
}

/* ---- 0x004170 / 0x004174 / 0x0041BE: handlers that only reach the tail - */
static int h_noop(const f3mem_t *m, f3regs_t *r)
{
    vm_tail(m, r, r->a[7]);
    return 0;
}

/* ---- 0x0041A2 / 0x0041B2: word ramps ---------------------------------- */
static int h_41a2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];

    wr16(m, a4 + 0x7Au, rd16(m, a3));              /* 0x0041A2 move.w (a3)+,$7a(a4) */
    a3 += 2u;
    wr16(m, a4 + 0x7Cu, rd16(m, a3));              /* 0x0041A6 move.w (a3)+,$7c(a4) */
    a3 += 2u;
    wr16(m, a4 + 0x7Eu, rd16(m, a3));              /* 0x0041AA move.w (a3)+,$7e(a4) */
    a3 += 2u;
    r->a[3] = a3;

    vm_tail(m, r, sp);                             /* 0x0041AE bra.w $41fe */
    return 0;
}

static int h_41b2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];

    wr16(m, a4 + 0x80u, rd16(m, a3));              /* 0x0041B2 move.w (a3)+,$80(a4) */
    a3 += 2u;
    wr16(m, a4 + 0x82u, rd16(m, a3));              /* 0x0041B6 move.w (a3)+,$82(a4) */
    a3 += 2u;
    r->a[3] = a3;

    vm_tail(m, r, sp);                             /* 0x0041BA bra.w $41fe */
    return 0;
}

/* ---- 0x0041D2: velocity words ----------------------------------------- */
/* The A4+0xAC flag makes the second word overwrite the first one (peeked, not
 * consumed).  addq.w #2 on an address register is a 32-bit add. */
static int h_41d2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];

    wr16(m, a4 + 0x52u, rd16(m, a3));              /* 0x0041D2 move.w (a3)+,$52(a4) */
    a3 += 2u;
    if (rd16(m, a4 + 0xACu) != 0u)                 /* 0x0041D6 tst.w $ac(a4) ; beq */
        wr16(m, a4 + 0x52u, rd16(m, a3));          /* 0x0041DC move.w (a3),$52(a4) */
    a3 += 2u;                                      /* 0x0041E0 addq.w #2,a3 */
    wr16(m, a4 + 0x54u, rd16(m, a3));              /* 0x0041E2 move.w (a3)+,$54(a4) */
    a3 += 2u;
    r->a[3] = a3;

    vm_tail(m, r, sp);                             /* 0x0041E6 bra.b $41fe */
    return 0;
}

/* ---- 0x0041E8: mirrored velocity/limit words -------------------------- */
static int h_41e8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a3 = r->a[3];
    uint16_t d0 = rd16(m, a3);                     /* 0x0041E8 move.w (a3)+,d0 */

    a3 += 2u;
    r->d[0] = set_word(r->d[0], d0);
    if (rd16(m, a4 + 0xACu) != 0u) {               /* 0x0041EA tst.w $ac(a4) ; beq */
        d0 = (uint16_t)(0u - d0);                  /* 0x0041F0 neg.w d0 */
        r->d[0] = set_word(r->d[0], d0);
    }
    wr16(m, a4 + 0xE6u, d0);                       /* 0x0041F2 move.w d0,$e6(a4) */

    wr16(m, a4 + 0xE8u, rd16(m, a3));              /* 0x0041F6 move.w (a3)+,$e8(a4) */
    a3 += 2u;
    wr16(m, a4 + 0xE4u, rd16(m, a3));              /* 0x0041FA move.w (a3)+,$e4(a4) */
    a3 += 2u;
    r->a[3] = a3;

    vm_tail(m, r, sp);                             /* 0x0041FE */
    return 0;
}

/* ---- 0x004070: run one script command --------------------------------- */
/* Entered by the loop's bsr, so A7 points at the pushed 0x003FCC; the handler
 * below pops it, i.e. this returns to 0x003FCC like the ROM's rts. */
static int vm_step(const f3mem_t *m, f3regs_t *r)
{
    uint16_t op = rd16(m, r->a[3]);                /* 0x004070 move.w (a3)+,d0 */
    uint32_t target;

    r->a[3] += 2u;
    r->d[0] = set_word(r->d[0], op);

    /* 0x004072 move.w $407e(pc,d0.w),d0: base = the extension word at 0x4074,
     * disp 0x0A, index D0.w * 2 (scale bits 01). */
    op = rd16(m, 0x407Eu + (uint32_t)(int32_t)(int16_t)op * 2u);
    r->d[0] = set_word(r->d[0], op);

    /* 0x00407A jmp $407e(pc,d0.w): same folded base, scale 1. */
    target = 0x407Eu + (uint32_t)(int32_t)(int16_t)op;

    switch (target) {
    case 0x0040B2u: return Ea_0040B2(m, r);        /* 0: call script routine */
    case 0x0040C2u: return h_40c2(m, r);           /* 1: phase slot A4+0x0C */
    case 0x0040D0u: return h_40d0(m, r);           /* 2: slot A4+0x10 */
    case 0x0040DEu: return h_40de(m, r);           /* 3: slot A4+0x14 */
    case 0x0040ECu: return Ea_0040EC(m, r);        /* 4: slot A4+0x18 */
    case 0x0040FAu: return h_40fa(m, r);           /* 5: jump */
    case 0x004100u: return Ea_004100(m, r);        /* 6: words -> 0x70/0x72/0x74 */
    case 0x004110u: return Ea_004110(m, r);        /* 7: 0x96 + skipped word */
    case 0x00411Au: return Ea_00411A(m, r);        /* 8: words -> 0x76/0x78 */
    case 0x004126u: return Ea_004126(m, r);        /* 9: gosub */
    case 0x004138u: return h_4138(m, r);           /* 10: return */
    case 0x00414Au: return h_414a(m, r);           /* 11: delay */
    case 0x004150u: return h_4150(m, r);           /* 12: delay - A4+0xB2 */
    case 0x004170u: return h_noop(m, r);           /* 13: no operation */
    case 0x004174u: return h_noop(m, r);           /* 14: no operation */
    case 0x004178u: return Ea_004178(m, r);        /* 15: words -> 0x86/88/8A */
    case 0x0041BEu: return h_noop(m, r);           /* 16: no operation */
    case 0x0041C2u: return Ea_0041C2(m, r);        /* 17/18: 0x2F3A word arg */
    case 0x004188u: return Ea_004188(m, r);        /* 19: add velocities */
    case 0x0041A2u: return h_41a2(m, r);           /* 20: words -> 0x7A/7C/7E */
    case 0x0041B2u: return h_41b2(m, r);           /* 21: words -> 0x80/0x82 */
    case 0x0041D2u: return h_41d2(m, r);           /* 24: velocities 0x52/0x54 */
    case 0x0041E8u: return h_41e8(m, r);           /* 25: 0xe6/0xe8/0xe4 */
    default:
        return -1;                                 /* table indices 22/23: 0xFFFF */
    }
}

/* ---- 0x003FD2 / 0x003FD8: phase hand-over ------------------------------ */
/* jmp ([$c,a4]); the slot holds 0x003FD8 = "jmp ([$10,a4])", and the
 * 0x003FDE/0x003FE4 stubs skip on to A4+0x14 / A4+0x18 the same way
 * Ea_0A86A8's tail does.  These are jmps, so the callee pops the caller's
 * return address itself. */
static int slot_dispatch(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t t = rd32(m, a4 + 0x0Cu);

    if (t == 0x003FD8u) {
        t = rd32(m, a4 + 0x10u);
    } else if (t == 0x003FDEu) {
        t = rd32(m, a4 + 0x14u);
        if (t == 0x003FE4u)
            t = rd32(m, a4 + 0x18u);
    } else if (t == 0x003FE4u) {
        t = rd32(m, a4 + 0x18u);
    }

    switch (t) {
    case 0x0A86A8u: return Ea_0A86A8(m, r);        /* object AI body */
    case 0x0A8A7Au: return Ea_0A8A7A(m, r);
    case 0x0A8BA4u: return Ea_0A8BA4(m, r);
    case 0x003FEAu: return Ea_003FEA(m, r);        /* draw, then 0x3FF0 */
    case 0x003FF0u: return Ea_003FF0(m, r);        /* clr.l (a4) ; rts */
    default:
        return -1;                                 /* slot value not decompiled */
    }
}

int Ea_003FBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x003FBE movea.l $1c(a4),a3 */
    r->a[3] = rd32(m, a4 + 0x1Cu);

    /* 0x003FC2 tst.w $44(a4) ; 0x003FC6 bgt.b $3fce -- run commands while the
     * delay word is not positive (signed). */
    while ((int16_t)rd16(m, a4 + 0x44u) <= 0) {
        push_long(m, r, 0x003FCCu);                /* 0x003FC8 bsr.w $4070 */
        if (vm_step(m, r) < 0)                     /* handler pops the 0x3FCC PC */
            return -1;
    }

    /* 0x003FCE subq.w #1,$44(a4) */
    wr16(m, a4 + 0x44u, (uint16_t)(rd16(m, a4 + 0x44u) - 1u));

    /* 0x003FD2 jmp ([$c,a4]) -- no return address: the callee's rts pops the
     * caller's PC, so A7 ends at entry SP + 4. */
    return slot_dispatch(m, r);
}
