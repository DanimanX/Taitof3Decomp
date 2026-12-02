/* ROM 0x0C587C: spawn a formation offset to the right when it fits on screen. */
#include "bb_auto.h"

/* ROM 0x0174B2: find a free slot: the first of count+1 records (word SP+8,
 * stride word SP+0xA, base SP+0xC) with bit 7 of byte 0 clear gets bytes
 * 0-3 and 0xF cleared; its address goes to SP+4 and its index to SP+8.
 * d0-d2/a0 are saved and restored. */
static void h_0174B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = rd32(m, sp + 0x0Cu);         /* 0x0174B6 */
    uint16_t d0 = rd16(m, sp + 8u), d1 = rd16(m, sp + 0x0Au); /* 0x0174BA-0x0174BE */
    uint32_t d2 = 0u;                          /* 0x0174C2 moveq #0,d2 */

    wr32(m, sp - 16u, r->d[0]);                /* 0x0174B2 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);
    for (;;) {
        if (!(rd8(m, a0) & 0x80u)) {           /* 0x0174C4 btst #7,(a0) */
            wr8(m, a0, 0u);                    /* 0x0174CA-0x0174E0 */
            wr8(m, a0 + 1u, 0u);
            wr8(m, a0 + 2u, 0u);
            wr8(m, a0 + 3u, 0u);
            wr8(m, a0 + 0x0Fu, 0u);
            wr32(m, sp + 4u, a0);              /* 0x0174E6 */
            wr16(m, sp + 8u, (uint16_t)d2);    /* 0x0174EA */
            break;
        }
        a0 += (uint32_t)(int32_t)(int16_t)d1;  /* 0x0174F0 adda.w d1,a0 */
        d2 += 1u;                              /* 0x0174F2 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x0174F4 dbra */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                             /* 0x0174F8 movem.l (a7)+ ; 0x0174FC rts */
}

int Bb_0C587C(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x473Fu); /* 0x0C587C */
    r->a[0] = rd32(m, r->a[7] + 0x3Au); /* 0x0C5880 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 0x6u)); /* 0x0C5884 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] + 0x78u); /* 0x0C5888 */
    if ((int16_t)r->d[0] < (int16_t)0x140u) /* 0x0C588C-0x0C5890 */
        goto prepare_formation;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C5892 */
    goto out; /* 0x0C5898 */

prepare_formation:
    wr8(m, r->a[5] + 0x6E8Eu, 0u); /* 0x0C589C */
    r->d[3] = set_word(r->d[3], 0x70u); /* 0x0C58A0 */
    r->d[4] = set_word(r->d[4], 0x7u); /* 0x0C58A4 */

spawn_next:
    push_long(m, r, r->a[5] - 0x60B8u); /* 0x0C58A8 */
    push_word(m, r, 0x40u); /* 0x0C58AC */
    push_word(m, r, 0x2Bu); /* 0x0C58B0 */
    push_long(m, r, 0x0u); /* 0x0C58B4 */
    push_long(m, r, 0x0C58C0u); /* 0x0C58BA */
    h_0174B2(m, r);
    r->a[6] = rd32(m, r->a[7]); /* 0x0C58C0 */
    r->a[7] = r->a[7] + 0xCu; /* 0x0C58C2 */
    if (r->a[6] != 0x0u) /* 0x0C58C6-0x0C58CC */
        goto initialize_effect;
    wr8(m, r->a[0] + 0x2u, rd8(m, r->a[0] + 0x2u) | 0x20u); /* 0x0C58CE */
    goto out; /* 0x0C58D4 */

