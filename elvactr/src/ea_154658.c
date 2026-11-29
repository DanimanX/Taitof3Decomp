/* ROM 0x154658: re-arm the object at A4 when its origin (A4+0x46,+0x4A minus
 * the A5+0x1BC4/1BC6 scroll origin) is inside both CMP2 screen bounds
 * {-16..0x150} / {-16..0xEF}: install the 0x154402 state table and the local
 * block, then continue through the 0x3A9A handler trampoline (A4+0x10 ->
 * A4+0x14 -> A4+0x18), which ends in the 0x003AAC shared step. */
#include "ea_auto.h"

/* cmp2.w (addr),Dn: BCC means "inside" the signed inclusive {lo,hi} pair. */
static int cmp2_inside(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr);
    int16_t hi = (int16_t)rd16(m, addr + 2u);

    return !((int16_t)v < lo || (int16_t)v > hi);
}

/* 0x003A9A / 0x003AA0 / 0x003AA6: three linked "load the next pointer and jmp"
 * thunks; the installed chain lands on the 0x003AAC step, which returns to our
 * caller because this is a tail jump. */
static void s_tail_3a9a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = rd32(m, a4 + 0x0010u);               /* 0x003A9A movea.l $10(a4),a0 */

    r->a[0] = a0;
    if (a0 == 0x003AA0u) {
        a0 = rd32(m, a4 + 0x0014u);                    /* 0x003AA0 movea.l $14(a4),a0 */
        r->a[0] = a0;
        if (a0 == 0x003AA6u) {
            a0 = rd32(m, a4 + 0x0018u);                /* 0x003AA6 movea.l $18(a4),a0 */
            r->a[0] = a0;
            if (a0 == 0x003AACu) {
                Ea_003AAC(m, r);                       /* 0x003AAC shared step */
                return;
            }
        }
    }
    r->a[7] += 4u;                                     /* unresolved: behave like the rts */
}

int Ea_154658(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0];

    /* 0x154658 move.w $46(a4),d0 ; 0x15465C sub.w $1bc4(a5),d0 */
    d0 = (d0 & 0xFFFF0000u) |
         (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u));
    r->d[0] = d0;

    if (cmp2_inside(m, 0x00154690u, (uint16_t)d0)) {   /* 0x154660 bcs -> jmp */
        /* 0x154668 move.w $4a(a4),d0 ; 0x15466C sub.w $1bc6(a5),d0 */
        d0 = (d0 & 0xFFFF0000u) |
             (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u));
        r->d[0] = d0;

        if (cmp2_inside(m, 0x00154694u, (uint16_t)d0)) { /* 0x154670 bcs -> jmp */
            wr32(m, a4 + 0x001Cu, 0x00154402u);        /* 0x154678 */
            r->a[0] = a4 + 0x0034u;                    /* 0x154680 lea.l $34(a4),a0 */
            wr32(m, a4 + 0x0020u, r->a[0]);            /* 0x154684 */
            wr16(m, a4 + 0x0044u, 0u);                 /* 0x154688 clr.w $44(a4) */
        }
    }

    s_tail_3a9a(m, r);                                 /* 0x15468C jmp $3a9a.w */
    return 0;
}
