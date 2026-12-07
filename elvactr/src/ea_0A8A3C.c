/* ROM 0x0A8A3C: unconditional panel-script step -- refresh the actor's ground
 * box through 0x004466 (which probes the surface under the actor, stores it at
 * A4+0xBE, copies the hit record's four words to A4+0xC0..0xC6, nudges the
 * long at A4+0x4A onto that surface and widens the A4+0xC0/A4+0xC2 limits with
 * the 0x0BDB38 / 0x0BDD0E range lookups), then tail-jumps through the object's
 * current step body: 0x003FDE = jmp ([$14,a4]) -> 0x003FE4 = jmp ([$18,a4]).
 * Nothing is saved: only D0/D1/A0/D2/A1/A2 and the A4 fields change, and the
 * step body's rts pops the caller's return address (entry SP + 4). */
#include "ea_auto.h"

/* ---- 0x00456E: hand (x, y-0x28 .. y-2) to the 0x0BDB38 range lookup, then
 * pop the answer key into D0.w and the answer record pointer (written over the
 * two remaining pushed words) into A0. */
static void h_456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x00456E move.w $46(a4),d0 */
    uint16_t y = rd16(m, a4 + 0x4Au);              /* 0x004572 move.w $4a(a4),d1 */
    uint16_t lo = (uint16_t)(y - 0x28u);           /* 0x004578 subi.w #$28,d1 */
    uint16_t hi = (uint16_t)(y - 2u);              /* 0x00457C subq.w #$2,d2 */

    push_word(m, r, hi);                           /* 0x00457E move.w d2,-(a7) */
    push_word(m, r, lo);                           /* 0x004580 move.w d1,-(a7) */
    push_word(m, r, x);                            /* 0x004582 move.w d0,-(a7) */
    push_long(m, r, 0x00458Au);                    /* 0x004584 jsr $bdb38 */
    (void)Ea_0BDB38(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); /* 0x00458A move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x00458E rts */
}

/* ---- 0x004590: the same with the 0x0BDD0E lookup. */
static void h_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x004590 move.w $46(a4),d0 */
    uint16_t y = rd16(m, a4 + 0x4Au);              /* 0x004594 move.w $4a(a4),d1 */
    uint16_t lo = (uint16_t)(y - 0x28u);           /* 0x00459A subi.w #$28,d1 */
    uint16_t hi = (uint16_t)(y - 2u);              /* 0x00459E subq.w #$2,d2 */

    push_word(m, r, hi);                           /* 0x0045A0 move.w d2,-(a7) */
    push_word(m, r, lo);                           /* 0x0045A2 move.w d1,-(a7) */
    push_word(m, r, x);                            /* 0x0045A4 move.w d0,-(a7) */
    push_long(m, r, 0x0045ACu);                    /* 0x0045A6 jsr $bdd0e */
    (void)Ea_0BDD0E(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); /* 0x0045AC move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x0045AE movea.l (a7)+,a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* 0x0045B0 rts */
}

/* ---- 0x004466: refresh the actor's ground box.  Probe 8 units above the
 * actor, store the surface at A4+0xBE and the hit record's four words at
 * A4+0xC0..0xC6, then walk the long at A4+0x4A by -0x10000 / +0x18000 until it
 * reaches the surface, and widen the A4+0xC0 / A4+0xC2 limits with the
 * 0x0BDB38 / 0x0BDD0E answers around the new position. */
static void h_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x004466 move.w $46(a4),d0 ; 0x00446A move.w $4a(a4),d1 ;
     * 0x00446E addi.w #$0,d0 ; 0x004472 addi.w #$fff8,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 8u));
    /* 0x004476 jsr $bd9f2: D0.w = surface key, A0 = hit record */
    push_long(m, r, 0x00447Cu);
    (void)Ea_0BD9F2(m, r);
    /* 0x00447C move.w d0,$be(a4) ; 0x004480..0x004490 the record words */
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0]));
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 2u));
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 4u));
    wr16(m, a4 + 0xC6u, rd16(m, r->a[0] + 6u));
    /* 0x004496 cmp.w $4a(a4),d0 ; 0x00449A beq.b $44b0 ; 0x00449C blt.b $44a8 */
    if ((int16_t)(uint16_t)r->d[0] != (int16_t)rd16(m, a4 + 0x4Au)) {
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x4Au))
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u); /* 0x00449E */
    }
    /* 0x0044B0 movem.l d0,-(a7) ; 0x0044B4 bsr.w $456e */
    push_long(m, r, r->d[0]);
    h_456E(m, r);
    /* 0x0044B8 cmp.w $c0(a4),d0 ; 0x0044BC ble.b $44c2 ; 0x0044BE move.w d0,$c0(a4) */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);
    /* 0x0044C2 bsr.w $4590 */
    h_4590(m, r);
    /* 0x0044C6 cmp.w $c2(a4),d0 ; 0x0044CA bge.b $44d0 ; 0x0044CC move.w d0,$c2(a4) */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);
    /* 0x0044D0 movem.l (a7)+,d0 ; 0x0044D4 rts */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* ---- 0x003FE4: jmp ([$18,a4]) -- tail call through the object's current
 * step body.  Only the 0x0A8BA4 body is decompiled; the caller's return
 * address stays on the stack for it to pop. */
static int tail_3FE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fn = rd32(m, r->a[4] + 0x18u);

    if (fn == 0x000A8BA4u)
        return Ea_0A8BA4(m, r);
    return -1;
}

/* ---- 0x003FDE: jmp ([$14,a4]) -- one thunk above the step body. */
static int tail_3FDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fn = rd32(m, r->a[4] + 0x14u);

    if (fn == 0x00003FE4u)
        return tail_3FE4(m, r);
    return -1;
}

static int ea_0a8a3c_body(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0A8A3C jsr $4466.w */
    push_long(m, r, 0x0A8A40u);
    h_4466(m, r);
    /* 0x0A8A40 jmp $3fde.w */
    return tail_3FDE(m, r);
}

/* 0x0A8A3C leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0A8A3C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0a8a3c_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
