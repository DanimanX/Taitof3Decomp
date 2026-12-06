/* ROM 0x0004BA: boot/init chain of seven Line-A services: stop task slot 1
 * (0xA042 -> 0x0E975E), copy the 0x50-byte boot block 0x0EDD74 to A5-0x791C
 * (jsr 0x0EDD60), clear the 8 KiB character map (0xA002 -> 0x0EEA46), clear
 * the eight timed callback slots (0xA01C -> 0x0ED7D8), the 64 queued copies
 * (0xA01D -> 0x0ED838), the four object arrays selected by A6+0xD = 0x0F
 * (0xA00B -> 0x0EEBBA), the four block arrays selected by the same byte
 * (0xA020 -> 0x0EF08C) and finally set the scheduler rate to 0x100 (0xA040 ->
 * 0x0E9740).  Every service keeps its arguments on the stack; the four
 * one-word calls dispose of them with addq.l #2,a7, the routine returns.
 * Fixed (stack check): fixed Line-A stacked PCs to opcode+4, updated A0 in
 * line_a, updated D1/A0 in h_0E9784 loop, and computed trap SR (IPL 7 + CCR). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher frame for one service.  The 68020 stacks
 * SR, PC, format word; link.w a6,#0 and movem.l d0/a0 follow, then the opcode
 * word at the stacked PC selects the handler ((opcode & 0x7F) * 4 into the
 * table at 0x0EA2E4) and D0 = opcode & 0x7F.  The handler is reached by
 * jsr 0x0EA2DA, the dispatcher then reloads D0/A0 from the frame and rtes to
 * opcode+4, so the pushed arguments stay on the stack. */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t opc,
                  uint16_t trap_sr, int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, trap_sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = ret_pc;                           /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->sr = rd16(m, frame + 4u);
    r->a[7] = frame + 12u;
    return 0;
}

static uint16_t sr_nz_word(uint16_t sr, uint16_t v)
{
    return (uint16_t)(((sr | 0x0700u) & ~0x000Fu) |
                      (v == 0u ? 0x0004u : (v & 0x8000u ? 0x0008u : 0x0000u)));
}

/* ROM 0x0E9784: stop every task whose parent slot (byte +1 of its 0x10-byte
 * record) equals D0, walking the 16 records at A5-0x7FE4 with D2 as the slot
 * index (each match re-enters 0xA042).  D1/D2 are saved; A0 walks past the
 * table. */
static int h_0E9784(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0E975E: Line-A 0xA042 handler.  Stop task slot A6+0xC: if its record
 * has bit 7 set, deactivate it through 0xA013 (0x0E96A2, which clears the
 * busy bit and the task tables) and then stop its children (0x0E9784). */
static int h_0E975E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x7FE4u;                 /* 0x0E9764 lea -$7fe4(a5),a0 */
    uint16_t d0;

    push_long(m, r, r->d[1]);                   /* 0x0E975E move.l d1,-(a7) */
    r->a[0] = a0;
    d0 = rd16(m, r->a[6] + 0x0Cu);              /* 0x0E9760 move.w $c(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(uint16_t)(d0 << 4); /* 0x0E9768/0x0E976A */
    if ((rd8(m, a0 + (uint16_t)(uint16_t)(d0 << 4)) & 0x80u) != 0u) { /* 0x0E976C btst #7 */
        push_word(m, r, d0);                    /* 0x0E9774 move.w d0,-(a7) */
        if (line_a(m, r, 0x000E977Au, 0xA013u, sr_nz_word(r->sr, d0), Bb_0E96A2) < 0) /* 0x0E9776 dc.w $a013 */
            return -1;
        r->a[7] += 2u;                          /* 0x0E977A addq.l #2,a7 */
        push_long(m, r, 0x000E9780u);           /* 0x0E977C bsr.w $e9784 */
        if (h_0E9784(m, r) < 0)
            return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                 /* 0x0E9780 move.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0E9782 rts */
    return 0;
}

static int h_0E9784(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint8_t d2 = 0;

    r->a[7] -= 8u;                              /* 0x0E9784 movem.l d1-d2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    r->d[2] = 0u;                               /* 0x0E9788 moveq #$0,d2 */
    r->d[1] = 0x0000000Fu;                      /* 0x0E978A moveq #$f,d1 */
    for (unsigned i = 0; i < 16u; ++i) {
        if ((uint8_t)d0 == rd8(m, a0 + 1u)) {   /* 0x0E978C cmp.b $1(a0),d0 */
            push_word(m, r, d2);                /* 0x0E9792 move.w d2,-(a7) */
            if (line_a(m, r, 0x000E9798u, 0xA042u, sr_nz_word(r->sr, d2), h_0E975E) < 0) /* 0x0E9794 */
                return -1;
            r->a[7] += 2u;                      /* 0x0E9798 addq.l #2,a7 */
        }
        d2++;                                   /* 0x0E979A addq.b #1,d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
        a0 += 0x10u;                            /* 0x0E979C adda.w #$10,a0 */
        r->a[0] = a0;
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x0E97A0 dbra d1 */
    }
    r->d[2] = rd32(m, r->a[7] + 4u);            /* 0x0E97A4 movem.l (a7)+,d1-d2 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u;
    r->a[7] += 4u;                              /* 0x0E97A8 rts */
    return 0;
}

/* ROM 0x0EDD60: copy the 0x50 bytes at 0x0EDD74 to A5-0x791C; A0/A1 end past
 * the destination/source, D1 = 0xFFFF from the dbra. */
static void h_0EDD60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[5] - 0x791Cu;            /* 0x0EDD60 lea -$791c(a5),a0 */
    uint32_t a1 = 0x000EDD74u;                  /* 0x0EDD64 lea $edd74(pc),a1 */
    uint8_t last = 0u;

    for (unsigned i = 0; i < 0x50u; ++i) {      /* 0x0EDD6A moveq #$4f,d1 ; dbra */
        last = rd8(m, a1);
        wr8(m, a0, last);
        a0 += 1u;
        a1 += 1u;
    }
    r->sr = (uint16_t)((r->sr & ~0x000Fu) |
                       (last == 0u ? 0x0004u : (last & 0x80u ? 0x0008u : 0x0000u)));
    r->d[1] = 0x0000FFFFu;                      /* 0x0EDD6A moveq #$4f,d1 ; dbra */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                              /* 0x0EDD72 rts */
}

