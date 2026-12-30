/* ROM 0x08C67E: stamp tilemap block 0x0B70E4 (if A5+0x2FE4 == 0) or 0x0B79A6 (else) onto VRAM 0x61C000 via 0x00557E. */
#include "pb_auto.h"

/* ROM 0x0055EE: select flip-mode traversal parameters (D1-D4) from D1.w & 3. */
static int sub_0055EE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[1] & 0xFFFFu);
    uint32_t target = rd32(m, (uint32_t)((int32_t)0x000055F8 + (int32_t)(int16_t)idx * 4)); /* 0x0055EE */

    r->a[1] = target;
    switch (target) {                               /* 0x0055F6 jmp (a1) */
    case 0x00005608u:                               /* 0x005608 normal */
        r->d[2] = 0u;
        r->d[3] = set_word(r->d[3], 0x0002u);
        r->d[4] = set_word(r->d[4], 0x0080u);
        break;
    case 0x00005614u:                               /* 0x005614 flip X (no capture reaches it yet, not counted) */
        r->d[2] = (uint32_t)(int32_t)(int16_t)((uint16_t)(r->d[6] & 0xFFFFu) * 2u);
        r->d[1] = set_word(r->d[1], 0x0100u);
        r->d[3] = set_word(r->d[3], 0xFFFEu);
        r->d[4] = set_word(r->d[4], 0x0080u);
        break;
    case 0x00005628u:                               /* 0x005628 flip Y (no capture reaches it yet, not counted) */
        r->d[2] = (uint32_t)(uint16_t)(r->d[7] & 0xFFFFu) * 0x80u;
        r->d[1] = set_word(r->d[1], 0x8000u);
        r->d[3] = set_word(r->d[3], 0x0002u);
        r->d[4] = set_word(r->d[4], 0xFF80u);
        break;
    case 0x0000563Cu:                               /* 0x00563C flip X+Y (no capture reaches it yet, not counted) */
    {
        uint16_t d2w = (uint16_t)((uint16_t)(r->d[7] & 0xFFFFu) * 0x80u);
        uint16_t d6w = (uint16_t)(r->d[6] & 0xFFFFu);
        d2w = (uint16_t)(d2w + d6w + d6w);
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        r->d[1] = set_word(r->d[1], 0x8100u);
        r->d[3] = set_word(r->d[3], 0xFFFEu);
        r->d[4] = set_word(r->d[4], 0xFF80u);
        break;
    }
    default:
        return -1;
    }
    r->a[7] += 4u;                                  /* 0x005612..0x005652 rts */
    return 0;
}

