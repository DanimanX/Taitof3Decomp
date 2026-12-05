/* ROM 0x0D1C72: stage the next game-mode transition: stop task slot 6
 * (Line-A 0xA042 -> 0x0E975E; slot 5 is stopped just before this entry, at
 * 0x0D1C6A), clear the player record A5-0x3280 and the two mode words
 * A5+0x49C/A5+0x49E, wipe the A5-0x7D84 counters (jsr 0x006480) and clear
 * the object tables listed at ROM 0x00BD88 (jsr 0x017578), fill the 0x61C000
 * gfx bank with 0x0D<<9 (jsr 0x01C78C), clear the 64 KiB pivot RAM at
 * 0x630000 (jsr 0x00385A), clear the four tilemap banks (jsr 0x01B3E0),
 * wipe the counters and object tables again, then push the yield argument
 * 0x41 for the Line-A 0xA010 task yield.
 *
 *   0D1C72  addq.l #$2,a7 ; move.w #$6,-(a7) ; dc.w $a042 ; addq.l #$2,a7
 *   0D1C7E  move.l #$0,-$3280(a5) ; move.w #$0,$49c(a5) ; move.w #$0,$49e(a5)
 *   0D1C92  jsr $6480 ; pea.l $bd88 ; jsr $17578 ; adda.w #$4,a7
 *   0D1CA8  move.w #$d,-(a7) ; jsr $1c78c ; adda.w #$2,a7
 *   0D1CB6  jsr $385a ; jsr $1b3e0 ; jsr $6480 ; pea.l $bd88 ; jsr $17578
 *   0D1CD4  adda.w #$4,a7 ; move.w #$41,-(a7)   <- capture post 0x0D1CDC
 *   0D1CDC  dc.w $a010 (task yield 0x0E9716)
 *   0D1CE2  tst.b $21c(a5) ; beq 0D1CF0 ; cmpi.b #$2,-$326b(a5) ; bne 0D1CFC
 *   0D1CF0  move.w #$ffff,$20c8(a5) ; jsr $45b5c
 *   0D1CFC  move.w #$0,$4a0(a5) ; move.b #$0,$1fa(a5)
 *   0D1D08  jsr $edd60 ; jsr $45afa ; rts
 *
 * The 0xA010 yield at 0x0D1CDC hands the frame to the scheduler, so the tail
 * from 0x0D1CE2 to the rts at 0x0D1D14 is outside every capture (gameplay
 * never enters this entry, and an injected call never resumes after the
 * yield): it is not translated here, the draft stops where the capture's post
 * state is taken (0x0D1CDC). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher frame for one service.  The 68020 stacks
 * SR, PC and the format word; link.w a6,#0 and movem.l d0/a0 follow, then
 * the opcode word at the stacked PC selects the handler ((opcode & 0x7F) * 4
 * into the table at 0x0EA2E4) and D0 = opcode & 0x7F.  The handler is called
 * through jsr 0x0EA2DA; the dispatcher then reloads D0/A0 from the frame
 * (A6-8 / A6-4) and rtes to opcode+4, so the pushed arguments stay on the
 * stack. */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    /* 0x0EA2C4 movea.l $6(a6),a0: A0 = the stacked PC (the Line-A opcode);
     * 0x0EA2C8 move.w (a0)+,d0 reads it, 0x0EA2CA addq.l #$2,a0 skips the
     * filler word, 0x0EA2CC stores the advanced PC back into the frame. */
    r->a[0] = opc_pc;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | opc;
    r->a[0] += 4u;
    wr32(m, frame + 6u, r->a[0]);               /* 0x0EA2CC move.l a0,$6(a6) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0E9784: stop every task whose parent slot (byte +1 of its 0x10-byte
 * record) equals D0, walking the 16 records at A5-0x7FE4 with D2 as the slot
 * index (each match re-enters 0xA042).  D1/D2 are saved; A0 walks past the
 * table. */
static int s_0E9784(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0E975E: Line-A 0xA042 handler.  Stop task slot A6+0xC: if its record
 * has bit 7 set, deactivate it through 0xA013 (0x0E96A2, which clears the
 * busy bit and the task tables) and then stop its children (0x0E9784).  Same
 * handler as the boot chain's stop of slot 1 (bublbob2/src/bb_0004BA.c). */
static int s_0E975E(const f3mem_t *m, f3regs_t *r)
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
        if (line_a(m, r, 0x000E9776u, 0xA013u, Bb_0E96A2) < 0) /* 0x0E9776 dc.w $a013 */
            return -1;
        r->a[7] += 2u;                          /* 0x0E977A addq.l #2,a7 */
        push_long(m, r, 0x000E9780u);           /* 0x0E977C bsr.w $e9784 */
        if (s_0E9784(m, r) < 0)
            return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                 /* 0x0E9780 move.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0E9782 rts */
    return 0;
}

