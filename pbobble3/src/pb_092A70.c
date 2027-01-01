/* ROM 0x092A70: draw sprite D5 via Pb_002A70, abort to 0x000929FC if A5+0x3026 != 0, loop D7 to 0x00092A1E, or spawn 0x00092AC8 via Pb_08A49C and branch to 0x00092968. */
#include "pb_auto.h"

/* partial 0x08A49C (not counted): allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke 0x092AC8 (missing from Pb_08A49C switch). */
static int sub_08A49C_92AC8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    if (fn != 0x00092AC8u) {
        return Pb_08A49C(m, r);
    }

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
            uint32_t a4 = r->a[4];
            uint32_t a6 = r->a[6];

            wr32(m, a6, fn);
            push_long(m, r, 0x0008A4C4u);

            /* 0x092AC8..0x092AD2 (not counted) */
            wr32(m, a4 + 0u, r->d[0]);
            wr32(m, a4 + 4u, r->d[1]);
            wr32(m, a4 + 8u, r->d[2]);
            wr32(m, a6, 0x00092AD4u);
            r->a[7] += 4u;
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u);
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x0080) {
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

int Pb_092A70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;
    int rc;

    push_long(m, r, r->d[0]);                       /* 0x092A70 movem.l d0, -(a7) */
    push_word(m, r, (uint16_t)r->d[6]);             /* 0x092A74 move.w d6, -(a7) */
    push_word(m, r, 0x01ACu);                       /* 0x092A76 move.w #$1ac, -(a7) */
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x092A7A move.w d1, -(a7) */
    push_word(m, r, (uint16_t)r->d[0]);             /* 0x092A7C move.w d0, -(a7) */
    push_word(m, r, 0u);                            /* 0x092A7E move.w #$0, -(a7) */
    push_long(m, r, r->d[5]);                       /* 0x092A82 move.l d5, -(a7) */
    push_long(m, r, 0x00092A8Au);                   /* 0x092A84 jsr $2a70.l */
    if ((rc = Pb_002A70(m, r)) < 0) return rc;
    r->a[7] += 0x0Eu;                               /* 0x092A8A lea.l $e(a7), a7 */

    r->d[0] = rd32(m, r->a[7]);                     /* 0x092A8E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);    /* 0x092A92 swap d1 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);    /* 0x092A94 swap d0 */

    if (rd8(m, a5 + 0x3026u) != 0u) {               /* 0x092A96..0x092A9A tst.b $3026(a5) ; bne.w $929fc */
        r->pc = 0x000929FCu;
        return 0;
    }

    cnt = (uint16_t)((uint16_t)r->d[7] - 1u);       /* 0x092A9E dbra d7, $92a1e */
    r->d[7] = set_word(r->d[7], cnt);
    if (cnt != 0xFFFFu) {
        r->pc = 0x00092A1Eu;
        return 0;
    }

    push_long(m, r, 0x00092AC8u);                   /* 0x092AA2 move.l #$92ac8, -(a7) */
    push_long(m, r, 0x00092AAEu);                   /* 0x092AA8 jsr $8a49c.l */
    if ((rc = sub_08A49C_92AC8(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x092AAE addq.w #$4, a7 */

    r->pc = 0x00092968u;                            /* 0x092AB0 bra.w $92968 */
    return 0;
}
