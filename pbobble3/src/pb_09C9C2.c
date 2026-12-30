/* ROM 0x09C9C2: draw sprite via sub_09A876 (decode sprite descriptor at A0+4->+4 and queue via Pb_08A5E2). */
#include "pb_auto.h"

/* ROM 0x09A876: decode sprite descriptor from A0+4->+4 and queue it via Pb_08A5E2. */
static int sub_09A876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = (uint16_t)r->d[2];
    uint16_t d3w = (uint16_t)r->d[3];
    uint16_t d4w = (uint16_t)r->d[4];
    uint16_t d5w;
    uint16_t d6w = (uint16_t)r->d[6];
    int rc;

    r->a[7] = save_sp;                              /* 0x09A876 movem.l d0-d5/a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->a[0]);
    wr32(m, save_sp + 28u, r->a[1]);

    a0 = rd32(m, a0 + 4u);                          /* 0x09A87A movea.l $4(a0), a0 */
    a0 = rd32(m, a0 + 4u);                          /* 0x09A87E movea.l $4(a0), a0 */
    d5w = rd16(m, a0 + 8u);                         /* 0x09A882 move.w $8(a0), d5 */
    d0w &= 1u;                                      /* 0x09A886 andi.w #$1, d0 */
    d5w ^= d0w;                                     /* 0x09A88A eor.w d0, d5 */
    d6w = (uint16_t)(d6w + rd16(m, a0 + 0x0Au));    /* 0x09A88C add.w $a(a0), d6 */

    if ((d5w & 1u) != 0u) {                         /* 0x09A890..0x09A894 btst.b #$0, d5 ; bne.b $9a89c */
        d1w = (uint16_t)(d1w - rd16(m, a0 + 4u));   /* 0x09A89C sub.w $4(a0), d1 */
    } else {
        d1w = (uint16_t)(d1w + rd16(m, a0 + 4u));   /* 0x09A896 add.w $4(a0), d1 */
    }
    d2w = (uint16_t)(d2w + rd16(m, a0 + 6u));       /* 0x09A8A0 add.w $6(a0), d2 */
    a0 = rd32(m, a0);                               /* 0x09A8A4 movea.l (a0), a0 */

    d0w = (uint16_t)((((uint16_t)rd8(m, a0 + 1u) & 0x00FFu) + 1u) << 3); /* 0x09A8A6..0x09A8B0 */
    d1w = (uint16_t)(d1w - d0w);                    /* 0x09A8B2 sub.w d0, d1 */
    d0w = (uint16_t)((((uint16_t)rd8(m, a0) & 0x00FFu) + 1u) << 4); /* 0x09A8B4..0x09A8BC */
    d2w = (uint16_t)(d2w - d0w);                    /* 0x09A8BE sub.w d0, d2 */

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[5] = set_word(r->d[5], d5w);
    r->d[6] = set_word(r->d[6], d6w);
    r->a[0] = a0;

    push_word(m, r, d3w);                           /* 0x09A8C0 move.w d3, -(a7) */
    push_word(m, r, d4w);                           /* 0x09A8C2 move.w d4, -(a7) */
    push_word(m, r, d5w);                           /* 0x09A8C4 move.w d5, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09A8C6 move.w #$0, -(a7) */
    push_word(m, r, d2w);                           /* 0x09A8CA move.w d2, -(a7) */
    push_word(m, r, d1w);                           /* 0x09A8CC move.w d1, -(a7) */
    push_long(m, r, a0);                            /* 0x09A8CE move.l a0, -(a7) */
    push_long(m, r, 0x0009A8D6u);                   /* 0x09A8D0 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) {
        return rc;
    }

    r->a[7] += 16u;                                 /* 0x09A8D6 lea.l $10(a7), a7 */
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x09A8DA movem.l (a7)+, d0-d5/a0-a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->a[0] = rd32(m, save_sp + 24u);
    r->a[1] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x09A8DE rts */
    return 0;
}

int Pb_09C9C2(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0009C9C8u);                   /* 0x09C9C2 jsr $9a876.l */
    if ((rc = sub_09A876(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x09C9C8 rts */
    return 0;
}
