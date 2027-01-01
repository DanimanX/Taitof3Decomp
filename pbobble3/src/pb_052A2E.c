/* ROM 0x052A2E: UNVERIFIED (in unver_ok.tsv; callee 0x12BFE4 holds ROM data table, not code): subtract A5+0x2FB8/0x2FBC offsets from stack args and call 0x12BFE4. */
#include "pb_auto.h"

int Pb_052A2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 16u;
    uint16_t d0w, d1w, d2w;
    uint32_t a0;

    wr32(m, a6_frame, r->a[6]);                     /* 0x052A2E link.w a6, #$0 */
    r->a[6] = a6_frame;

    r->a[7] = save_sp;                              /* 0x052A32 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    d0w = (uint16_t)(rd16(m, a6_frame + 0x0Cu) - rd16(m, a5 + 0x2FB8u)); /* 0x052A36..0x052A3A */
    d1w = (uint16_t)(rd16(m, a6_frame + 0x0Eu) - rd16(m, a5 + 0x2FBCu)); /* 0x052A3E..0x052A42 */
    d2w = rd16(m, a6_frame + 0x10u);                /* 0x052A46 move.w $10(a6), d2 */
    a0 = rd32(m, a6_frame + 0x08u);                 /* 0x052A4A movea.l $8(a6), a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] = a0;

    push_long(m, r, 0x00052A54u);                   /* 0x052A4E jsr $12bfe4.l (ROM data table, not code) */
    r->pc = 0x0012BFE4u;
    return 0;

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x052A54 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x052A58 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x052A5A rts */
    return 0;
}
