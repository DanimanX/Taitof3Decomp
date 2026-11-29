/* ROM 0x0B0A24: one per-frame ground-contact step of an actor. It calls
 * 0x004466, which probes the ground under the actor and refreshes the cached
 * probe words at $BE..$C6(a4), nudging the actor's Y long at $4A(a4) towards
 * the probed key; then it tail-jumps through the kernel dispatch thunks
 * 0x003FDE (jmp ([$14,A4])) -> 0x003FE4 (jmp ([$18,A4])) into the actor's
 * current step body, which the capture shows is 0x0B0BE0.
 *
 *   0B0A24  jsr $4466.w
 *   0B0A28  jmp $3fde.w
 *
 * 0x004466 (not translated yet -> static helper here): movem-free prologue,
 *   probes with 0x0BD9F2, stores $BE/$C0/$C2/$C4/$C6(a4), adjusts the long
 *   $4A(a4) by +$18000 / -$10000, then clamps $C0 and $C2 with the two range
 *   probes 0x00456E and 0x004590 (both already translated).
 *
 * The tail jump is a tail transfer: 0x0B0BE0's own rts pops our caller's
 * return address, so A7 ends at entry SP + 4. */
#include "ea_auto.h"

/* 0x004466: refresh the actor's four cached probe words at $BE..$C6(a4) and
 * step its Y long at $4A(a4) towards the probed ground key. */
static void h_004466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], saved_d0;
    uint16_t key, w;

    w = rd16(m, a4 + 0x46u);                  /* 0x004466 move.w $46(a4),d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | w;
    w = rd16(m, a4 + 0x4Au);                  /* 0x00446A move.w $4a(a4),d1 */
    /* 0x00446E addi.w #$0,d0 : sets flags only, D0 unchanged */
    w = (uint16_t)(w - 8u);                   /* 0x004472 addi.w #$fff8,d1 */
    r->d[1] = (d1 & 0xFFFF0000u) | w;

    push_long(m, r, 0x00447Cu);               /* 0x004476 jsr $0BD9F2.l */
    Ea_0BD9F2(m, r);                          /* D0.w = key, A0 = record */

    key = (uint16_t)r->d[0];
    wr16(m, a4 + 0xBEu, key);                 /* 0x00447C move.w d0,$be(a4) */
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0] + 0u));   /* 0x004480 move.w (a0)   */
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 2u));   /* 0x004484 move.w $2(a0) */
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 4u));   /* 0x00448A move.w $4(a0) */
    wr16(m, a4 + 0xC6u, rd16(m, r->a[0] + 6u));   /* 0x004490 move.w $6(a0) */

    w = rd16(m, a4 + 0x4Au);
    if ((int16_t)key != (int16_t)w) {         /* 0x004496 cmp.w / 0x00449A beq */
        if ((int16_t)key < (int16_t)w)        /* 0x00449C blt -> 0x0044A8 */
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u);
        else
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u); /* 0x00449E */
    }

    saved_d0 = r->d[0];                       /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, saved_d0);
    push_long(m, r, 0x0044B8u);               /* 0x0044B4 bsr.w $456e */
    Ea_00456E(m, r);
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))  /* ble */
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);                     /* 0x0044BE */

    push_long(m, r, 0x0044C2u);               /* 0x0044C2 bsr.w $4590 */
    Ea_004590(m, r);
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))  /* bge */
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);                     /* 0x0044CC */

    r->d[0] = rd32(m, r->a[7]);               /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                            /* 0x0044D4 rts */
}

int Ea_0B0A24(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t fn;

    push_long(m, r, 0x000B0A28u);             /* 0x0B0A24 jsr $4466.w */
    h_004466(m, r);                           /* 0x004466..0x0044D4, rts */

    /* 0x0B0A28 jmp $3fde.w -> 0x003FDE jmp ([$14,a4]) */
    fn = rd32(m, a4 + 0x0014u);
    if (fn == 0x00003FE4u) {                  /* 0x003FE4 jmp ([$18,a4]) */
        fn = rd32(m, a4 + 0x0018u);
        if (fn == 0x000B0BE0u)
            return Ea_0B0BE0(m, r);           /* tail call: pops our caller's PC */
    }

    r->a[7] += 4u;                            /* unknown step body: leave A7 sane */
    return -1;
}
