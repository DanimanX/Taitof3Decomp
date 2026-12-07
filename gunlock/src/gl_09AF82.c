/* ROM 0x09AF82: allocator-block adjust at A4: fold the +0x18 counter (forced to 0
 * when it is below 32, otherwise reduced by its own >>5 term) into +0x08, add the
 * +0x1C field into +0x0C, then clamp +0x68 to a 0x2000 minimum after taking 0x120
 * off it and add that clamped value into +0x64.  Only D0/D1 change; the rts pops
 * the caller's PC (SP = entry SP + 4). */
#include "gl_auto.h"

int Gl_09AF82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1, t;

    d0 = rd32(m, a4 + 0x18u);                    /* 0x09AF82 move.l $18(a4),d0   */
    d1 = d0;                                     /* 0x09AF86 move.l d0,d1        */
    d1 = (uint32_t)((int32_t)d0 >> 5);           /* 0x09AF88 asr.l #$5,d1        */
    if (d1 == 0u)                                /* 0x09AF8A bne.b $9AF8E        */
        d0 = 0u;                                 /* 0x09AF8C clr.l d0            */
    d0 -= d1;                                    /* 0x09AF8E sub.l d1,d0         */
    wr32(m, a4 + 0x18u, d0);                     /* 0x09AF90 move.l d0,$18(a4)   */
    t = rd32(m, a4 + 0x08u);                     /* 0x09AF94 add.l d0,$8(a4)     */
    wr32(m, a4 + 0x08u, t + d0);

    d0 = rd32(m, a4 + 0x1Cu);                    /* 0x09AF98 move.l $1c(a4),d0   */
    t = rd32(m, a4 + 0x0Cu);                     /* 0x09AF9C add.l d0,$c(a4)     */
    wr32(m, a4 + 0x0Cu, t + d0);

    d0 = rd32(m, a4 + 0x68u);                    /* 0x09AFA0 move.l $68(a4),d0   */
    d0 -= 0x120u;                                /* 0x09AFA4 subi.l #$120,d0     */
    if ((int32_t)d0 < 0x2000)                    /* 0x09AFB0 bge.b $9AFB8        */
        d0 = 0x2000u;                            /* 0x09AFB2 move.l #$2000,d0    */
    wr32(m, a4 + 0x68u, d0);                     /* 0x09AFB8 move.l d0,$68(a4)   */
    t = rd32(m, a4 + 0x64u);                     /* 0x09AFBC add.l d0,$64(a4)    */
    wr32(m, a4 + 0x64u, t + d0);

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                           /* 0x09AFC0 rts                 */
    return 0;
}
