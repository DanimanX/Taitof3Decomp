/* ROM 0x0A2858: dead branch (both players' serial continue packets before jumping to A2A68; game never enters here). */
#include "pb_auto.h"

static int send_continue_info(const f3mem_t *m, f3regs_t *r, uint8_t tag,
                              uint32_t ret_2176, uint32_t ret_a31d6, uint32_t ret_22c4)
{
    uint32_t save_sp = r->a[7] - 16u;
    uint16_t d0w;
    int rc;

    r->a[7] = save_sp;                              /* movem.l d0-d1/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);

    d0w = rd16(m, 0x0041F776u);                     /* move.w $41f776.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    push_word(m, r, d0w);                           /* move.w d0, -(a7) */
    r->a[7] -= 2u;                                  /* move.b #tag, -(a7) */
    wr8(m, r->a[7], tag);
    push_long(m, r, ret_2176);                      /* jsr $2176.l */
    if ((rc = Pb_002176(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* addq.l #$4, a7 */

    push_long(m, r, ret_a31d6);                     /* bsr.w $a31d6 */
    if ((rc = Pb_0A31D6(m, r)) < 0) return rc;
    push_long(m, r, r->a[1]);                       /* move.l a1, -(a7) */
    r->a[7] -= 2u;                                  /* move.b #tag, -(a7) */
    wr8(m, r->a[7], tag);
    push_long(m, r, ret_22c4);                      /* jsr $22c4.l */
    if ((rc = Pb_0022C4(m, r)) < 0) return rc;
    r->a[7] += 6u;                                  /* addq.l #$6, a7 */

    r->d[0] = rd32(m, save_sp + 0u);                /* movem.l (a7)+, d0-d1/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[7] += 16u;
    return 0;
}

int Pb_0A2858(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    rc = send_continue_info(m, r, 0u, 0x000A286Eu, 0x000A2874u, 0x000A2880u); /* 0x0A2858..0x0A2882 */
    if (rc < 0) return rc;
    rc = send_continue_info(m, r, 1u, 0x000A289Cu, 0x000A28A2u, 0x000A28AEu); /* 0x0A2886..0x0A28B0 */
    if (rc < 0) return rc;

    wr8(m, 0x0041F863u, 1u);                        /* 0x0A28B4 move.b #$1, $41f863.l */
    wr32(m, 0x0041F6B0u, 0u);                       /* 0x0A28BC clr.l $41f6b0.l */
    wr32(m, 0x0041F6B4u, 0u);                       /* 0x0A28C2 clr.l $41f6b4.l */
    r->pc = 0x000A2A68u;                            /* 0x0A28C8 bra.w $a2a68 */
    return 0;
}
