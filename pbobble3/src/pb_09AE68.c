/* ROM 0x09AE68: allocate four ending object slots ($9aec8, $9b114, $9b1ac, $9b4fa) via 0x08A49C and advance state A5-0x3DA to $9AEAA. */
#include "pb_auto.h"

/* partial 0x08A49C (not counted here): allocate first free slot in A5+0xA10 (128 slots, 0x30-byte data at A5+0xC10) and run the four 8-byte state-init stubs missing from Pb_08A49C's switch. */
static int sub_08A49C_09AE68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);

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
            switch (fn) {
            case 0x0009AEC8u: wr32(m, r->a[6], 0x0009AED0u); r->a[7] += 4u; break;
            case 0x0009B114u: wr32(m, r->a[6], 0x0009B11Cu); r->a[7] += 4u; break;
            case 0x0009B1ACu: wr32(m, r->a[6], 0x0009B1B4u); r->a[7] += 4u; break;
            case 0x0009B4FAu: wr32(m, r->a[6], 0x0009B502u); r->a[7] += 4u; break;
            default: return -1;
            }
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

static int spawn_09AE68(const f3mem_t *m, f3regs_t *r, uint32_t fn, uint32_t ret_pc)
{
    int rc;

    push_long(m, r, fn);
    push_long(m, r, ret_pc);
    if ((rc = sub_08A49C_09AE68(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;
    return 0;
}

int Pb_09AE68(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    /* 0x09AE68..0x09AE74: move.l #$9aec8, -(a7) ; jsr $8a49c.l ; addq.w #$4, a7 */
    if ((rc = spawn_09AE68(m, r, 0x0009AEC8u, 0x0009AE74u)) < 0) { /* 0x09AE68 */
        return rc;                                  /* 0x09AE6E */
    }                                               /* 0x09AE74 */

    /* 0x09AE76..0x09AE82: move.l #$9b114, -(a7) ; jsr $8a49c.l ; addq.w #$4, a7 */
    if ((rc = spawn_09AE68(m, r, 0x0009B114u, 0x0009AE82u)) < 0) { /* 0x09AE76 */
        return rc;                                  /* 0x09AE7C */
    }                                               /* 0x09AE82 */

    /* 0x09AE84..0x09AE90: move.l #$9b1ac, -(a7) ; jsr $8a49c.l ; addq.w #$4, a7 */
    if ((rc = spawn_09AE68(m, r, 0x0009B1ACu, 0x0009AE90u)) < 0) { /* 0x09AE84 */
        return rc;                                  /* 0x09AE8A */
    }                                               /* 0x09AE90 */

    /* 0x09AE92..0x09AE9E: move.l #$9b4fa, -(a7) ; jsr $8a49c.l ; addq.w #$4, a7 */
    if ((rc = spawn_09AE68(m, r, 0x0009B4FAu, 0x0009AE9Eu)) < 0) { /* 0x09AE92 */
        return rc;                                  /* 0x09AE98 */
    }                                               /* 0x09AE9E */

    wr32(m, r->a[5] - 0x03DAu, 0x0009AEAAu);        /* 0x09AEA0 move.l #$9aeaa, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09AEA8 rts */
    return 0;
}
