/* ROM 0x0005B2: initialize CACR, clear 0x4A0004/0x4A0014, reset sprite RAM via 0x002864 and Pb_00294C, clear tilemaps via 0x00593C, and halt at 0x0005D2. */
#include "pb_auto.h"

/* ROM 0x002864: reset sprite RAM buffers 0x600000/0x608000 and 0x603FF0/0x60BFF0 based on A5-0x628. */
static int sub_002864(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 28u;
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2;
    uint16_t d0w, d3w;
    uint32_t d1, d2;
    int rc;

    r->a[7] = save_sp;                              /* 0x002864 movem.l d0-d3/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->a[0]);
    wr32(m, save_sp + 20u, r->a[1]);
    wr32(m, save_sp + 24u, r->a[2]);

    wr16(m, a5 - 0x23F6u, 0u);                      /* 0x002868 clr.w -$23f6(a5) */
    push_long(m, r, 0x00002870u);                   /* 0x00286C bsr.w $291e */
    rc = Pb_00291E(m, r);
    if (rc < 0) {
        return rc;
    }

    a0 = 0x00600000u;                               /* 0x002870 lea.l $600000.l, a0 */
    a1 = 0x00600010u;                               /* 0x002876 lea.l $600010.l, a1 */
    a2 = 0x00600020u;                               /* 0x00287C lea.l $600020.l, a2 */

    d0w = rd16(m, a5 - 0x0628u) & 1u;               /* 0x002882..0x002886 */
    d1 = rd32(m, 0x00002916u + (uint32_t)d0w * 4u); /* 0x00288A move.l $2916(pc, d0.w*4), d1 */
    d0w = (uint16_t)((d0w >> 3) | (d0w << 13));     /* 0x002892 ror.w #$3, d0 */
    wr16(m, a5 - 0x2400u, d0w);                     /* 0x002898 move.w d0, -$2400(a5) */

    d3w = 1u;                                       /* 0x00289C move.w #$1, d3 */
    do {
        wr16(m, a0 + 2u, 0xFFFFu);                  /* 0x0028A0 move.w #$ffff, $2(a0) */
        wr16(m, a0 + 6u, 0x8000u);                  /* 0x0028A6 move.w #$8000, $6(a0) */
        wr16(m, a0 + 0x0Au, d0w);                   /* 0x0028AC move.w d0, $a(a0) */
        wr16(m, a1 + 2u, 0xFFFFu);                  /* 0x0028B0 move.w #$ffff, $2(a1) */
        d1 |= 0xA0000000u;                          /* 0x0028B6 ori.l #$a0000000, d1 */
        wr32(m, a1 + 4u, d1);                       /* 0x0028BC move.l d1, $4(a1) */
        wr16(m, a2 + 2u, 0xFFFFu);                  /* 0x0028C0 move.w #$ffff, $2(a2) */
        d2 = 0x50000000u;                           /* 0x0028C6 move.l #$50000000, d2 */
        wr32(m, a2 + 4u, d2);                       /* 0x0028CC move.l d2, $4(a2) */
        a0 += 0x8000u;                              /* 0x0028D0 lea.l $8000(a0), a0 */
        a1 += 0x8000u;                              /* 0x0028D8 lea.l $8000(a1), a1 */
        a2 += 0x8000u;                              /* 0x0028E0 lea.l $8000(a2), a2 */
        d3w = (uint16_t)(d3w - 1u);                 /* 0x0028E8 dbra d3, $28a0 */
    } while (d3w != 0xFFFFu);

    a0 = 0x00603FF0u;                               /* 0x0028EC lea.l $603ff0.l, a0 */
    wr32(m, a0 + 0u, 0u);                           /* 0x0028F2..0x0028F6 */
    wr32(m, a0 + 4u, 0u);
    wr32(m, a0 + 8u, 0u);
    wr16(m, a0 + 12u, 0x83FFu);                     /* 0x0028F8 move.w #$83ff, (a0)+ */
    wr16(m, a0 + 14u, 0u);                          /* 0x0028FC clr.w (a0) */

    a0 = 0x0060BFF0u;                               /* 0x0028FE lea.l $60bff0.l, a0 */
    wr32(m, a0 + 0u, 0u);                           /* 0x002904..0x002908 */
    wr32(m, a0 + 4u, 0u);
    wr32(m, a0 + 8u, 0u);
    wr16(m, a0 + 12u, 0x8BFFu);                     /* 0x00290A move.w #$8bff, (a0)+ */
    wr16(m, a0 + 14u, 0u);                          /* 0x00290E clr.w (a0) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x002910 movem.l (a7)+, d0-d3/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->a[0] = rd32(m, save_sp + 16u);
    r->a[1] = rd32(m, save_sp + 20u);
    r->a[2] = rd32(m, save_sp + 24u);
    r->a[7] = sp + 4u;                              /* 0x002914 rts */
    return 0;
}

/* ROM 0x00593C: clear all playfield and text planes (Pb_00580C, Pb_00585C, Pb_005886, Pb_0058B0, Pb_0058DA). */
static int sub_00593C(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x00005940u);                   /* 0x00593C jsr $580c.w */
    if ((rc = Pb_00580C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005944u);                   /* 0x005940 jsr $585c.w */
    if ((rc = Pb_00585C(m, r)) < 0) return rc;
    push_long(m, r, 0x00005948u);                   /* 0x005944 jsr $5886.w */
    if ((rc = Pb_005886(m, r)) < 0) return rc;
    push_long(m, r, 0x0000594Cu);                   /* 0x005948 jsr $58b0.w */
    if ((rc = Pb_0058B0(m, r)) < 0) return rc;
    push_long(m, r, 0x00005950u);                   /* 0x00594C jsr $58da.w */
    if ((rc = Pb_0058DA(m, r)) < 0) return rc;

    r->a[7] += 4u;                                  /* 0x005950 rts */
    return 0;
}

int Pb_0005B2(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    /* 0x0005B2 movec d0, cacr (no architectural effect on GPRs/RAM in f3regs_t) */
    wr8(m, 0x004A0004u, 0u);                        /* 0x0005B6 move.b #$0, $4a0004.l */
    wr8(m, 0x004A0014u, 0u);                        /* 0x0005BE move.b #$0, $4a0014.l */

    push_long(m, r, 0x000005CAu);                   /* 0x0005C6 jsr $2864.w */
    if ((rc = sub_002864(m, r)) < 0) return rc;

    push_long(m, r, 0x000005CEu);                   /* 0x0005CA jsr $294c.w */
    if ((rc = Pb_00294C(m, r)) < 0) return rc;

    push_long(m, r, 0x000005D2u);                   /* 0x0005CE jsr $593c.w */
    if ((rc = sub_00593C(m, r)) < 0) return rc;

    /* 0x0005D2 jmp $5d2.l: capture stops at halt loop, SP stays at entry_SP. */
    return 0;
}