initialize_effect:
    wr8(m, r->a[6], 0x8Cu); /* 0x0C58D8 */
    wr8(m, r->a[6] + 0x1u, 0x0u); /* 0x0C58DC */
    wr8(m, r->a[6] + 0x2u, 0x0u); /* 0x0C58E2 */
    wr16(m, r->a[6] + 0x4u, 0x0u); /* 0x0C58E8 */
    wr16(m, r->a[6] + 0x10u, 0x0u); /* 0x0C58EE */
    wr16(m, r->a[6] + 0x12u, 0x0u); /* 0x0C58F4 */
    wr16(m, r->a[6] + 0x18u, 0x1717u); /* 0x0C58FA */
    wr16(m, r->a[6] + 0x16u, 0x0u); /* 0x0C5900 */
    wr8(m, r->a[6] + 0x1u, rd8(m, r->a[6] + 0x1u) | 0x80u); /* 0x0C5906 */
    wr8(m, r->a[6] + 0x2u, rd8(m, r->a[6] + 0x2u) | 0x40u); /* 0x0C590C */
    wr8(m, r->a[6] + 0xEu, 0x0u); /* 0x0C5912 */
    wr32(m, r->a[6] + 0x38u, 0xC336Cu); /* 0x0C5918 */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C5920 */
    wr16(m, r->a[6] + 0x3Cu, 0x0u); /* 0x0C5926 */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C592C */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x36u)); /* 0x0C5930 */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x2Du)); /* 0x0C5936 */
    wr8(m, r->a[6] + 0x22u, 0x7u); /* 0x0C593C */
    push_long(m, r, r->a[6]); /* 0x0C5942 */
    push_long(m, r, 0x0C594Au); /* 0x0C5944 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 0x4u; /* 0x0C594A */
    wr32(m, r->a[6] + 0x6u, rd32(m, r->a[7] + 0x32u)); /* 0x0C594E */
    wr16(m, r->a[6] + 0xAu, 0x50u); /* 0x0C5954 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0C5994u + (uint32_t)(int16_t)r->d[4] * 4u)); /* 0x0C595A */
    wr16(m, r->a[6] + 0x6u, rd16(m, r->a[6] + 0x6u) + (uint16_t)r->d[0]); /* 0x0C5962 */
    wr16(m, r->a[6] + 0x6u, rd16(m, r->a[6] + 0x6u) + 0x78u); /* 0x0C5966 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x0C5996u + (uint32_t)(int16_t)r->d[4] * 4u)); /* 0x0C596C */
    wr16(m, r->a[6] + 0xAu, rd16(m, r->a[6] + 0xAu) + (uint16_t)r->d[0]); /* 0x0C5974 */
    wr8(m, r->a[6] + 0x23u, rd8(m, 0x0C5994u + (uint32_t)(int16_t)r->d[4])); /* 0x0C5978 */
    wr8(m, r->a[6] + 0x23u, rd8(m, r->a[6] + 0x23u) - 0x10u); /* 0x0C597E */
    wr16(m, r->a[6] + 0x24u, 0x20u); /* 0x0C5984 */
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[4] - 1u); /* 0x0C598A */
    if ((uint16_t)r->d[4] != 0xFFFFu)
        goto spawn_next;

out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C598E */
    r->d[1] = rd32(m, r->a[7] + 0x4u); /* 0x0C598E */
    r->d[2] = rd32(m, r->a[7] + 0x8u); /* 0x0C598E */
    r->d[3] = rd32(m, r->a[7] + 0xCu); /* 0x0C598E */
    r->d[4] = rd32(m, r->a[7] + 0x10u); /* 0x0C598E */
    r->d[5] = rd32(m, r->a[7] + 0x14u); /* 0x0C598E */
    r->a[0] = rd32(m, r->a[7] + 0x18u); /* 0x0C598E */
    r->a[1] = rd32(m, r->a[7] + 0x1Cu); /* 0x0C598E */
    r->a[2] = rd32(m, r->a[7] + 0x20u); /* 0x0C598E */
    r->a[6] = rd32(m, r->a[7] + 0x24u); /* 0x0C598E */
    r->a[7] += 40u; /* 0x0C598E */
    r->a[7] += 4u; /* 0x0C5992 */
    return 0;
}
