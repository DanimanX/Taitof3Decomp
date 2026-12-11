/* ROM 0x040050: countdown timer +0x88; on expiry (<= 1), set +0x60=0x4000,
 * advance state (+0x04) to 0x040084, decay +0x64 by 1/4 and clear +0xD0; then
 * steer velocity toward angle +0x38 at speed +0x64 via 0x040942 and tail-jump
 * to tick 0x0409BA. */
#include "gl_auto.h"

int Gl_040050(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t old, w;
    int32_t d0;

    old = rd16(m, a4 + 0x88u);                         /* 0x040050 subq.w #$1, $88(a4) */
    w = (uint16_t)(old - 1u);
    wr16(m, a4 + 0x88u, w);
    if (old <= 1u) {                                    /* 0x040054 bhi.b $40072 */
        wr16(m, a4 + 0x60u, 0x4000u);                   /* 0x040056 move.w #$4000, $60(a4) */
        wr32(m, a4 + 0x04u, 0x00040084u);               /* 0x04005C move.l #$40084, $4(a4) */
        d0 = (int32_t)rd32(m, a4 + 0x64u);              /* 0x040064 move.l $64(a4), d0 */
        d0 >>= 2;                                       /* 0x040068 asr.l #$2, d0 */
        r->d[0] = (uint32_t)d0;
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) - (uint32_t)d0); /* 0x04006A sub.l d0, $64(a4) */
        wr8(m, a4 + 0xD0u, 0u);                         /* 0x04006E sf.b $d0(a4) */
    }

    r->d[2] = rd32(m, a4 + 0x64u);                      /* 0x040072 move.l $64(a4), d2 */
    r->d[6] = rd8(m, a4 + 0x38u);                       /* 0x040076..0x040078 moveq #$0, d6 ; move.b $38(a4), d6 */

    push_long(m, r, 0x00040080u);                       /* 0x04007C jsr $40942(pc) */
    if (Gl_040942(m, r) < 0)
        return -1;

    return Gl_0409BA(m, r);                             /* 0x040080 jmp $409ba(pc) */
}
