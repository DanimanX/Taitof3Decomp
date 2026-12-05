/* ROM 0x01CA96: pivot/rotation RAM clear step: D0 and D6 are zeroed and the
 * 8 bytes (D0,D6) written to 40 blocks spaced 0x400 apart at 0x630000+D5,
 * then D5 advances by 8. This is the body of the 0x01CA68 loop (the dbra at
 * 0x01CBB8 goes back there, so the capture ends on that dbra). */
#include "bb_auto.h"

int Bb_01CA96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1;
    int i;

    r->a[7] += 2u;                                             /* 0x01CA96 addq.l #$2,a7 */
    r->d[0] = 0u;                                              /* 0x01CA98 clr.l d0 */
    r->d[6] = 0u;                                              /* 0x01CA9A clr.l d6 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0x03FCu);   /* 0x01CA9C andi.w #$3fc */
    a1 = 0x630000u + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[5]; /* 0x01CAA0 lea */
    r->a[1] = a1;
    r->d[5] = (r->d[5] & 0xFFFF0000u)
            | (uint16_t)((uint16_t)r->d[5] + 8u);              /* 0x01CAA8 addq.w #$8 */
    for (i = 0; i < 40; i++) {                                 /* 0x01CAAA..0x01CBB8 */
        uint32_t ea = a1 + (uint32_t)i * 0x400u;

        wr32(m, ea, r->d[0]);                                  /* movem.l d0/d6,(ea) */
        wr32(m, ea + 4u, r->d[6]);
    }
    return 0;                              /* 0x01CBB8 dbra d1,$1ca68: captured exit */
}
