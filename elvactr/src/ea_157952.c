/* ROM 0x157952: re-arm the object at A4 in its "hidden" state: clear the +0x5E
 * flag word, set the +0x4E slot to 3, clear +0x56, install the 0x157ADA state
 * table and the local block at A4+0x34, release the anim block at A4+4
 * (0x0A6954), then publish the handler slots through the 0x003A4A tail. */
#include "ea_auto.h"

/* ROM 0x0A6954: release the anim block at A4+4 onto the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                      /* 0x0A6954 */
    if (d0 != 0u) {                                    /* 0x0A6958 beq */
        r->a[1] = d0;                                  /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);               /* 0x0A695C */
        r->a[0] -= 4u;                                 /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);                /* 0x0A6962 */
        wr8(m, r->a[1] + 0x0013u, 0u);                 /* 0x0A6966 */
        wr32(m, a4 + 0x0004u, 0u);                     /* 0x0A696C */
    }
    r->a[7] += 4u;                                     /* 0x0A6974 rts */
}

/* ROM 0x003A4A: install the four handler slots, point A4+0x20 at A4+0x34 and
 * arm the 0x3A7A script loop; entered by tail jump. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);                /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);                /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);                /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);                /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                            /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                    /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                             /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                    /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                     /* 0x003A78 rts */
}

int Ea_157952(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x005Eu, 0u);                         /* 0x157952 clr.w $5e(a4) */
    wr16(m, a4 + 0x004Eu, 3u);                         /* 0x157956 */
    wr16(m, a4 + 0x0056u, 0u);                         /* 0x15795C */
    wr32(m, a4 + 0x001Cu, 0x00157ADAu);                /* 0x157962 */
    r->a[0] = a4 + 0x0034u;                            /* 0x15796A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                    /* 0x15796E */
    wr16(m, a4 + 0x0044u, 0u);                         /* 0x157972 */

    push_long(m, r, 0x15797Cu);                        /* 0x157976 jsr $a6954.l */
    s_a6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                         /* 0x15797C */

    s_3a4a(m, r);                                      /* 0x157984 jmp $3a4a.l */
    return 0;
}
