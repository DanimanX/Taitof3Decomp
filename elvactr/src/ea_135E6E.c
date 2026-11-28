/* ROM 0x135E6E: emit the display strings selected by (A5-0x6104 & 7). The
 * word indexes the 0x135EBC pointer table; each pointer heads a list of
 * 12-byte records {long text, word x, word y, word a, word b} that is walked
 * until the text long is zero, passing every record through 0x12C348 with the
 * mode word 6. */
#include "ea_auto.h"

/* 0x12C348: run the per-mode emitter (0x12C38A/0x12C38E pointer pair indexed
 * by the low nibble of the mode word) on the record. The emitter sees the
 * standard linked frame the ROM builds. */
static int s_12c348(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];                        /* caller's return address */
    uint32_t frame, d0, func, idx, h;

    frame = sp0 - 4u;                              /* 0x12C348 link.w a6,#$0 */
    wr32(m, frame, r->a[6]);
    r->a[6] = frame;
    r->a[7] = frame - 48u;                         /* 0x12C34C movem.l d0-d7/a0-a3 */

    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, r->a[0]);
    wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]);
    wr32(m, r->a[7] + 44u, r->a[3]);

    func = rd32(m, r->a[6] + 0x0008u);             /* 0x12C350 tst.l $8(a6) */
    if (func != 0u) {
        idx = (uint32_t)(rd16(m, r->a[6] + 0x0018u) & 0x000Fu); /* 0x12C35C/0x12C360 */
        h = rd32(m, 0x0012C38Au + idx * 8u);       /* 0x12C364 / 0x12C370 */
        if (h != 0u) {
            r->a[1] = func;                        /* 0x12C358 movea.l $8(a6),a1 */
            r->a[0] = rd32(m, 0x0012C38Eu + idx * 8u); /* 0x12C378 */
            push_long(m, r, 0x0012C382u);          /* 0x12C380 jsr (a2) */
            if (h == 0x0012C40Au) {
                (void)Ea_12C40A(m, r);
            } else {
                return -1;                         /* 0x12C48C/0x12C4BE not carried */
            }
        }
    }

    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x12C382 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[7] = r->a[6] + 4u;                        /* 0x12C386 unlk a6 */
    r->a[6] = rd32(m, r->a[6]);
    r->a[7] += 4u;                                 /* 0x12C388 rts */
    (void)d0;
    return 0;
}

int Ea_135E6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], (uint16_t)(rd16(m, a5 - 0x6104u) & 7u)); /* 0x135E6E */
    uint32_t a0, d1, d2, d3, d4;

    r->d[0] = d0;
    if (rd32(m, 0x00135EBCu + (uint32_t)(uint16_t)d0 * 4u) == 0u) { /* 0x135E76 */
        r->a[7] += 4u;                             /* 0x135EBA rts */
        return 0;
    }
    a0 = rd32(m, 0x00135EBCu + (uint32_t)(uint16_t)d0 * 4u); /* 0x135E82 */

    for (;;) {
        d0 = rd32(m, a0);                          /* 0x135E8A move.l (a0)+,d0 */
        a0 += 4u;
        r->d[0] = d0;
        r->a[0] = a0;
        if (d0 == 0u)                              /* 0x135E8C beq */
            break;
        d1 = set_word(r->d[1], rd16(m, a0));       /* 0x135E90 */
        a0 += 2u;
        d2 = set_word(r->d[2], rd16(m, a0));       /* 0x135E92 */
        a0 += 2u;
        d3 = set_word(r->d[3], rd16(m, a0));       /* 0x135E94 */
        a0 += 2u;
        d4 = set_word(r->d[4], rd16(m, a0));       /* 0x135E96 */
        a0 += 2u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        r->d[4] = d4;
        r->a[0] = a0;

        push_word(m, r, 6u);                       /* 0x135E98 move.w #$6,-(a7) */
        push_word(m, r, (uint16_t)d4);             /* 0x135E9C */
        push_word(m, r, 0u);                       /* 0x135E9E */
        push_word(m, r, 0u);                       /* 0x135EA2 */
        push_word(m, r, (uint16_t)d3);             /* 0x135EA6 */
        push_word(m, r, (uint16_t)d2);             /* 0x135EA8 */
        push_word(m, r, (uint16_t)d1);             /* 0x135EAA */
        push_long(m, r, d0);                       /* 0x135EAC move.l d0,-(a7) */
        push_long(m, r, 0x00135EB4u);              /* 0x135EAE jsr $12c348.l */
        if (s_12c348(m, r) < 0)
            return -1;
        r->a[7] += 0x12u;                          /* 0x135EB4 lea.l $12(a7),a7 */
    }

    r->a[7] += 4u;                                 /* 0x135EBA rts */
    return 0;
}
