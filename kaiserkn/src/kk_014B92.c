/* ROM 0x014B92, 0x014BA2: fighter jump-attack move task (entry segment up to the first yield; sibling entries 0x014B78 and
   0x014BAC load other speeds): D5/D6/D7 = 0x40000/-0x2000/0x60000, animation 0x51, sounds 0x15 and 0xAD, reset the
   motion fields, then wait in 0x0066DE until the animation flag 6(a4) is set (yields at 0x006906 to 0x000A86).
   0x014BA2 is Ghidra's bogus entry in the middle of the move.l #$60000,d7 at 0x014B9E; covered here. */
#include "kk_auto.h"

/* jsr $66de.w (its return address is already pushed): the task waits for the next frame inside it, or it comes
 * back at once at the end of the script; then the task goes on at the return address (r->pc) */
static int step_0066DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    if (Kk_0066DE(m, r) >= 0) { r->pc = rd32(m, sp); return 0; }
    if (r->a[7] != sp) return -1; /* passes on a failure below 0066DE (the stack is not back at this call) */
    push_word(m, r, 1u);                                           /* 0x006902 move.w #$1,-(a7) */
    push_long(m, r, 0x0000690Au);                                  /* 0x006906 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}


int Kk_014B92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (r->pc == 0x014C1Eu) goto L_014C1E;
    if (r->pc == 0x014BC4u) goto L_014BC4;
    if (r->pc == 0x014BACu) {                                      /* the strong version of the move */
        r->d[5] = 0x00060000u;                                     /* 0x014BAC move.l #$60000,d5 */
        r->d[6] = 0xFFFFE000u;                                     /* 0x014BB2 move.l #$ffffe000,d6 */
        r->d[7] = 0x00080000u;                                     /* 0x014BB8 move.l #$80000,d7 */
        wr16(m, a2 + 0x5Au, 0x0052u);                              /* 0x014BBE move.w #$52,$5a(a2) */
        goto L_014BC4;
    }
    r->d[5] = 0x00040000u;                                         /* 0x014B92 move.l #$40000,d5 */
    r->d[6] = 0xFFFFE000u;                                         /* 0x014B98 move.l #$ffffe000,d6 */
    r->d[7] = 0x00060000u;                                         /* 0x014B9E move.l #$60000,d7 */
    wr16(m, a2 + 0x5Au, 0x0051u);                                  /* 0x014BA4 move.w #$51,$5a(a2) ; 0x014BAA bra.b $14bc4 */

L_014BC4:
    push_long(m, r, 0x00014BC8u);                                  /* 0x014BC4 jsr $66d0.w */
    if (Kk_0066D0(m, r) < 0)
        return -1;
    push_long(m, r, r->d[0]);                                      /* 0x014BC8 movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x0015u);                          /* 0x014BCC move.w #$15,d0 */
    push_long(m, r, 0x00014BD6u);                                  /* 0x014BD0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x014BD6 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                      /* 0x014BDA movem.l d0,-(a7) */
    r->d[0] = set_word(r->d[0], 0x00ADu);                          /* 0x014BDE move.w #$ad,d0 */
    push_long(m, r, 0x00014BE8u);                                  /* 0x014BE2 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x014BE8 movem.l (a7)+,d0 */
    r->a[7] += 4u;

    wr8(m, a2 + 3u, (uint8_t)(rd8(m, a2 + 3u) & ~0x04u));          /* 0x014BEC bclr.b #$2,$3(a2) */
    wr32(m, a2 + 0x34u, 0u);                                       /* 0x014BF2 clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x014BF6 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x014BFA clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x014BFE clr.l $40(a2) */
    wr16(m, a2 + 0x5Cu, 0x0002u);                                  /* 0x014C02 move.w #$2,$5c(a2) */
    wr16(m, a2 + 0x62u, 0u);                                       /* 0x014C08 clr.w $62(a2) */
    wr16(m, a2 + 0x9Au, 0u);                                       /* 0x014C0C clr.w $9a(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x014C10 clr.w $54(a2) */
    wr16(m, a2 + 0x10u, 0x000Bu);                                  /* 0x014C14 move.w #$b,$10(a2) */
    push_long(m, r, 0x00014C1Eu);                                  /* 0x014C1A jsr $76f0.w */
    if (Kk_0076F0(m, r) < 0)
        return -1;

L_014C1E:
    if (rd8(m, r->a[4] + 6u) == 0u) {                              /* 0x014C1E tst.b $6(a4) ; 0x014C22 bne.b $14c32 */
        push_long(m, r, r->d[6]);                                  /* 0x014C24 movem.l d5-d6,-(a7) */
        push_long(m, r, r->d[5]);
        push_long(m, r, 0x00014C2Cu);                              /* 0x014C28 jsr $66de.w (yields; the task resumes inside it) */
        return step_0066DE(m, r);
    }

    r->pc = 0x014C32u;                                             /* the launch goes on in its own file */
    return Kk_014C2C(m, r);
}
