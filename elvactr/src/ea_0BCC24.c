/* ROM 0x0BCC24: advance the +0x64 fixed-point counter of the object at A4 by
 * 0x4000 (0.25); once its integer part reaches 5 the state switches to
 * 0x0BCC40 and the object's +0x4A long drops by 0xC000 (0.75).  Both exits are
 * a tail jump into the 0x3A9A handler chain:
 *
 *   0BCC24  addi.l #$4000,$64(a4)
 *   0BCC2C  cmpi.w #5,$64(a4) ; 0BCC32 bge 0x0BCC38
 *   0BCC34  jmp 0x3A9A
 *   0BCC38  move.l #$0BCC40,$C(a4)   <- next state
 *   0BCC40  subi.l #$C000,$4A(a4)
 *   0BCC48  jmp 0x3A9A
 *
 * The object's slot +0x10 points at 0x0BCB22 (its sprite/anim tick), whose own
 * tail continues through +0x14 -> +0x18 -> 0x003AAC, so this frame ends inside
 * that chain and returns to our caller. */
#include "ea_auto.h"

/* jmp (An) targets reachable from the 0x003A9A / 0x003AA0 / 0x003AA6 thunks. */
static int s_jmp_target(const f3mem_t *m, f3regs_t *r, uint32_t target)
{
    uint32_t a4 = r->a[4];

    switch (target) {
    case 0x003A9Au:                                  /* a0 = $10(a4) ; jmp (a0) */
        r->a[0] = target;
        return s_jmp_target(m, r, rd32(m, a4 + 0x0010u));
    case 0x003AA0u:                                  /* a0 = $14(a4) ; jmp (a0) */
        r->a[0] = target;
        return s_jmp_target(m, r, rd32(m, a4 + 0x0014u));
    case 0x003AA6u:                                  /* a0 = $18(a4) ; jmp (a0) */
        r->a[0] = target;
        return s_jmp_target(m, r, rd32(m, a4 + 0x0018u));
    case 0x003AACu:                                  /* shared anim step */
        r->a[0] = target;
        return Ea_003AAC(m, r);
    case 0x0BCB22u:                                  /* object sprite/anim tick */
        r->a[0] = target;
        return Ea_0BCB22(m, r);
    default:
        return -1;
    }
}

int Ea_0BCC24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t v;
    int rc;

    /* 0x0BCC24 addi.l #$4000,$64(a4) */
    v = rd32(m, a4 + 0x0064u) + 0x00004000u;
    wr32(m, a4 + 0x0064u, v);

    /* 0x0BCC2C cmpi.w #$5,$64(a4) ; 0x0BCC32 bge.b 0x0BCC38 (signed) */
    if ((int16_t)(uint16_t)(v >> 16) >= 5) {
        wr32(m, a4 + 0x000Cu, 0x000BCC40u);            /* 0x0BCC38 next state */
        /* 0x0BCC40 subi.l #$C000,$4a(a4) */
        wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x0000C000u);
    }

    rc = s_jmp_target(m, r, 0x003A9Au);                /* 0x0BCC34 / 0x0BCC48 jmp $3a9a.w */
    if (rc < 0)
        r->a[7] += 4u;                                 /* unresolved chain: act like the rts */
    return 0;
}
