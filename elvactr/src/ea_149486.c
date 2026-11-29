/* ROM 0x149486: walk the stage-script record list whose next-record pointer is
 * A5+0x372C. For each 0x10-byte record whose first word is not -1 and not
 * above the time limit at A5+0x1BAC, stage +2/+4/+6 into A5-0x60C6/-0x60C4/
 * -0x60C2 (x, y, type) and call 0x393C (Obj_SpawnRecord); a non-zero D0 means
 * the object was created: bump the counter at A5+0x372A and advance 0x10
 * bytes. A -1 record, an over-limit record or a failed spawn ends the walk and
 * stores the current record pointer back to A5+0x372C.
 *
 * Only D0 (the record word, later 0x393C's return) and A6 (0x3A4A's handler
 * prologue sets it to 0x3A7A) change; D1-D7/A0-A3 and A4/A5 come back as they
 * went in, A7 = entry A7 + 4 (the rts pops the caller's return address).
 *
 * Capture: elvactr/work/recipes/149486.env -- 20/20 pairs bit-exact; the walk
 * spawns 20 objects per call (ids 0x37/0x38/0x93/0x7D from a record list poked
 * into 0x41F000, pointer at A5+0x372C), stops at the first record whose count
 * exceeds A5+0x1BAC (bhi), then walks the pool-empty path (D0 = 0, beq) once
 * the A5-0x60EE free list reaches 0x403090. */
#include "ea_auto.h"

int Ea_149486(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t a4;

    push_long(m, r, r->a[4]);                      /* 0x149486 movem.l a4,-(a7) */
    a4 = rd32(m, a5 + 0x372Cu);                    /* 0x14948A movea.l $372c(a5),a4 */
    r->a[4] = a4;

    for (;;) {
        uint16_t w0 = rd16(m, a4);                 /* 0x14948E move.w (a4),d0 */
        r->d[0] = set_word(r->d[0], w0);
        if (w0 == 0xFFFFu)                         /* 0x149490 cmpi.w #$ffff,d0 */
            break;                                 /* 0x149494 beq.b $1494c2 */
        if (w0 > rd16(m, a5 + 0x1BACu))            /* 0x149496 cmp.w $1bac(a5),d0 */
            break;                                 /* 0x14949A bhi.b $1494c2 */

        wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x02u)); /* 0x14949C */
        wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x04u)); /* 0x1494A2 */
        wr16(m, a5 - 0x60C2u, rd16(m, a4 + 0x06u)); /* 0x1494A8 */

        push_long(m, r, 0x1494B4u);                /* 0x1494AE jsr $393c.l */
        if (Ea_00393C(m, r) < 0)
            return -1;
        if (r->d[0] == 0u)                         /* 0x1494B4 tst.l d0 */
            break;                                 /* 0x1494B6 beq.b $1494c2 */

        wr16(m, a5 + 0x372Au,                      /* 0x1494B8 addq.w #$1,$372a(a5) */
             (uint16_t)(rd16(m, a5 + 0x372Au) + 1u));
        a4 += 0x10u;                               /* 0x1494BC lea.l $10(a4),a4 */
        r->a[4] = a4;
    }                                              /* 0x1494C0 bra.b $14948e */

    wr32(m, a5 + 0x372Cu, a4);                     /* 0x1494C2 move.l a4,$372c(a5) */
    r->a[4] = rd32(m, sp - 4u);                    /* 0x1494C6 movem.l (a7)+,a4 */
    r->a[7] = sp + 4u;                             /* 0x1494CA rts */
    return 0;
}
