/* ROM 0x0BC21C: initialiser for one object type.  Clear the +0x90 word, zero
 * the +0x56 word, release any anim block hung on A4+4 back onto the A5-0xAE8
 * free list, point the +0x1C script at 0x0BC3B8 and enter the shared object
 * prologue 0x003A4A (which arms the handler slots and rts's to our caller). */
#include "ea_auto.h"

/* 0x003A4A: shared object prologue.  Installs the four handler slots, arms
 * +0x20 at A4+0x34, points +0 at the 0x3A7A script loop, then rts's back to
 * the caller of the initialiser. */
static void s_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);            /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);            /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);            /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);            /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                        /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                         /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                /* 0x003A76 move.l a6,(a4) */
    r->a[7] += 4u;                                 /* 0x003A78 rts */
}

/* 0x0A6954: release the anim block at A4+4 onto the A5-0xAE8 free list. */
static void s_a6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);

    r->d[0] = d0;                                  /* 0x0A6954 move.l $4(a4),d0 */
    if (d0 != 0u) {
        r->a[1] = d0;                              /* 0x0A695A movea.l d0,a1 */
        r->a[0] = rd32(m, a5 - 0x0AE8u);           /* 0x0A695C */
        r->a[0] -= 4u;                             /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, r->a[0], r->a[1]);
        wr32(m, a5 - 0x0AE8u, r->a[0]);            /* 0x0A6962 */
        wr8(m, r->a[1] + 0x13u, 0x00u);            /* 0x0A6966 */
        wr32(m, a4 + 0x04u, 0u);                   /* 0x0A696C */
    }
    r->a[7] += 4u;                                 /* 0x0A6974 rts */
}

int Ea_0BC21C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x0090u, 0u);                     /* 0x0BC21C clr.w $90(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x0BC220 move.w #0,$56(a4) */
    push_long(m, r, 0x0BC22Cu);                    /* 0x0BC226 jsr $a6954.l */
    s_a6954(m, r);
    wr32(m, a4 + 0x001Cu, 0x000BC3B8u);            /* 0x0BC22C */
    s_3a4a(m, r);                                  /* 0x0BC234 jmp $3a4a.l */
    return 0;
}
