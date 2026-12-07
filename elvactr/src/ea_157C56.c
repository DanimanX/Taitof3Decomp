/* ROM 0x157C56: grab/hang state init - flag the +0x5E bitfield (bit 14 from
 * the MSB of the byte at +0x5E = word mask 0x0002), set the +0x4E state to 2
 * and the +0x56 timer to 5, stage the object origin at A5-0x60C6/-0x60C4 with
 * id 0x13B, spawn the partner through 0x00393C (type 0x13B initialiser
 * 0x157FFC, then cross-link +0x3C/+0x40), arm the +0x1C script 0x157E56 and
 * jump to the standard 0x3A4A object prologue. */
#include "ea_auto.h"

/* 0x003A4A writes: install the four handler slots, arm +0x20 at the +0x34 box
 * and the 0x3A7A script loop. The rts that pops the caller's return address is
 * left to the caller (tail jump or spawn-time initialiser). */
static void writes_3a4a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x000Cu, 0x00003A9Au);             /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);             /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);             /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);             /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                         /* 0x003A6A lea.l $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                 /* 0x003A6E move.l a0,$20(a4) */
    r->a[6] = 0x00003A7Au;                          /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, a4 + 0x0000u, r->a[6]);                 /* 0x003A76 move.l a6,(a4) */
}

/* 0x0A6954: release the anim block at A4+4 onto the A5-0xAE8 free list and
 * clear +4. Register effects are not modelled: in the ROM this runs inside
 * 0x00393C, which restores D0/A0/A1 afterwards. */
static void release_anim(const f3mem_t *m, uint32_t a4)
{
    uint32_t a5 = 0x408000u;
    uint32_t blk = rd32(m, a4 + 0x04u);
    uint32_t a0;

    if (blk == 0u)                                  /* 0x0A6954 tst.l/beq */
        return;
    a0 = rd32(m, a5 - 0x0AE8u);                     /* 0x0A695C */
    a0 -= 4u;                                       /* 0x0A6960 move.l a1,-(a0) */
    wr32(m, a0, blk);
    wr32(m, a5 - 0x0AE8u, a0);                      /* 0x0A6962 */
    wr8(m, blk + 0x13u, 0x00u);                     /* 0x0A6966 */
    wr32(m, a4 + 0x04u, 0u);                        /* 0x0A696C */
}

/* 0x157FFC: type 0x3B (id 0x13B) object initialiser. Ea_00393C's per-type
 * dispatch does not cover this entry, so it is run here right after the spawn
 * returns, which is where the spawn's `jsr (a1)` would have run it; the ROM's
 * own `jmp $3a4a`/rts pair nets to no stack change at this point. */
static void init_13b(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    wr16(m, obj + 0x00BAu, 0u);                     /* 0x157FFC move.w #$0 */
    wr16(m, obj + 0x005Eu,                          /* 0x158002 bfset $5e{14:1} */
         (uint16_t)(rd16(m, obj + 0x005Eu) | 0x0002u));
    wr16(m, obj + 0x004Eu, 0u);                     /* 0x158008 move.w #$0 */
    wr16(m, obj + 0x00ACu, 0u);                     /* 0x15800E move.w #$0 */
    wr16(m, obj + 0x0056u, 1u);                     /* 0x158014 move.w #$1 */
    release_anim(m, obj);                           /* 0x15801A jsr $a6954.l */
    wr32(m, obj + 0x0004u, 0u);                     /* 0x158020 move.l #$0,$4 */
    wr32(m, obj + 0x001Cu, 0x001580E4u);            /* 0x158028 */
    r->a[4] = obj;                                  /* the initialiser's A4 */
    writes_3a4a(m, r);                              /* 0x15803C jmp $3a4a.l */
}

int Ea_157C56(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t a0;
    uint32_t a6;

    /* 0x157C56 bfset $5e(a4){14:1}: bit 14 from the MSB of 0x5E(a4) is bit 1
     * of the byte at 0x5F = word mask 0x0002 */
    wr16(m, a4 + 0x005Eu, (uint16_t)(rd16(m, a4 + 0x005Eu) | 0x0002u));

    wr16(m, a4 + 0x004Eu, 2u);                      /* 0x157C5C move.w #$2 */
    wr16(m, a4 + 0x0056u, 5u);                      /* 0x157C62 move.w #$5 */
    wr16(m, a5 - 0x60C6u, rd16(m, a4 + 0x0046u));   /* 0x157C68 move.w $46(a4) */
    wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x004Au));   /* 0x157C6E move.w $4a(a4) */
    wr16(m, a5 - 0x60C2u, 0x013Bu);                 /* 0x157C74 move.w #$13b */

    push_long(m, r, 0x00157C80u);                   /* 0x157C7A jsr $393c.l */
    if (Ea_00393C(m, r) != 0) return -1;

    d0 = r->d[0];                                   /* 0x157C80 tst.l d0 */
    if (d0 != 0u) {
        a6 = r->a[6];
        init_13b(m, r, d0);                         /* 0x0039B0 jsr (a1) */
        r->a[6] = a6;
        r->a[4] = a4;
        a0 = d0;                                    /* 0x157C86 movea.l d0,a0 */
        wr32(m, a0 + 0x003Cu, a4);                  /* 0x157C88 move.l a4,$3c(a0) */
        wr32(m, a4 + 0x0040u, a0);                  /* 0x157C8C move.l a0,$40(a4) */
    }

    wr32(m, a4 + 0x001Cu, 0x00157E56u);             /* 0x157C90 move.l #$157e56 */
    a0 = a4 + 0x0034u;                              /* 0x157C98 lea.l $34(a4),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x0020u, a0);                      /* 0x157C9C move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                      /* 0x157CA0 clr.w $44(a4) */

    writes_3a4a(m, r);                              /* 0x157CA4 jmp $3a4a.l */
    r->a[7] = sp + 4u;                              /* 0x003A78 rts */
    return 0;
}
