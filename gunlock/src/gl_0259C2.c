/* ROM 0x0259C2: return 1 if (D0,D1) is inside P1 box, 2 if inside P2 box, else 0 */
#include "gl_auto.h"

static int point_in_player_box(const f3mem_t *m, f3regs_t *r, uint32_t base_off)
{
    /* 0x0259CA cmp.l -base_off(a5),d1 ; bge.b */
    if ((int32_t)r->d[1] >= (int32_t)rd32(m, r->a[5] - base_off)) {
        return 0;
    }
    /* 0x0259D0 cmp.l -(base_off+4)(a5),d1 ; blt.b */
    if ((int32_t)r->d[1] < (int32_t)rd32(m, r->a[5] - (base_off + 4u))) {
        return 0;
    }
    /* 0x0259D6 cmp.l -(base_off+8)(a5),d0 ; bge.b */
    if ((int32_t)r->d[0] >= (int32_t)rd32(m, r->a[5] - (base_off + 8u))) {
        return 0;
    }
    /* 0x0259DC cmp.l -(base_off+12)(a5),d0 ; blt.b */
    if ((int32_t)r->d[0] < (int32_t)rd32(m, r->a[5] - (base_off + 0x0Cu))) {
        return 0;
    }
    return 1;
}

int Gl_0259C2(const f3mem_t *m, f3regs_t *r)
{
    uint8_t active = rd8(m, r->a[5] - 0x34EEu);

    /* 0x0259C2 btst.b #$0,-$34ee(a5) ; beq.b $259e6 */
    if ((active & 1u) && point_in_player_box(m, r, 0x3470u)) {
        /* 0x0259E2 moveq #$1,d0 ; rts */
        r->d[0] = 1u;
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0259E6 btst.b #$1,-$34ee(a5) ; beq.b $25a0a */
    if ((active & 2u) && point_in_player_box(m, r, 0x3370u)) {
        /* 0x025A06 moveq #$2,d0 ; rts */
        r->d[0] = 2u;
        r->a[7] += 4u;
        return 0;
    }
    /* 0x025A0A moveq #$0,d0 ; rts */
    r->d[0] = 0u;
    r->a[7] += 4u;
    return 0;
}
