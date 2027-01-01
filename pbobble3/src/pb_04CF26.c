/* ROM 0x04CF26: draw status header and per-player credit strings via 0x12BFE4 when 0x1FFFFE != 1. */
#include "pb_auto.h"

int Pb_04CF26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp;
    int rc;

    /* Mid-routine entries for captures: 0x04CF4C jumps to ROM data 0x12BFE4, so the game never reaches 0x04CF52..0x04CF6E. */
    switch (r->pc) {
    case 0x04CF52u:
        goto L_04CF52;
    case 0x04CF62u:
        goto L_04CF62;
    default:
        break;
    }

    save_sp = sp - 52u;
    r->a[7] = save_sp;                              /* 0x04CF26 movem.l d0-d7/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);
    wr32(m, save_sp + 40u, r->a[2]);
    wr32(m, save_sp + 44u, r->a[3]);
    wr32(m, save_sp + 48u, r->a[4]);

    if (rd16(m, 0x001FFFFEu) != 1u) {               /* 0x04CF2A..0x04CF32 cmpi.w #$1, $1ffffe.l ; beq.w $4cf6a */
        r->a[0] = 0x0012EABEu;                      /* 0x04CF36 lea.l $12eabe.l, a0 */
        r->d[0] = set_word(r->d[0], 0x003Cu);       /* 0x04CF3C move.w #$3c, d0 */
        r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x2F28u)); /* 0x04CF40 move.w $2f28(a5), d1 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 0x0028u)); /* 0x04CF44 addi.w #$28, d1 */
        r->d[2] = set_word(r->d[2], 0x0126u);       /* 0x04CF48 move.w #$126, d2 */
        push_long(m, r, 0x0004CF52u);               /* 0x04CF4C jsr $12bfe4.l (ROM data, not code) */
        r->pc = 0x0012BFE4u;
        return 0;

L_04CF52:
        if (rd16(m, 0x0041F76Cu) == 2u) {           /* 0x04CF52..0x04CF5A cmpi.w #$2, $41f76c.l ; beq.w $4cf66 */
            push_long(m, r, 0x0004CF6Au);           /* 0x04CF66 (no capture reaches it yet, not counted) bsr.w $4cf70 */
            if ((rc = Pb_04CF70(m, r)) < 0) {
                return rc;
            }
            if (r->pc == 0x0012BFE4u) {
                return 0;
            }
        } else {
            push_long(m, r, 0x0004CF62u);           /* 0x04CF5E bsr.w $4cf9c */
            if ((rc = Pb_04CF9C(m, r)) < 0) {
                return rc;
            }
            if (r->pc == 0x0000280Eu || r->pc == 0x0012BFE4u) {
                return 0;
            }
L_04CF62:
            goto L_04CF6A;                          /* 0x04CF62 bra.w $4cf6a */
        }
    }

L_04CF6A:
    save_sp = r->a[7];                              /* 0x04CF6A movem.l (a7)+, d0-d7/a0-a4 */
    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[3] = rd32(m, save_sp + 44u);
    r->a[4] = rd32(m, save_sp + 48u);
    r->a[7] = save_sp + 52u;
    r->pc = rd32(m, r->a[7]);                       /* 0x04CF6E rts */
    r->a[7] += 4u;
    return 0;
}
