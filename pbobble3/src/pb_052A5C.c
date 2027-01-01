/* ROM 0x052A5C: UNVERIFIED (in unver_ok.tsv; inj.py gives 0 pairs because 0x12C024 holds ROM sprite/tile data, not code): offset stack coordinates by A5+0x2FB8/A5+0x2FBC, load A0/D2 from stack frame, and call 0x12C024. */
#include "pb_auto.h"

int Pb_052A5C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x052A5C link.w a6, #$0 */
    uint32_t save_sp = a6_frame - 16u;              /* 0x052A60 movem.l d0-d2/a0, -(a7) */
    uint16_t d0w, d1w, d2w;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    d0w = rd16(m, a6_frame + 0x0Cu);                /* 0x052A64 move.w $c(a6), d0 */
    d0w = (uint16_t)(d0w - rd16(m, a5 + 0x2FB8u));  /* 0x052A68 sub.w $2fb8(a5), d0 */
    r->d[0] = set_word(r->d[0], d0w);

    d1w = rd16(m, a6_frame + 0x0Eu);                /* 0x052A6C move.w $e(a6), d1 */
    d1w = (uint16_t)(d1w - rd16(m, a5 + 0x2FBCu));  /* 0x052A70 sub.w $2fbc(a5), d1 */
    r->d[1] = set_word(r->d[1], d1w);

    d2w = rd16(m, a6_frame + 0x10u);                /* 0x052A74 move.w $10(a6), d2 */
    r->d[2] = set_word(r->d[2], d2w);
    r->a[0] = rd32(m, a6_frame + 0x08u);            /* 0x052A78 movea.l $8(a6), a0 */

    push_long(m, r, 0x00052A82u);                   /* 0x052A7C jsr $12c024.l (ROM data table, not code) */
    r->pc = 0x0012C024u;
    return 0;

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x052A82 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x052A86 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x052A88 rts */
    return 0;
}
