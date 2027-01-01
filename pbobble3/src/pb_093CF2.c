/* ROM 0x093CF2: decrement object timer $2A(A4); when expired, spawn two 093F7A sprite objects via Pb_08A49C, reset timer to 0x30B, and transition to state 093D56. */
#include "pb_auto.h"

/* partial 093F7A (not counted): init sprite object A4 from D0-D5/D7 and script 0x944C0 via Pb_08A414, set $28(A4) if X < 0, and arm 093FBE in (A6). */
static int sub_093F7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int rc;

    wr16(m, a4 + 0x08u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x0Cu, (uint16_t)r->d[1]);
    wr16(m, a4 + 0x0Au, 0u);
    wr16(m, a4 + 0x0Eu, 0u);
    wr32(m, a4 + 0x10u, r->d[2]);
    wr32(m, a4 + 0x14u, r->d[3]);
    wr16(m, a4 + 0x20u, (uint16_t)r->d[4]);
    wr16(m, a4 + 0x22u, (uint16_t)r->d[5]);
    wr16(m, a4 + 0x2Au, (uint16_t)r->d[7]);

    push_long(m, r, a4);
    push_long(m, r, 0x000944C0u);
    push_long(m, r, 0x00093FACu);
    if ((rc = Pb_08A414(m, r)) < 0) return rc;
    r->a[7] += 8u;

    wr8(m, a4 + 0x28u, ((int16_t)rd16(m, a4 + 0x08u) < 0) ? 0xFFu : 0x00u);
    wr32(m, r->a[6], 0x00093FBEu);
    r->a[7] += 4u;
    return 0;
}

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke sub_093F7A. */
static int sub_08A49C_093F7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);
            push_long(m, r, 0x0008A4C4u);
            if (target == 0x00093F7Au) {
                int rc = sub_093F7A(m, r);
                if (rc < 0) return rc;
            } else {
                return -1;
            }
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u);
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_093CF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t timer;
    int rc;

    timer = (int16_t)(rd16(m, a4 + 0x2Au) - 1u);     /* 0x093CF2 subq.w #$1, $2a(a4) */
    wr16(m, a4 + 0x2Au, (uint16_t)timer);
    if (timer >= 0) {                               /* 0x093CF6 bpl.b $93cea */
        /* tail at 0x093CEA..0x093CF0 belongs to Pb_093C64 (not counted) */
        wr32(m, r->a[6], 0x00093CF2u);
        r->a[7] += 4u;
        return 0;
    }

    r->d[0] = set_word(r->d[0], 0x0180u);           /* 0x093CF8 move.w #$180, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093CFC move.w #$b0, d1 */
    r->d[2] = 0xFFFF8000u;                          /* 0x093D00 move.l #$ffff8000, d2 */
    r->d[3] = 0u;                                   /* 0x093D06 moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x093D08 moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B1u);           /* 0x093D0A move.w #$1b1, d5 */
    r->d[7] = set_word(r->d[7], 0x003Cu);           /* 0x093D0E move.w #$3c, d7 */
    push_long(m, r, 0x00093F7Au);                   /* 0x093D12 move.l #$93f7a, -(a7) */
    push_long(m, r, 0x00093D1Eu);                   /* 0x093D18 jsr $8a49c.l */
    if ((rc = sub_08A49C_093F7A(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093D1E addq.w #$4, a7 */

    r->d[0] = set_word(r->d[0], 0xFFC0u);           /* 0x093D20 move.w #$ffc0, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x093D24 move.w #$b0, d1 */
    r->d[2] = 0x00008000u;                          /* 0x093D28 move.l #$8000, d2 */
    r->d[3] = 0u;                                   /* 0x093D2E moveq #$0, d3 */
    r->d[4] = 0u;                                   /* 0x093D30 moveq #$0, d4 */
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x093D32 move.w #$1b0, d5 */
    r->d[7] = set_word(r->d[7], 0x003Cu);           /* 0x093D36 move.w #$3c, d7 */
    push_long(m, r, 0x00093F7Au);                   /* 0x093D3A move.l #$93f7a, -(a7) */
    push_long(m, r, 0x00093D46u);                   /* 0x093D40 jsr $8a49c.l */
    if ((rc = sub_08A49C_093F7A(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093D46 addq.w #$4, a7 */

    wr16(m, a4 + 0x2Au, 0x030Bu);                   /* 0x093D48 move.w #$30b, $2a(a4) */
    wr32(m, r->a[6], 0x00093D56u);                  /* 0x093D4E move.l #$93d56, (a6) */
    r->a[7] += 4u;                                  /* 0x093D54 rts */
    return 0;
}