int Bb_0004BA(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                        /* 0x0004BA move.w #$1,-(a7) */
    if (line_a(m, r, 0x0004C2u, 0xA042u, sr_nz_word(r->sr, 1u), h_0E975E) < 0) /* 0x0004BE dc.w $a042 */
        return -1;
    r->a[7] += 2u;                              /* 0x0004C2 addq.l #$2,a7 */

    push_long(m, r, 0x0004CAu);                 /* 0x0004C4 jsr $edd60.l */
    h_0EDD60(m, r);

    if (line_a(m, r, 0x0004CEu, 0xA002u, (uint16_t)(r->sr | 0x0700u), Bb_0EEA46) < 0) /* 0x0004CA dc.w $a002 */
        return -1;
    if (line_a(m, r, 0x0004D2u, 0xA01Cu, (uint16_t)(r->sr | 0x0700u), Bb_0ED7D8) < 0) /* 0x0004CE dc.w $a01c */
        return -1;
    if (line_a(m, r, 0x0004D6u, 0xA01Du, (uint16_t)(r->sr | 0x0700u), Bb_0ED838) < 0) /* 0x0004D2 dc.w $a01d */
        return -1;

    push_word(m, r, 0x000Fu);                   /* 0x0004D6 move.w #$f,-(a7) */
    if (line_a(m, r, 0x0004DEu, 0xA00Bu, sr_nz_word(r->sr, 0x000Fu), Bb_0EEBBA) < 0) /* 0x0004DA dc.w $a00b */
        return -1;
    r->a[7] += 2u;                              /* 0x0004DE addq.l #$2,a7 */

    push_word(m, r, 0x000Fu);                   /* 0x0004E0 move.w #$f,-(a7) */
    if (line_a(m, r, 0x0004E8u, 0xA020u, sr_nz_word(r->sr, 0x000Fu), Bb_0EF08C) < 0) /* 0x0004E4 dc.w $a020 */
        return -1;
    r->a[7] += 2u;                              /* 0x0004E8 addq.l #$2,a7 */

    push_word(m, r, 0x0100u);                   /* 0x0004EA move.w #$100,-(a7) */
    if (line_a(m, r, 0x0004F2u, 0xA040u, sr_nz_word(r->sr, 0x0100u), Bb_0E9740) < 0) /* 0x0004EE dc.w $a040 */
        return -1;
    r->a[7] += 2u;                              /* 0x0004F2 addq.l #$2,a7 */

    r->a[7] += 4u;                              /* 0x0004F4 rts */
    return 0;
}
