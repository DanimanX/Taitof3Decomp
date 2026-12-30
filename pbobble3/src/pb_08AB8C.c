/* ROM 0x08AB8C: enqueue a null-terminated list of palette transfer entries
 * pointed to by A0 (each entry: long src, word count, word slot) via 0x002E0E. */
#include "pb_auto.h"

/* ROM 0x002E0E: enqueue an 8-byte palette transfer entry (word arg3, long arg1,
 * word arg2 << 6) at 0x4130C0[count] if count (A5-0x2360) < 0x30, set
 * A5-0x235E = 2, and increment count. */
static int sub_002E0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame;
    uint32_t a0, a2;
    uint16_t d0, d1, d2;

    r->sr |= 0x0700u;                               /* 0x002E0E ori.w #$700,sr */

    a6_frame = sp - 4u;                             /* 0x002E12 link.w a6,#$0 */
    wr32(m, a6_frame, r->a[6]);

    r->a[7] = a6_frame - 20u;                       /* 0x002E16 movem.l d0-d2/a0/a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x002E1A movea.l $8(a6),a0 */
    d0 = rd16(m, a6_frame + 12u);                   /* 0x002E1E move.w $c(a6),d0 */
    d1 = rd16(m, a6_frame + 14u);                   /* 0x002E22 move.w $e(a6),d1 */
    d2 = rd16(m, a5 - 0x2360u);                     /* 0x002E26 move.w -$2360(a5),d2 */

    if ((int16_t)d2 < 0x30) {                       /* 0x002E2A-0x002E2E cmpi.w #$30,d2 ; bge.b $2e50 */
        d2 = (uint16_t)(d2 << 3);                   /* 0x002E30 lsl.w #$3,d2 */
        a2 = 0x004130C0u + (uint32_t)(int32_t)(int16_t)d2; /* 0x002E32-0x002E38 lea $4130c0,a2 ; adda.w d2,a2 */
        d0 = (uint16_t)(d0 << 6);                   /* 0x002E3A lsl.w #$6,d0 */
        wr16(m, a2, d1);                            /* 0x002E3C move.w d1,(a2) */
        wr32(m, a2 + 2u, a0);                       /* 0x002E3E move.l a0,$2(a2) */
        wr16(m, a2 + 6u, d0);                       /* 0x002E42 move.w d0,$6(a2) */
        wr16(m, a5 - 0x235Eu, 2u);                  /* 0x002E46 move.w #$2,-$235e(a5) */
        wr16(m, a5 - 0x2360u, (uint16_t)(rd16(m, a5 - 0x2360u) + 1u)); /* 0x002E4C addq.w #$1,-$2360(a5) */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x002E50 movem.l (a7)+,d0-d2/a0/a2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x002E54 unlk a6 */
    r->sr &= 0xF0FFu;                               /* 0x002E56 andi.w #$f0ff,sr */
    r->a[7] = sp + 4u;                              /* 0x002E5A rts */
    return 0;
}

int Pb_08AB8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;

    r->a[7] = save_sp;                              /* 0x08AB8C movem.l d0-d2/a0,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    for (;;) {
        uint32_t d0 = rd32(m, r->a[0]);             /* 0x08AB90 move.l (a0)+,d0 */
        r->a[0] += 4u;
        r->d[0] = d0;
        if (d0 == 0u) {                             /* 0x08AB92 beq.b $8abae */
            break;
        }
        uint16_t d1 = rd16(m, r->a[0]);             /* 0x08AB94..0x08AB98 moveq #0,d1 ; move.w (a0)+,d1 */
        r->a[0] += 2u;
        r->d[1] = d1;
        uint16_t d2 = rd16(m, r->a[0]);             /* 0x08AB96..0x08AB9A moveq #0,d2 ; move.w (a0)+,d2 */
        r->a[0] += 2u;
        r->d[2] = d2;

        push_word(m, r, d2);                        /* 0x08AB9C move.w d2,-(a7) */
        push_word(m, r, d1);                        /* 0x08AB9E move.w d1,-(a7) */
        push_long(m, r, d0);                        /* 0x08ABA0 move.l d0,-(a7) */
        push_long(m, r, 0x08ABA8u);                 /* 0x08ABA2 jsr $2e0e.l */
        sub_002E0E(m, r);
        r->a[7] += 8u;                              /* 0x08ABA8 lea.l $8(a7),a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08ABAE movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x08ABB2 rts */
    return 0;
}
