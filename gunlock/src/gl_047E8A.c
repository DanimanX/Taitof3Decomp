/* ROM 0x047E8A: the mode-3 branch of the 0x047E32 sprite-script dispatcher:
 * scales the row offset and folds the packed nibble into it, then jumps to the
 * object's draw routine through $c(a3). */
#include "gl_auto.h"

/* 0x47EAE common tail: D6 = byte offset in the $8(a3) buffer, D3.w = size/
 * tint word; then jump through the object's $c(a3) entry. */
static int tail(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t target;

    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu); /* 0x047EAE move.w d6,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 2); /* 0x047EB0 lsl.w #2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) * 2u); /* 0x047EB2 add.w d3,d3 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) |
              (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[3] & 0xFFFFu)); /* 0x047EB4 add.w d3,d6 */

    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);        /* 0x047EB6 swap d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00C0u); /* 0x047EB8 andi.w #$c0 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) + 0x0012u); /* 0x047EBC */

    r->a[0] = rd32(m, a3 + 0x08u);                      /* 0x047EC0 movea.l $8(a3),a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)(r->d[6] & 0xFFFFu); /* 0x047EC4 adda.w d6,a0 */
    target = rd32(m, a3 + 0x0Cu);                       /* 0x047EC6 movea.l $c(a3),a3 */
    r->a[3] = target;
    if (target == 0x00029BD8u) {                        /* 0x047ECA jmp (a3) */
        return Gl_029BD8(m, r);                         /* it pops the caller's PC */
    }
    return -1;                                          /* target not decompiled */
}

int Gl_047E8A(const f3mem_t *m, f3regs_t *r)
{
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((r->d[6] & 0xFFFFu) << 3);
    r->d[6] = (r->d[6] & 0xFFFF0000u) |
              (uint16_t)((r->d[6] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (r->d[5] & 0xFFFFu);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 8);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | ((r->d[3] & 0xFFFFu) & 0x00F0u);
    r->d[5] = (r->d[5] & 0xFFFF0000u) | ((r->d[5] & 0xFFFFu) & 0x000Fu);
    r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);    /* swap d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[3] & 0xFFFFu);
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)((r->d[3] & 0xFFFFu) >> 3);
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              (uint16_t)((r->d[5] & 0xFFFFu) - (r->d[3] & 0xFFFFu));
    r->d[6] = (r->d[6] & 0xFFFF0000u) |
              (uint16_t)((r->d[6] & 0xFFFFu) + (r->d[5] & 0xFFFFu));
    r->d[5] = (r->d[5] << 16) | (r->d[5] >> 16);    /* swap d5 */

    return tail(m, r);                                  /* 0x047EAE..0x047ECA jmp (a3) */
}
