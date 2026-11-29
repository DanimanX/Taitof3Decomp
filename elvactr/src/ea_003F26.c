/* ROM 0x003F26: zero-fill 128 words (0x100 bytes) starting at A4.
 *
 *   003F26  movea.l a4,a0            ; A0 = A4 (block pointer)
 *   003F28  move.w  #$7f,d2          ; low word of D2 = 0x007F (DBcc count)
 *   003F2C  moveq   #0,d1            ; D1 = 0 (fill value), whole long
 *   003F2E  move.w  d1,(a0)+         ; loop body: store word 0, A0 += 2
 *   003F30  dbra    d2,$3f2e         ; 0x80 iterations (0x7F down to 0)
 *   003F34  rts
 *
 * Leaves: A0 = A4 + 0x100, D1 = 0, low word of D2 = 0xFFFF (DBcc exhausted),
 * high word of D2 untouched. No stack frame beyond the rts popping the PC. */
#include "ea_auto.h"

int Ea_003F26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint16_t count;

    a0 = r->a[4];                                    /* 0x003F26 movea.l a4,a0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x007Fu;     /* 0x003F28 move.w #$7f,d2 */
    r->d[1] = 0u;                                    /* 0x003F2C moveq #0,d1 */

    count = (uint16_t)r->d[2];
    for (;;) {
        wr16(m, a0, (uint16_t)r->d[1]);              /* 0x003F2E move.w d1,(a0)+ */
        a0 += 2u;
        if (count == 0u) {                           /* 0x003F30 dbra d2 */
            count = 0xFFFFu;
            break;
        }
        count--;
    }

    r->d[2] = (r->d[2] & 0xFFFF0000u) | count;
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;                          /* 0x003F34 rts pops the caller's PC */
    return 0;
}
