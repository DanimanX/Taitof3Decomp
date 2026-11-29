/* ROM 0x003CDE: apply a three-word displacement block (A3)+ to the object at
 * A4: word 0 goes to A4+0x46, word 2 to A4+0x4A, and word 1 replaces word 0
 * when the flag word at A4+0xAC is set; then stash the advanced A3 at A4+0x1C.
 *
 *   003CDE  move.w (A3)+,D0
 *   003CE0  move.w (A3)+,D1
 *   003CE2  tst.w  A4+0xAC
 *   003CE6  beq.b  003CEA
 *   003CE8  move.w D1,D0
 *   003CEA  add.w  D0,A4+0x46
 *   003CEE  move.w (A3)+,D0
 *   003CF0  add.w  D0,A4+0x4A
 *   003CF4  bra.w  003DBE
 *   003DBE  move.l A3,A4+0x1C
 *   003DC2  rts
 *
 * No callees; D0/D1/A3 change, everything else is preserved. */
#include "ea_auto.h"

int Ea_003CDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint16_t w0, w1, w2;

    w0 = rd16(m, a3);                              /* 0x003CDE move.w (A3)+,D0 */
    a3 += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w0;

    w1 = rd16(m, a3);                              /* 0x003CE0 move.w (A3)+,D1 */
    a3 += 2u;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint32_t)w1;

    if (rd16(m, a4 + 0x00ACu) != 0u) {             /* 0x003CE2 tst.w A4+0xAC ; beq 003CEA */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[1] & 0x0000FFFFu); /* 0x003CE8 move.w D1,D0 */
    }

    wr16(m, a4 + 0x0046u,
         (uint16_t)(rd16(m, a4 + 0x0046u) + (uint16_t)r->d[0])); /* 0x003CEA add.w D0,A4+0x46 */

    w2 = rd16(m, a3);                              /* 0x003CEE move.w (A3)+,D0 */
    a3 += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint32_t)w2;

    wr16(m, a4 + 0x004Au,
         (uint16_t)(rd16(m, a4 + 0x004Au) + w2));   /* 0x003CF0 add.w D0,A4+0x4A */

    r->a[3] = a3;                                  /* 0x003CF4 bra.w 003DBE */
    wr32(m, a4 + 0x001Cu, a3);                     /* 0x003DBE move.l A3,A4+0x1C */

    r->a[7] = sp + 4u;                             /* 0x003DC2 rts pops the return address */
    return 0;
}
