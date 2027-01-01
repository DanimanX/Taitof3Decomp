/* ROM 0x09B92E: draw boss/machine sprite assembly via Pb_09B982 and overlay sprite 0x1D516 via Pb_08A5E2, scroll Y ($C(A4)) up by 2.0 until <= -64, then set A5-0x3F6=5, stop sound 0x1F via 0x003E00, and clear (A6). */
#include "pb_auto.h"

/* Helper matching 0x003E00 (not in pb_auto.h; already claimed elsewhere, not counted here). */
static int sub_003E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    uint32_t a0, a1, a2;
    uint16_t d0w, d1w, target_off;
    uint8_t d2b;
    int rc;

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);

    d0w = rd16(m, save_sp + 0x1Cu);
    a1 = 0x00C00000u;
    d1w = (uint16_t)(rd16(m, a1 + 0x480u) >> 1);
    a0 = rd32(m, a5 - 0x1B5Cu);
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)d0w * 4));
    d0w = (uint16_t)rd8(m, a0);
    a0 += 1u;
    target_off = rd16(m, 0x00003E38u + (uint32_t)d0w * 2u);

    r->d[0] = (uint32_t)target_off;
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x00003E2Cu);
    switch (0x00003E38u + (uint32_t)(int32_t)(int16_t)target_off) {
    case 0x00003E42u:
        d0w = (uint16_t)(rd8(m, a0) & 0x7Fu);
        a2 = a5 - 0x1B54u;
        d2b = rd8(m, a2 + (uint32_t)d0w);
        r->d[0] = (uint32_t)d0w;
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2b;
        r->a[2] = a2;
        if (d2b != 0u) {
            wr8(m, a2 + (uint32_t)d0w, 0u);
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0486u);
            wr8(m, a2 + 2u, d2b);
            wr8(m, a2 + 3u, 0u);
            r->a[2] = a2 + 4u;
            push_long(m, r, 0x00003E6Au);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
            a2 = a5 - 0x1AD4u;
            wr16(m, a2, 0x0382u);
            wr8(m, a2 + 2u, d2b);
            r->a[2] = a2 + 3u;
            push_long(m, r, 0x00003E78u);
            if ((rc = Pb_003C32(m, r)) < 0) return rc;
        }
        r->a[7] += 4u;
        break;
    case 0x00003E7Au:
        if ((rc = Pb_003E7A(m, r)) < 0) return rc;
        break;
    case 0x00003EAAu:
        r->a[7] += 4u;
        break;
    default:
        return -1;
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]);
    wr16(m, a1 + 0x480u, d1w);

    r->d[0] = rd32(m, save_sp + 0u);
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;
    return 0;
}

int Pb_09B92E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t y;
    int rc;

    push_long(m, r, 0x0009B932u);                   /* 0x09B92E bsr.w $9b982 */
    if ((rc = Pb_09B982(m, r)) < 0) return rc;

    push_word(m, r, 0x0002u);                       /* 0x09B932 move.w #$2, -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x09B936 move.w #$1a2, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09B93A move.w #$0, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x09B93E move.w #$0, -(a7) */
    push_word(m, r, 0x00C8u);                       /* 0x09B942 move.w #$c8, -(a7) */
    push_word(m, r, 0x0040u);                       /* 0x09B946 move.w #$40, -(a7) */
    push_long(m, r, 0x0001D516u);                   /* 0x09B94A move.l #$1d516, -(a7) */
    push_long(m, r, 0x0009B956u);                   /* 0x09B950 jsr $8a5e2.l */
    if ((rc = Pb_08A5E2(m, r)) < 0) return rc;
    r->a[7] += 16u;                                 /* 0x09B956 lea.l $10(a7), a7 */

    y = rd32(m, a4 + 0x0Cu) - 0x00020000u;          /* 0x09B95A subi.l #$20000, $c(a4) */
    wr32(m, a4 + 0x0Cu, y);
    if ((int16_t)rd16(m, a4 + 0x0Cu) > (int16_t)0xFFC0u) { /* 0x09B962..0x09B968 cmpi.w #$ffc0, $c(a4) ; bgt.b $9b926 */
        /* Tail of 0x09B8D6 at 0x09B926..0x09B92C (not counted here) */
        wr32(m, r->a[6], 0x0009B92Eu);
        r->a[7] += 4u;
        return 0;
    }

    wr16(m, a5 - 0x03F6u, 5u);                      /* 0x09B96A move.w #$5, -$3f6(a5) */
    push_word(m, r, 0x001Fu);                       /* 0x09B970 move.w #$1f, -(a7) */
    push_long(m, r, 0x0009B97Au);                   /* 0x09B974 jsr $3e00.l */
    if ((rc = sub_003E00(m, r)) < 0) return rc;
    r->a[7] += 2u;                                  /* 0x09B97A lea.l $2(a7), a7 */
    wr32(m, r->a[6], 0u);                           /* 0x09B97E clr.l (a6) */
    r->a[7] += 4u;                                  /* 0x09B980 rts */
    return 0;
}
