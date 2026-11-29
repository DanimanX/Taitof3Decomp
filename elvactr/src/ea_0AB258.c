/* ROM 0x0AB258: object step wrapper -- run the shared collision/ground probe
 * 0x4466 against A4 (which caches the probe result and bumps the object's
 * depth 0x4A), then tail-jump into the generic step dispatch
 * 0x3FDE -> ([$14,A4]) -> 0x3FE4 -> ([$18,A4]) -> 0x3FEA:
 *
 *   0AB258  jsr   $4466.w                  ; probe, returns via its rts
 *   0AB25C  jmp   $3fde.w                  ; 0x3FDE jmp ([$14,a4])
 *                                          ; 0x3FE4 jmp ([$18,a4])
 *                                          ; 0x3FEA bsr 0x3FF4 ; bra 0x3FB6
 *                                          ; 0x3FB6 lea $3fbe(pc),a6 ;
 *                                          ;        move.l a6,(a4) ; rts
 * The final rts (0x3FBC) pops this routine's return address. */
#include "ea_auto.h"

/* 0x004466: probe the object's ground box and keep the widest/lowest result.
 *
 *   004466  move.w $46(a4),d0 ; move.w $4a(a4),d1 ; d1.w -= 8
 *   004476  jsr $bd9f2.l      ; scan -> D0.w result, A0 = box record
 *   00447C  A4+0xBE = D0.w ; A4+0xC0..0xC6 = A0[0..3] (the box words)
 *   004496  if D0.w > A4+0x4A -> A4+0x4A += 0x18000 (long)
 *           if D0.w < A4+0x4A -> A4+0x4A -= 0x10000 (long)
 *   0044B0  push D0 ; bsr $456e -> D0.w ; if D0.w > A4+0xC0: A4+0xC0 = D0.w
 *   0044C2  bsr $4590 -> D0.w ; if D0.w < A4+0xC2: A4+0xC2 = D0.w
 *   0044D0  pop D0 ; rts
 * The entry SP points at the return address the rts pops. */
static int ea_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;
    int16_t  d0w, lim;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u));          /* 0x004466 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au));          /* 0x00446A */
    /* 0x00446E addi.w #$0,d0 sets flags only. */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 8u));       /* 0x004472 */

    push_long(m, r, 0x00447Cu);                                   /* 0x004476 jsr $bd9f2.l */
    if (Ea_0BD9F2(m, r) < 0)
        return -1;
    a0 = r->a[0];

    wr16(m, a4 + 0x00BEu, (uint16_t)r->d[0]);                     /* 0x00447C */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 0u));                      /* 0x004480 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 2u));                      /* 0x004484 */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 4u));                      /* 0x00448A */
    wr16(m, a4 + 0x00C6u, rd16(m, a0 + 6u));                      /* 0x004490 */

    d0w  = (int16_t)r->d[0];                                      /* 0x004496 cmp.w $4a(a4),d0 */
    lim  = (int16_t)rd16(m, a4 + 0x004Au);
    if (d0w == lim) {
        /* 0x00449A beq $44b0 */
    } else if (d0w < lim) {
        wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) - 0x00010000u); /* 0x0044A8 */
    } else {
        wr32(m, a4 + 0x004Au, rd32(m, a4 + 0x004Au) + 0x00018000u); /* 0x00449E */
    }

    push_long(m, r, r->d[0]);                                     /* 0x0044B0 movem.l d0,-(a7) */
    push_long(m, r, 0x0044B8u);                                   /* 0x0044B4 bsr.w $456e */
    if (Ea_00456E(m, r) < 0)
        return -1;
    d0w = (int16_t)r->d[0];                                       /* 0x0044B8 cmp.w $c0(a4),d0 */
    lim = (int16_t)rd16(m, a4 + 0x00C0u);
    if (d0w > lim)                                                /* 0x0044BC ble */
        wr16(m, a4 + 0x00C0u, (uint16_t)d0w);                     /* 0x0044BE */

    push_long(m, r, 0x0044C6u);                                   /* 0x0044C2 bsr.w $4590 */
    if (Ea_004590(m, r) < 0)
        return -1;
    d0w = (int16_t)r->d[0];                                       /* 0x0044C6 cmp.w $c2(a4),d0 */
    lim = (int16_t)rd16(m, a4 + 0x00C2u);
    if (d0w < lim)                                                /* 0x0044CA bge */
        wr16(m, a4 + 0x00C2u, (uint16_t)d0w);                     /* 0x0044CC */

    r->d[0] = rd32(m, r->a[7]);                                   /* 0x0044D0 movem.l (a7)+,d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                /* 0x0044D4 rts */
    return 0;
}

int Ea_0AB258(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t slot;

    push_long(m, r, 0x000AB25Cu);                                 /* 0x0AB258 jsr $4466.w */
    if (ea_4466(m, r) < 0)
        return -1;

    /* 0x0AB25C jmp $3fde.w: 0x3FDE jmp ([$14,a4]), 0x3FE4 jmp ([$18,a4]).
     * The chain ends at Ea_003FEA (0x3FEA bsr 0x3FF4 ; bra 0x3FB6, whose
     * rts pops this routine's return address). */
    slot = rd32(m, r->a[4] + 0x0014u);
    if (slot == 0x00003FE4u)
        slot = rd32(m, r->a[4] + 0x0018u);
    if (slot != 0x00003FEAu)
        return -1;                       /* a per-state handler this draft does not model */
    if (Ea_003FEA(m, r) < 0)
        return -1;

    r->a[7] = sp + 4u;                   /* 0x3FBC rts */
    return 0;
}
