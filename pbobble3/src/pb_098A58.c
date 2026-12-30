/* ROM 0x098A58: register coroutine 0x098B0E in slot 1 via 0x08A648, set D7=0x1F, and advance A5-0x3DA to 0x098A74. */
#include "pb_auto.h"

/* ROM 0x08A648: install coroutine handler A0 into slot D0.w (A5-0x3D6) and set bit D0 in mask A5-0x3EA. */
static int sub_08A648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)r->d[0];
    uint32_t a1 = a5 - 0x03D6u;                     /* 0x08A64C lea.l -$3d6(a5), a1 */
    uint32_t d1;

    r->a[7] -= 8u;                                  /* 0x08A648 movem.l d1/a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    wr32(m, a1 + (uint32_t)((int32_t)(int16_t)d0w * 4), r->a[0]); /* 0x08A650 move.l a0, (a1, d0.w * 4) */
    d1 = rd32(m, a5 - 0x03EAu);                     /* 0x08A654 move.l -$3ea(a5), d1 */
    d1 |= (1u << (r->d[0] & 31u));                  /* 0x08A658 bset.b d0, d1 */
    wr32(m, a5 - 0x03EAu, d1);                      /* 0x08A65A move.l d1, -$3ea(a5) */

    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x08A65E movem.l (a7)+, d1/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x08A662 rts */
    return 0;
}

int Pb_098A58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 1u;                                   /* 0x098A58 moveq #$1, d0 */
    r->a[0] = 0x00098B0Eu;                          /* 0x098A5A lea.l $98b0e.l, a0 */
    push_long(m, r, 0x00098A66u);                   /* 0x098A60 jsr $8a648.l */
    if (sub_08A648(m, r) != 0)
        return -1;

    r->d[7] = set_word(r->d[7], 0x001Fu);           /* 0x098A66 move.w #$1f, d7 */
    wr32(m, a5 - 0x03DAu, 0x00098A74u);             /* 0x098A6A move.l #$98a74, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x098A72 rts */
    return 0;
}
