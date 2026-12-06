/* ROM 0x000464: queue four row blits ("LineFx", Line-A $A023 -> 0x0EF440)
 * for the 0x58-row block at A5-0x71B8 (pitch 0x20), the 0xA0-row block at
 * A5-0x66B8 (pitch 0x40), the 0x14-row block at A5-0x3EB8 (pitch 0x80) and
 * the 0x10-row block at A5-0x34B8 (pitch 0x20); each arg pair is
 * (row byte 0x20, word 3) + (pitch<<16 | height). The 12 argument bytes of
 * every call stay on the stack and one adda.w #$30 disposes of them.
 * Fixed (stack check): Line-A frame now stores the ROM's SR 0x2700 and the
 * resume PC past the opcode+nop (ret_pc+2, i.e. opcode+4). */
#include "bb_auto.h"

/* Line-A dispatcher 0x0EA2BC for $A023: build the format-0 frame under the
 * caller's twelve argument bytes, save D0/A0 at A6-8/A6-4, run the handler
 * through its jsr slot and let it answer in D0 (it writes A6-8), then drop
 * the frame so only the arguments remain. */
static int linea_a023(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;

    r->a[7] -= 8u;                                  /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);                 /* SR at the trap: supervisor, IPL 7 (as the ROM runs it) */
    wr32(m, r->a[7] + 2u, ret_pc + 2u);             /* resume PC past the opcode word + nop */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                         /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                  /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);                   /* 0x0EA2D4 jsr handler */
    if (Bb_0EF440(m, r) < 0)                        /* 0x0EF440 row blit */
        return -1;
    r->d[0] = rd32(m, frame - 8u);                  /* 0x0EA2DC movem.l (a7)+ */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                       /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_000464(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    push_long(m, r, a5 - 0x71B8u);                  /* 0x000464 pea.l -$71b8(a5) */
    push_long(m, r, 0x00200058u);                   /* 0x000468 move.l #$200058,-(a7) */
    push_long(m, r, 0x00020003u);                   /* 0x00046E move.l #$20003,-(a7) */
    if (linea_a023(m, r, 0x000476u) < 0)            /* 0x000474 dc.w $a023 */
        return -1;

    push_long(m, r, a5 - 0x66B8u);                  /* 0x000478 pea.l -$66b8(a5) */
    push_long(m, r, 0x004000A0u);                   /* 0x00047C move.l #$4000a0,-(a7) */
    push_long(m, r, 0x00020003u);                   /* 0x000482 move.l #$20003,-(a7) */
    if (linea_a023(m, r, 0x00048Au) < 0)            /* 0x000488 dc.w $a023 */
        return -1;

    push_long(m, r, a5 - 0x3EB8u);                  /* 0x00048C pea.l -$3eb8(a5) */
    push_long(m, r, 0x00800014u);                   /* 0x000490 move.l #$800014,-(a7) */
    push_long(m, r, 0x00020003u);                   /* 0x000496 move.l #$20003,-(a7) */
    if (linea_a023(m, r, 0x00049Eu) < 0)            /* 0x00049C dc.w $a023 */
        return -1;

    push_long(m, r, a5 - 0x34B8u);                  /* 0x0004A0 pea.l -$34b8(a5) */
    push_long(m, r, 0x00200010u);                   /* 0x0004A4 move.l #$200010,-(a7) */
    push_long(m, r, 0x00020003u);                   /* 0x0004AA move.l #$20003,-(a7) */
    if (linea_a023(m, r, 0x0004B2u) < 0)            /* 0x0004B0 dc.w $a023 */
        return -1;

    r->a[7] += 0x30u;                               /* 0x0004B4 adda.w #$30,a7 */
    r->a[7] += 4u;                                  /* 0x0004B8 rts */
    return 0;
}
