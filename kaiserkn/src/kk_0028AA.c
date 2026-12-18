/* ROM 0x0028AA: allocate a palette fade task slot (8 slots at A5-0x1E30, stride 0x19A) with handler 0x002992. */
#include "kk_auto.h"

/* ROM 0x0028E2: find first free palette task slot (handler == 0); returns Z=1 (0) if found, else non-zero. */
static int sKk_0028E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[5] - 0x1E30u;                               /* 0x0028E2 lea.l -$1e30(a5),a1 */
    uint16_t cnt = 7u;                                             /* 0x0028E6 moveq #$7,d1 */
    int found = 0;

    do {
        if (rd32(m, a1) == 0u) {                                   /* 0x0028E8 tst.l (a1) ; 0x0028EA beq.b $28f4 */
            found = 1;
            break;
        }
        a1 += 0x19Au;                                              /* 0x0028EC lea.l $19a(a1),a1 */
    } while (cnt-- != 0u);                                         /* 0x0028F0 dbra d1,$28e8 */

    r->a[1] = a1;
    r->d[1] = (found != 0) ? cnt : ((r->d[1] & 0xFFFF0000u) | cnt);
    r->a[7] += 4u;                                                 /* 0x0028F4 rts */
    return found ? 0 : 1;
}

/* ROM 0x0028F6: assign next non-zero task sequence ID (A5-0x490) to slot+4. */
static int sKk_0028F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t id = (uint16_t)(rd16(m, a5 - 0x0490u) + 1u);          /* 0x0028F6 addq.w #$1,-$490(a5) */
    if (id == 0u) {                                                /* 0x0028FA bne.b $2902 */
        id = 1u;                                                   /* 0x0028FC move.w #$1,-$490(a5) */
    }
    wr16(m, a5 - 0x0490u, id);
    wr16(m, r->a[1] + 4u, id);                                     /* 0x002902 move.w -$490(a5),$4(a1) */
    r->a[7] += 4u;                                                 /* 0x002908 rts */
    return 0;
}

int Kk_0028AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    int z_neq;

    r->a[7] = sp - 4u;                                             /* 0x0028AA move.l d1,-(a7) */
    wr32(m, r->a[7], r->d[1]);

    push_long(m, r, 0x000028AEu);                                  /* 0x0028AC bsr.b $28e2 */
    z_neq = sKk_0028E2(m, r);
    if (z_neq == 0) {                                              /* 0x0028AE bne.b $28dc */
        uint32_t a1 = r->a[1];
        uint32_t d1_orig = rd32(m, r->a[7]);                       /* 0x0028B6 move.l (a7),d1 */
        wr32(m, a1, 0x00002992u);                                  /* 0x0028B0 move.l #$2992,(a1) */
        r->d[1] = d1_orig;
        wr32(m, a1 + 6u, r->d[0]);                                 /* 0x0028B8 movem.l d0-d1/a0,$6(a1) */
        wr32(m, a1 + 10u, d1_orig);
        wr32(m, a1 + 14u, r->a[0]);
        wr32(m, a1 + 0x12u, 0x00002E3Au);                          /* 0x0028BE move.l #$2e3a,$12(a1) */
        if ((int32_t)r->d[0] < 0) {                                /* 0x0028C6 tst.l d0 ; 0x0028C8 bpl.b $28d2 */
            wr32(m, a1 + 0x12u, 0x0000298Au);                      /* 0x0028CA move.l #$298a,$12(a1) */
        }
        push_long(m, r, 0x000028D4u);                              /* 0x0028D2 bsr.b $28f6 */
        sKk_0028F6(m, r);
        r->a[1] += 4u;                                             /* 0x0028D4 addq.l #$4,a1 */
        wr16(m, a5 - 0x048Eu, (uint16_t)(rd16(m, a5 - 0x048Eu) + 1u)); /* 0x0028D6 addq.w #$1,-$48e(a5) */
        r->d[1] = 0u;                                              /* 0x0028DA moveq #$0,d1 */
    }

    r->d[1] = rd32(m, r->a[7]);                                    /* 0x0028DC movem.l (a7)+,d1 */
    r->a[7] = sp + 4u;                                             /* 0x0028E0 rts */
    return 0;
}
