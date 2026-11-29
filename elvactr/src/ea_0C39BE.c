/* ROM 0x0C39BE: run the object table at A4+0x190. The live count is the word
 * at A4+0x14E; pass 1 calls the method at +4 of every listed object, pass 2
 * compacts out the null slots and stores (survivors-1) back at A4+0x14E. A
 * negative count word means the list is empty: it is re-armed to 0xFFFF.
 *
 *   0C39BE  movem.l {D0 D1 D7 A2 A3},-(SP)
 *   0C39C2  D7.w = word (A4+0x14E) ; bmi 0C39FC
 *   0C39C8  A3 = A4+0x190, n = D7.w+1
 *   0C39CC  A2 = long (A3) ; jsr ([$4,A2])        ; object method call
 *   0C39D4  A3 += 4 ; dbra D7,0C39CC
 *   0C39DA  D7.w = word (A4+0x14E) ; A3 = A4+0x190 ; A2 = A3 ; D1.w = 0xFFFF
 *   0C39E6  D0 = long (A3)+ ; if D0 != 0 { D1.w += 1 ; long (A2)+ = D0 }
 *   0C39EE  dbra D7,0C39E6
 *   0C39F2  word (A4+0x14E) = D1.w
 *   0C39F6  movem.l (SP)+,{D0 D1 D7 A2 A3} ; rts
 *   0C39FC  word (A4+0x14E) = 0xFFFF ; movem.l (SP)+,... ; rts
 *
 * 0C39CE is not a jump table: jsr ([$4,A2]) reads a method POINTER out of the
 * RAM object whose address pass 1 loads from A4+0x190, so the callee is chosen
 * by data at run time and has no translated body. Pass 1 therefore ends with
 * -1 (undecompiled callee) rather than inventing its effect on the
 * caller-saved D2-D6/A0-A1, which the ROM leaves exactly as the callee did.
 * The empty-list branch (0C39FC) is reproduced in full. */
#include "ea_auto.h"

int Ea_0C39BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t entry_sp = r->a[7];
    uint16_t cnt;

    r->a[7] = entry_sp - 20u;                      /* 0x0C39BE movem.l */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[7]);
    wr32(m, r->a[7] + 12u, r->a[2]);
    wr32(m, r->a[7] + 16u, r->a[3]);

    cnt = rd16(m, a4 + 0x014Eu);                   /* 0x0C39C2 move.w $14E(A4),D7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | cnt;

    if (cnt & 0x8000u) {
        /* 0x0C39FC bmi.b: count word negative, nothing to run. */
        wr16(m, a4 + 0x014Eu, 0xFFFFu);            /* 0x0C39FC move.w #$FFFF */

        r->d[0] = rd32(m, r->a[7] + 0u);           /* 0x0C3A02 movem.l (A7)+ */
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->d[7] = rd32(m, r->a[7] + 8u);
        r->a[2] = rd32(m, r->a[7] + 12u);
        r->a[3] = rd32(m, r->a[7] + 16u);
        r->a[7] = entry_sp + 4u;                   /* the rts pops the caller's PC */
        return 0;
    }

    /* 0x0C39C8..0x0C39D6: for (A3 = A4+0x190, n = cnt+1; n--; A3 += 4) {
     *   A2 = long (A3) ; jsr ([$4,A2]) }  -- A2+4 holds the method pointer of
     * a Work RAM object, so the first dispatch is a callee this translation
     * does not have; stop before pass 2 (0x0C39DA) can be reached. */
    return -1;
}
