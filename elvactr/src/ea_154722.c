/* ROM 0x154722: choose the object's script from the two mode bits of the byte at
 * A5-0x6105. Bits 0/1 pick which probe list (A5-0x842 or A5+0x9A) goes to the
 * Ea_154886 proximity scanner; the first non-zero probe result is stored in the
 * object word at A4+0xD4. If no list yields a hit the object is re-armed with
 * script 0x154402 (A4+0x1C), scratch pointer A4+0x34 (A4+0x20) and word A4+0x44
 * cleared. Every path ends in `jmp 0x3AA0`, which reloads A0 from A4+0x14
 * (0x3AA6) and then from A4+0x18, i.e. the object's own step handler.
 *
 *   154722  btst.b #0,A5-0x6105 ; beq.b 0x154738
 *   15472A  btst.b #1,A5-0x6105 ; bne.b 0x154746
 *   154732  lea -0x842(A5),A0   ; bra.b 0x154768
 *   154738  btst.b #1,A5-0x6105 ; beq.b 0x154776
 *   154740  lea 0x9A(A5),A0     ; bra.b 0x154768
 *   154746  lea -0x842(A5),A0   ; bsr.w 0x154886
 *   15474E  move.w D0,A4+0xD4   ; tst.w D0 ; bne.b 0x15478A
 *   154756  lea 0x9A(A5),A0     ; bsr.w 0x154886
 *   15475E  move.w D0,A4+0xD4   ; tst.w D0 ; bne.b 0x15478A
 *   154766  bra.b 0x154776
 *   154768  bsr.w 0x154886      ; tst.w D0 ; beq.b 0x154776
 *   154770  move.w D0,A4+0xD4   ; bra.b 0x15478A
 *   154776  move.l #0x154402,A4+0x1C ; lea 0x34(A4),A0 ; move.l A0,A4+0x20
 *   154786  clr.w A4+0x44
 *   15478A  jmp 0x3AA0.l
 *
 * Nothing is pushed: the jmp carries the caller's return address straight into
 * the handler, whose own rts pops it, so a[7] ends at entry SP + 4. */
#include "ea_auto.h"

/* 0x15478A jmp 0x3AA0.l.  The trampoline stores the jump target in A0 and jumps:
 *   0x003AA0  movea.l $14(a4),a0 ; jmp (a0)
 *   0x003AA6  movea.l $18(a4),a0 ; jmp (a0)
 * 0x154790 is the per-type step of this object, entered by jmp (so with the
 * caller's return address on the stack) and returning through 0x3AAC. */
static int rom_tail_3AA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t t = rd32(m, r->a[4] + 0x0014u);

    r->a[0] = t;                                   /* 0x003AA0 movea.l $14(a4),a0 */
    if (t != 0x00003AA6u)
        return -1;                                 /* not the resume slot this object uses */

    t = rd32(m, r->a[4] + 0x0018u);                /* 0x003AA6 movea.l $18(a4),a0 */
    r->a[0] = t;
    if (t != 0x00154790u)
        return -1;

    return Ea_154790(m, r);                        /* 0x154790 jmp'd to with our return address */
}

int Ea_154722(const f3mem_t *m, f3regs_t *r)
{
    uint8_t flags = rd8(m, r->a[5] - 0x6105u);     /* A5-0x6105 = 0x401EFB */

    if (!(flags & 1u)) {                           /* 0x154722 btst.b #0 ; beq.b */
        if (!(flags & 2u))                         /* 0x154738 btst.b #1 ; beq.b */
            goto L154776;
        r->a[0] = r->a[5] + 0x009Au;               /* 0x154740 lea 0x9A(A5),A0 */
        goto L154768;
    }

    if (flags & 2u) {                              /* 0x15472A btst.b #1 ; bne.b */
        r->a[0] = r->a[5] - 0x0842u;               /* 0x154746 lea -0x842(A5),A0 */
        push_long(m, r, 0x0015474Eu);              /* 0x15474A bsr.w 0x154886 */
        Ea_154886(m, r);
        wr16(m, r->a[4] + 0x00D4u, (uint16_t)r->d[0]);  /* 0x15474E move.w D0,A4+0xD4 */
        if ((uint16_t)r->d[0] != 0u)               /* 0x154752 tst.w D0 ; bne.b */
            goto L15478A;
        r->a[0] = r->a[5] + 0x009Au;               /* 0x154756 lea 0x9A(A5),A0 */
        push_long(m, r, 0x0015475Eu);              /* 0x15475A bsr.w 0x154886 */
        Ea_154886(m, r);
        wr16(m, r->a[4] + 0x00D4u, (uint16_t)r->d[0]);  /* 0x15475E move.w D0,A4+0xD4 */
        if ((uint16_t)r->d[0] != 0u)               /* 0x154762 tst.w D0 ; bne.b */
            goto L15478A;
        goto L154776;                              /* 0x154766 bra.b 0x154776 */
    }

    r->a[0] = r->a[5] - 0x0842u;                   /* 0x154732 lea -0x842(A5),A0 */

L154768:
    push_long(m, r, 0x0015476Cu);                  /* 0x154768 bsr.w 0x154886 */
    Ea_154886(m, r);
    if ((uint16_t)r->d[0] == 0u)                   /* 0x15476C tst.w D0 ; beq.b */
        goto L154776;
    wr16(m, r->a[4] + 0x00D4u, (uint16_t)r->d[0]); /* 0x154770 move.w D0,A4+0xD4 */
    goto L15478A;                                  /* 0x154774 bra.b 0x15478A */

L154776:
    wr32(m, r->a[4] + 0x001Cu, 0x00154402u);       /* 0x154776 move.l #0x154402,A4+0x1C */
    r->a[0] = r->a[4] + 0x0034u;                   /* 0x15477E lea 0x34(A4),A0 */
    wr32(m, r->a[4] + 0x0020u, r->a[0]);           /* 0x154782 move.l A0,A4+0x20 */
    wr16(m, r->a[4] + 0x0044u, 0u);                /* 0x154786 clr.w A4+0x44 */

L15478A:
    return rom_tail_3AA0(m, r);                    /* 0x15478A jmp 0x3AA0.l */
}