static int s_0E9784(const f3mem_t *m, f3regs_t *r)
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
            if (line_a(m, r, 0x000E9794u, 0xA042u, s_0E975E) < 0) /* 0x0E9794 */
                return -1;
            r->a[7] += 2u;                      /* 0x0E9798 addq.l #2,a7 */
        }
        d2++;                                   /* 0x0E979A addq.b #1,d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
        a0 += 0x10u;                            /* 0x0E979C adda.w #$10,a0 */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu; /* 0x0E97A0 dbra d1 */
    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7] + 4u);            /* 0x0E97A4 movem.l (a7)+,d1-d2 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u;
    r->a[7] += 4u;                              /* 0x0E97A8 rts */
    return 0;
}

/* ROM 0x00385A: clear the 0x4000 longs (64 KiB) of pivot RAM at 0x630000; D0/D1/A0 are
 * saved, A0 ends past the block and D0 = 0xFFFF, D1 = 0 from the dbra. */
static void s_00385A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00630000u;                  /* 0x00385E lea $630000,a0 */

    r->a[7] -= 12u;                             /* 0x00385A movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    r->d[1] = 0u;                               /* 0x003868 moveq #$0,d1 */
    for (unsigned i = 0; i < 0x4000u; ++i) {    /* 0x003864 move.w #$3fff,d0 ; dbra */
        wr32(m, a0, r->d[1]);
        a0 += 4u;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu; /* the dbra underflows */
    r->a[0] = a0;
    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x003870 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                              /* 0x003874 rts */
}

int Bb_0D1C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                              /* 0x0D1C72 addq.l #$2,a7 */
    push_word(m, r, 0x0006u);                   /* 0x0D1C74 move.w #$6,-(a7) */
    if (line_a(m, r, 0x000D1C78u, 0xA042u, s_0E975E) < 0) /* 0x0D1C78 dc.w $a042 */
        return -1;
    r->a[7] += 2u;                              /* 0x0D1C7C addq.l #$2,a7 */

    wr32(m, a5 - 0x3280u, 0u);                  /* 0x0D1C7E move.l #$0,-$3280(a5) */
    wr16(m, a5 + 0x049Cu, 0u);                  /* 0x0D1C86 move.w #$0,$49c(a5) */
    wr16(m, a5 + 0x049Eu, 0u);                  /* 0x0D1C8C move.w #$0,$49e(a5) */

    push_long(m, r, 0x000D1C98u);               /* 0x0D1C92 jsr $6480 */
    if (Bb_006480(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000BD88u);               /* 0x0D1C98 pea.l $bd88 */
    push_long(m, r, 0x000D1CA4u);               /* 0x0D1C9E jsr $17578 */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x0D1CA4 adda.w #$4,a7 */

    push_word(m, r, 0x000Du);                   /* 0x0D1CA8 move.w #$d,-(a7) */
    push_long(m, r, 0x000D1CB2u);               /* 0x0D1CAC jsr $1c78c */
    if (Bb_01C78C(m, r) < 0)
        return -1;
    r->a[7] += 2u;                              /* 0x0D1CB2 adda.w #$2,a7 */

    push_long(m, r, 0x000D1CBCu);               /* 0x0D1CB6 jsr $385a */
    s_00385A(m, r);

    push_long(m, r, 0x000D1CC2u);               /* 0x0D1CBC jsr $1b3e0 */
    if (Bb_01B3E0(m, r) < 0)
        return -1;

    push_long(m, r, 0x000D1CC8u);               /* 0x0D1CC2 jsr $6480 */
    if (Bb_006480(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000BD88u);               /* 0x0D1CC8 pea.l $bd88 */
    push_long(m, r, 0x000D1CD4u);               /* 0x0D1CCE jsr $17578 */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                              /* 0x0D1CD4 adda.w #$4,a7 */

    push_word(m, r, 0x0041u);                   /* 0x0D1CD8 move.w #$41,-(a7) */
    /* 0x0D1CDC dc.w $a010: task yield (0x0E9716) hands the frame to the
     * scheduler; capture post is 0x0D1CDC (SP = entry SP).  The tail from
     * 0x0D1CE2 (tst.b $21c(a5) ... jsr $45afa ; rts at 0x0D1D14) is reached
     * only after the yield resumes this task, which no capture does. */
    return 0;
}
