/* ROM 0x040004: boss limb aim step: feed $38(a4) to 0x03A982, and when the
 * resulting angle byte differs from $60(a4), advance the object to handler
 * 0x40050 with a 0x1E frame delay; then scale $64(a4) by 3/4 and tail-call
 * 0x040942 / 0x0409BA. */
#include "gl_auto.h"

int Gl_040004(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((r->sr & 4u) == 0u) {                       /* 0x040004 beq.b $4000c */
        wr16(m, a4 + 0x60u, 0x8000u);               /* 0x040006 move.w #$8000,$60(a4) */
    }

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u); /* 0x04000C move.b $60(a4),d2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0300u;            /* 0x040010 move.w #$300,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x38u); /* 0x040014 move.w $38(a4),d0 */

    push_long(m, r, 0x04001Eu);                     /* 0x040018 jsr $3a982.l */
    if (Gl_03A982(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x38u, (uint16_t)r->d[0]);         /* 0x04001E move.w d0,$38(a4) */

    {                                               /* 0x040022 asr.w #8,d0 */
        uint16_t lo = (uint16_t)((int16_t)(uint16_t)r->d[0] >> 8);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | lo;
    }
    {                                               /* 0x040024 sub.b $60(a4),d0 */
        uint8_t res = (uint8_t)((uint8_t)r->d[0] - rd8(m, a4 + 0x60u));
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | res;
        if (res == 0u) {                            /* 0x040028 bne.b $40038 */
            wr32(m, a4 + 0x04u, 0x00040050u);       /* 0x04002A move.l #$40050,$4(a4) */
            wr16(m, a4 + 0x88u, 0x001Eu);           /* 0x040032 move.w #$1e,$88(a4) */
        }
    }

    r->d[6] = (uint32_t)(uint8_t)rd8(m, a4 + 0x60u); /* 0x040038 moveq #0,d6 ; 0x04003A move.b */
    r->d[2] = rd32(m, a4 + 0x64u);                  /* 0x04003E move.l $64(a4),d2 */
    r->d[3] = r->d[2];                              /* 0x040042 move.l d2,d3 */
    r->d[3] = (uint32_t)((int32_t)r->d[3] >> 2);    /* 0x040044 asr.l #2,d3 */
    r->d[2] = r->d[2] - r->d[3];                    /* 0x040046 sub.l d3,d2 */

    push_long(m, r, 0x04004Cu);                     /* 0x040048 jsr $40942(pc) */
    if (Gl_040942(m, r) < 0)
        return -1;
    return Gl_0409BA(m, r);                         /* 0x04004C jmp $409ba(pc) */
}
