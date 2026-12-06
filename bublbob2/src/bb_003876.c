/* ROM 0x003876: copy all counted record blocks listed in the ROM table at
 * 0x003896 (src, dst pairs ending with src == 0) via 0x0039EA. d0-d1/a0 are
 * saved and restored.
 * Fixed: publish the table pointer into A0 before the bsr so the callee's
 * movem frame saves the real (post-increment) A0. */
#include "bb_auto.h"

/* ROM 0x0039EA: copy a counted record table from src (SP+8) to dst (SP+4). */
static void h_0039EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a1 = r->a[1];
    uint32_t a0 = rd32(m, sp + 8u);            /* 0x0039EE movea.l $14(a7),a0 */
    uint32_t a1 = rd32(m, sp + 4u);            /* 0x0039F2 movea.l $10(a7),a1 */
    uint16_t d0;

    wr32(m, sp - 12u, sv_d0);                  /* 0x0039EA movem.l d0/a0-a1,-(a7) */
    wr32(m, sp - 8u, sv_a0);
    wr32(m, sp - 4u, sv_a1);
    r->a[7] = sp - 12u;

    d0 = rd16(m, a0);                          /* 0x0039F6 move.w (a0)+,d0 */
    a0 += 2u;
    wr16(m, a1, d0);                           /* 0x0039F8 move.w d0,(a1)+ */
    a1 += 2u;

    do {                                       /* 0x0039FA-0x003A00 */
        wr16(m, a1, rd16(m, a0)); a0 += 2u; a1 += 2u;
        wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
        wr32(m, a1, rd32(m, a0)); a0 += 4u; a1 += 4u;
    } while (d0-- != 0u);

    r->d[0] = sv_d0;                           /* 0x003A04 movem.l (a7)+,d0/a0-a1 */
    r->a[0] = sv_a0;
    r->a[1] = sv_a1;
    r->a[7] = sp + 4u;                         /* 0x003A08 rts */
}

int Bb_003876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_a0 = r->a[0];
    uint32_t a0 = 0x00003896u;                 /* 0x00387A lea $3896(pc),a0 */

    wr32(m, sp - 12u, sv_d0);                  /* 0x003876 movem.l d0-d1/a0,-(a7) */
    wr32(m, sp - 8u, sv_d1);
    wr32(m, sp - 4u, sv_a0);
    r->a[7] = sp - 12u;

    for (;;) {
        uint32_t src = rd32(m, a0);            /* 0x00387E move.l (a0)+,d1 */
        uint32_t dst;

        a0 += 4u;
        if (src == 0u)                         /* 0x003880 beq */
            break;
        dst = rd32(m, a0);                     /* 0x003884 move.l (a0)+,-(a7) */
        a0 += 4u;
        r->a[7] -= 4u; wr32(m, r->a[7], src);  /* 0x003882 move.l d1,-(a7) */
        r->a[7] -= 4u; wr32(m, r->a[7], dst);  /* 0x003884 */
        r->a[0] = a0;                          /* A0 is live across the bsr */
        push_long(m, r, 0x0000388Au);          /* 0x003886 bsr.w $39ea */
        h_0039EA(m, r);
        r->a[7] += 8u;                         /* 0x00388A adda.w #8,a7 */
    }

    r->d[0] = sv_d0;                           /* 0x003890 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = sv_d1;
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                         /* 0x003894 rts */
    return 0;
}
