/* ROM 0x05C0BC: tick the first active trail slot, or clear the exhausted trail. */
#include "gl_auto.h"

int Gl_05C0BC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];

    r->a[0] = a4 + 0x60u;                                /* 0x05C0BC lea.l $60(a4),a0 */
    r->d[1] = 0x23u;                                     /* 0x05C0C0 moveq #$23,d1 */
    do {
        if (rd8(m, r->a[0]) != 0u) {                     /* 0x05C0C2, 0x05C0C4 */
            const uint8_t counter = (uint8_t)(rd8(m, a4 + 0x37u) + 1u);
            wr8(m, a4 + 0x37u, counter);                 /* 0x05C08C addq.b #1,$37(a4) */
            if (counter & 1u) {                          /* 0x05C090, 0x05C096 */
                r->a[7] += 4u;                           /* 0x05C0AE rts */
                return 0;
            }
            r->d[0] = (uint32_t)((int32_t)rd32(m, a4 + 0x10u) >> 8); /* 0x05C09A, 0x05C09E */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x100u)); /* 0x05C0A0 */
            r->a[0] = 0x05C0D2u;                         /* 0x05C0A4 lea.l $5c0d2(pc),a0 */
            return Gl_02941E(m, r);                     /* 0x05C0A8 jmp $2941e.l */
        }
        r->a[0] += 8u;                                   /* 0x05C0C6 lea.l $8(a0),a0 */
        r->d[1] = (uint16_t)(r->d[1] - 1u);               /* 0x05C0CA dbra d1,$5c0c2 */
    } while (r->d[1] != 0xFFFFu);

    wr16(m, a4, 0u);                                     /* 0x05C0CE clr.w (a4) */
    r->a[7] += 4u;                                       /* 0x05C0D0 rts */
    return 0;
}