/* ROM 0x00557E: stamp tilemap block arg0(src) to arg1(dst) with attr arg2 and flip arg3. */
static int sub_00557E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x00557E link.w a6,#$0 */
    uint32_t save_sp = a6_frame - 44u;
    uint32_t a0, a1, a2;
    uint16_t d0, d1, d2, d5, d6, d7;
    int16_t d3s, d4s;
    int rc;

    wr32(m, a6_frame, r->a[6]);
    r->a[6] = a6_frame;
    r->a[7] = save_sp;                              /* 0x005582 movem.l d0-d7/a0-a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);
    wr32(m, save_sp + 40u, r->a[2]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x005586 movea.l $8(a6),a0 */
    d1 = rd16(m, a6_frame + 18u);                   /* 0x00558A move.w $12(a6),d1 */
    d7 = rd8(m, a0);                                /* 0x00558E..0x005592 move.b (a0)+,d7 */
    a0 += 1u;
    d6 = rd8(m, a0);                                /* 0x005590..0x005594 move.b (a0)+,d6 */
    a0 += 1u;

    r->d[1] = set_word(r->d[1], d1);
    r->d[6] = d6;
    r->d[7] = d7;
    push_long(m, r, 0x0000559Au);                   /* 0x005596 bsr.w $55ee */
    if ((rc = sub_0055EE(m, r)) < 0) return rc;

    d1 = (uint16_t)(r->d[1] & 0xFFFFu);
    d3s = (int16_t)(r->d[3] & 0xFFFFu);
    d4s = (int16_t)(r->d[4] & 0xFFFFu);
    a1 = rd32(m, a6_frame + 12u) + r->d[2];         /* 0x00559A..0x00559E */
    d0 = rd16(m, a6_frame + 16u);                   /* 0x0055A0 move.w $10(a6),d0 */

    if ((int16_t)d0 < 0) {                          /* 0x0055A4 bpl.w $55c6 */
        for (;;) {                                  /* 0x0055A8..0x0055BA */
            d5 = d6;
            a2 = a1;
            for (;;) {                              /* 0x0055AC..0x0055B4 */
                d2 = rd16(m, a0);
                a0 += 2u;
                d2 ^= d1;
                wr16(m, a2, d2);
                a2 = (uint32_t)((int32_t)a2 + (int32_t)d3s);
                if (d5 == 0u) break;
                d5--;
            }
            a1 = (uint32_t)((int32_t)a1 + (int32_t)d4s);
            if (d7 == 0u) break;
            d7--;
        }
    } else {                                        /* 0x0055C6 (no capture reaches it yet, not counted) */
        d0 = (uint16_t)(d0 << 9);                   /* 0x0055C6..0x0055C8 lsl.w #8,d0 ; lsl.w #1,d0 */
        d1 |= d0;                                   /* 0x0055CA or.w d0,d1 */
        for (;;) {                                  /* 0x0055CC..0x0055E2 */
            d5 = d6;
            a2 = a1;
            for (;;) {                              /* 0x0055D0..0x0055DC */
                d2 = (uint16_t)(rd16(m, a0) & 0x81FFu);
                a0 += 2u;
                d2 ^= d1;
                wr16(m, a2, d2);
                a2 = (uint32_t)((int32_t)a2 + (int32_t)d3s);
                if (d5 == 0u) break;
                d5--;
            }
            a1 = (uint32_t)((int32_t)a1 + (int32_t)d4s);
            if (d7 == 0u) break;
            d7--;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0055BE/0x0055E6 movem.l (a7)+,d0-d7/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x0055C2/0x0055EA unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x0055C4/0x0055EC rts */
    return 0;
}

int Pb_08C67E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (rd8(m, a5 + 0x2FE4u) == 0u) {               /* 0x08C67E..0x08C682 tst.b $2fe4(a5) ; bne.b $8c6a4 */
        push_word(m, r, 0x0000u);                   /* 0x08C684 move.w #$0,-(a7) */
        push_word(m, r, 0xFFFFu);                   /* 0x08C688 move.w #$ffff,-(a7) */
        push_long(m, r, 0x0061C000u);               /* 0x08C68C pea.l $61c000.l */
        push_long(m, r, 0x000B70E4u);               /* 0x08C692 move.l #$b70e4,-(a7) */
        push_long(m, r, 0x0008C69Eu);               /* 0x08C698 jsr $557e.l */
        if ((rc = sub_00557E(m, r)) < 0) return rc;
        r->a[7] += 12u;                             /* 0x08C69E lea.l $c(a7),a7 */
    } else {                                        /* 0x08C6A4 */
        push_word(m, r, 0x0000u);                   /* 0x08C6A4 move.w #$0,-(a7) */
        push_word(m, r, 0xFFFFu);                   /* 0x08C6A8 move.w #$ffff,-(a7) */
        push_long(m, r, 0x0061C000u);               /* 0x08C6AC pea.l $61c000.l */
        push_long(m, r, 0x000B79A6u);               /* 0x08C6B2 move.l #$b79a6,-(a7) */
        push_long(m, r, 0x0008C6BEu);               /* 0x08C6B8 jsr $557e.l */
        if ((rc = sub_00557E(m, r)) < 0) return rc;
        r->a[7] += 12u;                             /* 0x08C6BE lea.l $c(a7),a7 */
    }
    r->a[7] += 4u;                                  /* 0x08C6A2/0x08C6C2 rts */
    return 0;
}
