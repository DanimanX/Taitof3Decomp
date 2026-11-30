/* ROM 0x004CB0: if the object attached to the current one (A4+4) wants a
 * sound, hand the sound driver (0x2F3A) one 16-bit cue word from a 4-entry
 * ROM table, picked by the ring index A5-0x60B2 (incremented here, wrapped at
 * 4) and by flag bit 1 of that object's byte +0x11:
 *
 *   004CB0  movem.l {D0 A0},-(SP) ; A0 = (A4+4)
 *   004CB8  btst #0,$11(A0) ; beq -> restore, rts        (no call at all)
 *   004CC2  btst #1,$11(A0) -> 0x4CE0 or fall through
 *   004CCA  A0 = 0x4D50 ; btst #3,$10(A0) -> A0 = 0x4D60
 *   004CE0  A0 = 0x4D58 ; btst #3,$10(A0) -> A0 = 0x4D68
 *   004D14  ++word (A5-0x60B2) ; if it reached 4 -> 0
 *   004D2A  D0 = word (A0, D0.w*2) ; push it ; jsr 0x2F3A (pops its return)
 *   004D3C  movem.l (SP)+,{D0 A0} ; rts
 *
 * The branches into 0x4D14 land in the shared tail of the routine at 0x4CFC,
 * which saves the same pair, so the frame layout is identical.
 * The two btst #3,0x10(a0) tests keep their code but can never pass: the bytes
 * they read are constant ROM, 0x4D60 = 0x00 and 0x4D68 = 0x00 (the high
 * bytes of the words 0x00BC/0x00BF), so the 0x4D60/0x4D68 tables are dead and
 * only 0x4D50 (ids 2B 2C 2D 2C) and 0x4D58 (ids 2E 2F 2E 2F) are used.
 * Everything is restored: only Work RAM at 0x401F4E and whatever 0x2F3A
 * writes survive the call. */
#include "ea_auto.h"

int Ea_004CB0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a0, d0;
    int rc;

    /* 0x004CB0 movem.l d0/a0,-(a7): D0 at SP-8, A0 at SP-4 */
    wr32(m, sp - 8u, r->d[0]);
    wr32(m, sp - 4u, r->a[0]);
    r->a[7] = sp - 8u;

    a0 = rd32(m, r->a[4] + 4u);                     /* 0x004CB4 movea.l 4(a4),a0 */
    d0 = r->d[0];

    /* 0x004CB8 btst.b #0,$11(a0) ; beq.w 0x4CF6 */
    if (!(rd8(m, a0 + 0x11u) & 0x01u)) {
        r->d[0] = rd32(m, sp - 8u);                 /* 0x004CF6 movem.l (a7)+,d0/a0 */
        r->a[0] = rd32(m, sp - 4u);
        r->a[7] = sp + 4u;                          /* 0x004CFA rts */
        return 0;
    }

    /* 0x004CC2 btst.b #1,$11(a0) ; bne.b 0x4CE0 */
    if (rd8(m, a0 + 0x11u) & 0x02u) {
        a0 = 0x004D58u;                             /* 0x004CE0 lea.l 0x4D58(pc),a0 */
        if (!(rd8(m, a0 + 0x10u) & 0x08u))          /* 0x004CE6 btst.b #3,$10(a0) ; beq 0x4D14 */
            goto do_cue;
        a0 = 0x004D68u;                             /* 0x004CEE lea.l 0x4D68(pc),a0 */
    } else {
        a0 = 0x004D50u;                             /* 0x004CCA lea.l 0x4D50(pc),a0 */
        if (!(rd8(m, a0 + 0x10u) & 0x08u))          /* 0x004CD0 btst.b #3,$10(a0) ; beq 0x4D14 */
            goto do_cue;
        a0 = 0x004D60u;                             /* 0x004CD8 lea.l 0x4D60(pc),a0 */
    }

do_cue:
    /* 0x004D14 addq.w #1,-0x60B2(a5) ; 0x004D18 move.w -0x60B2(a5),d0 */
    {
        uint16_t n = (uint16_t)(rd16(m, a5 - 0x60B2u) + 1u);

        wr16(m, a5 - 0x60B2u, n);
        d0 = (d0 & 0xFFFF0000u) | (uint32_t)n;      /* .w op: high word kept */
    }

    /* 0x004D1C cmpi.w #4,d0 ; 0x004D20 blt.w 0x4D2A (signed) */
    if ((int16_t)(d0 & 0xFFFFu) >= 4) {
        d0 = 0u;                                    /* 0x004D24 moveq #0,d0 */
        wr16(m, a5 - 0x60B2u, 0u);                  /* 0x004D26 move.w d0,-0x60B2(a5) */
    }

    /* 0x004D2A move.w (a0,d0.w*2),d0 : ROM cue table, index sign-extended */
    d0 = (d0 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) * 2));

    push_word(m, r, (uint16_t)d0);                  /* 0x004D2E move.w d0,-(a7) */
    push_long(m, r, 0x004D36u);                     /* 0x004D30 jsr 0x2F3A */
    rc = Ea_002F3A(m, r);                           /* pops the 0x4D36 return address */
    r->a[7] += 2u;                                  /* 0x004D36 lea.l 2(a7),a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x004D3A movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x004D3E rts pops the caller's PC */
    return rc;
}
