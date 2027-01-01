/* ROM 0x099B82: play sound 3, snap Y to 0x64 and draw pair, set bit 3 of A5-0x3EE, spawn 09999C, set angle 0x40 and advance state to 0x099BCA. */
#include "pb_auto.h"

/* Local helper for Pb_08A49C supporting 09999C (not counted here). */
static int sub_08A49C_9999C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    int rc;

    if (fn != 0x0009999Cu) {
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

    while ((int16_t)rd16(m, a5 + 0x2414u) < 0x0080) {
        if (rd32(m, r->a[6]) == 0u) {
            wr32(m, r->a[6], fn);
            push_long(m, r, 0x0008A4C4u);
            if ((rc = Pb_09999C(m, r)) < 0) return rc;
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        wr16(m, a5 + 0x2414u, (uint16_t)(rd16(m, a5 + 0x2414u) + 1u));
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_099B82(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0;
    int rc;

    push_word(m, r, 0x0003u);                       /* 0x099B82 move.w #$3, -(a7) */
    push_long(m, r, 0x00099B8Cu);                   /* 0x099B86 jsr $3c72.l */
    if ((rc = Pb_003C72(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x099B8C lea.l $2(a7), a7 */

    wr16(m, a4 + 0x0Cu, 0x0064u);                   /* 0x099B90 move.w #$64, $c(a4) */
    push_long(m, r, 0x00099B9Au);                   /* 0x099B96 bsr.w $99a8a */
    if ((rc = Pb_099A8A(m, r)) < 0) return rc;

    push_long(m, r, r->d[0]);                       /* 0x099B9A movem.l d0, -(a7) */
    d0 = rd32(m, a5 - 0x03EEu);                     /* 0x099B9E move.l -$3ee(a5), d0 */
    d0 |= 0x00000008u;                              /* 0x099BA2 bset.b #$3, d0 */
    wr32(m, a5 - 0x03EEu, d0);                      /* 0x099BA6 move.l d0, -$3ee(a5) */
    r->d[0] = rd32(m, r->a[7]);                     /* 0x099BAA movem.l (a7)+, d0 */
    r->a[7] += 4u;

    push_long(m, r, 0x0009999Cu);                   /* 0x099BAE move.l #$9999c, -(a7) */
    push_long(m, r, 0x00099BBAu);                   /* 0x099BB4 jsr $8a49c.l */
    if ((rc = sub_08A49C_9999C(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x099BBA addq.w #$4, a7 */

    wr16(m, a4 + 0x26u, 0x0040u);                   /* 0x099BBC move.w #$40, $26(a4) */
    wr32(m, a6, 0x00099BCAu);                       /* 0x099BC2 move.l #$99bca, (a6) */
    r->a[7] += 4u;                                  /* 0x099BC8 rts */
    return 0;
}
