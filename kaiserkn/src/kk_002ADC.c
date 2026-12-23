/* ROM 0x002ADC: initialize fade-clear descriptor A2 (+0x0A = line/gfx target, +0x00 = 0x2AF0) and reserve a 0x002DAA DMA slot via 0x002C68. */
#include "kk_auto.h"

/* ROM 0x002C68: find a free DMA slot in A5-0x28C via 0x002C92 and queue a 0x002DAA block fill via Kk_002C70; return 1 if queued (Z=1), 0 if full. */
static int sKk_002C68(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;
    int found = 0;

    push_long(m, r, 0x00002C6Au);                                  /* 0x002C68 bsr.b $2c92 */
    r->d[1] = rd32(m, r->a[7]);                                    /* 0x002C92 move.l (a7)+, d1 */
    r->a[7] += 4u;
    push_long(m, r, r->a[1]);                                      /* 0x002C94 movem.l a0-a1, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);                                      /* 0x002C98 move.l d1, -(a7) */

    r->a[0] = r->a[5] - 0x028Cu;                                   /* 0x002C9A lea.l -$28c(a5), a0 */
    r->d[1] = 0x0000000Fu;                                         /* 0x002C9E moveq #$f, d1 */
    d1w = 0x000Fu;
    for (;;) {
        if (rd32(m, r->a[0]) == 0u) {                              /* 0x002CA0..0x002CA2 tst.l (a0) ; beq.b $2cac */
            found = 1;
            break;
        }
        r->a[0] += 0x12u;                                          /* 0x002CA4 lea.l $12(a0), a0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x002CA8 dbra d1, $2ca0 */
        if (d1w == 0xFFFFu) {
            r->d[1] = set_word(r->d[1], 0xFFFFu);
            break;
        }
    }
    r->a[7] += 4u;                                                 /* 0x002CAC rts */

    if (!found) {                                                  /* 0x002C6A bne.b $2c8c */
        r->a[0] = rd32(m, r->a[7]);                                /* 0x002C8C movem.l (a7)+, a0-a1 */
        r->a[7] += 4u;
        r->a[1] = rd32(m, r->a[7]);
        r->a[7] += 4u;
        r->a[7] += 4u;                                             /* 0x002C90 rts */
        return 0;
    }

    r->a[1] = 0x00002DAAu;                                         /* 0x002C6C lea.l $2daa(pc), a1 */
    if (Kk_002C70(m, r) < 0) {                                     /* 0x002C70..0x002C8A Kk_002C70 */
        return -1;
    }
    return 1;
}

int Kk_002ADC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int rc;

    if (r->pc == 0x002AF0u) goto L_002AF0;                         /* handler left in (A2) while no DMA slot was free */

    r->a[0] = 0x00626200u;                                         /* 0x002ADC lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x002AE2 adda.w -$7ef8(a5), a0 */
    wr32(m, a2 + 0x0Au, r->a[0]);                                  /* 0x002AE6 move.l a0, $a(a2) */
    wr32(m, a2, 0x00002AF0u);                                      /* 0x002AEA move.l #$2af0, (a2) */

L_002AF0:
    r->a[0] = rd32(m, a2 + 0x0Au);                                 /* 0x002AF0 movea.l $a(a2), a0 */
    r->a[1] = a2 + 0x0Eu;                                          /* 0x002AF4 lea.l $e(a2), a1 */
    r->d[0] = 0u;                                                  /* 0x002AF8 moveq #$0, d0 */
    push_long(m, r, 0x00002AFEu);                                  /* 0x002AFA jsr $2c68.w */
    rc = sKk_002C68(m, r);
    if (rc < 0) {
        return -1;
    }

    if (rc != 0) {                                                 /* 0x002AFE beq.b $2b02 */
        wr32(m, a2 + 0x10u, r->a[0]);                              /* 0x002B02 move.l a0, $10(a2) */
        wr16(m, a2 + 0x14u, rd16(m, r->a[0]));                     /* 0x002B06 move.w (a0), $14(a2) */
        wr32(m, a2, 0x00002B12u);                                  /* 0x002B0A move.l #$2b12, (a2) */
    }
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;                                                 /* 0x002B00 / 0x002B10 rts */
    return 0;
}
