/* ROM 0x08C724: dispatch VRAM clear rect at 0x61C000 by (D0 & 3) via jump table 0x08C73A, preserving D0. */
#include "pb_auto.h"

/* ROM 0x08C780: clear VRAM rect at 0x61C000 using header 0x0B8268 via Pb_005654. */
static int sub_08C780(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0061C000u);                   /* 0x08C780 pea.l $61c000.l */
    push_long(m, r, 0x000B8268u);                   /* 0x08C786 move.l #$b8268, -(a7) */
    push_long(m, r, 0x0008C792u);                   /* 0x08C78C jsr $5654.l */
    if (Pb_005654(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x08C792 lea.l $8(a7), a7 */
    r->a[7] += 4u;                                  /* 0x08C796 rts */
    return 0;
}

/* ROM 0x08C798: clear VRAM rect at 0x61C000 using header 0x0B8B2A via Pb_005654. */
static int sub_08C798(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0061C000u);                   /* 0x08C798 pea.l $61c000.l */
    push_long(m, r, 0x000B8B2Au);                   /* 0x08C79E move.l #$b8b2a, -(a7) */
    push_long(m, r, 0x0008C7AAu);                   /* 0x08C7A4 jsr $5654.l */
    if (Pb_005654(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x08C7AA lea.l $8(a7), a7 */
    r->a[7] += 4u;                                  /* 0x08C7AE rts */
    return 0;
}

/* ROM 0x08C7B0: clear VRAM rect at 0x61C000 using header 0x0B93EC via Pb_005654. */
static int sub_08C7B0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0061C000u);                   /* 0x08C7B0 pea.l $61c000.l */
    push_long(m, r, 0x000B93ECu);                   /* 0x08C7B6 move.l #$b93ec, -(a7) */
    push_long(m, r, 0x0008C7C2u);                   /* 0x08C7BC jsr $5654.l */
    if (Pb_005654(m, r) < 0) {
        return -1;
    }
    r->a[7] += 8u;                                  /* 0x08C7C2 lea.l $8(a7), a7 */
    r->a[7] += 4u;                                  /* 0x08C7C6 rts */
    return 0;
}

int Pb_08C724(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint16_t idx = (uint16_t)(d0 & 0x0003u);
    uint32_t target;

    push_long(m, r, d0);                            /* 0x08C724 movem.l d0, -(a7) */
    r->d[0] = set_word(d0, idx);                    /* 0x08C728 andi.w #$3, d0 */
    target = rd32(m, 0x0008C73Au + (uint32_t)idx * 4u);
    push_long(m, r, 0x0008C732u);                   /* 0x08C72C jsr ([$8c73a, pc, d0.w * 4]) */
    switch (target) {
    case 0x0008C74Au:
        if (Pb_08C74A(m, r) < 0) return -1;
        break;
    case 0x0008C780u:
        if (sub_08C780(m, r) < 0) return -1;
        break;
    case 0x0008C798u:
        if (sub_08C798(m, r) < 0) return -1;
        break;
    case 0x0008C7B0u:
        if (sub_08C7B0(m, r) < 0) return -1;
        break;
    default:
        return -1;
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x08C734 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x08C738 rts */
    return 0;
}
