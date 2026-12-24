/* ROM 0x087604: cutscene task: set the scene up (0x087578, palette, 0x043434, task 0x087756), then animate three scripted sprite
 * pairs frame by frame until A5+0x760C reaches 0x20, and hold the last script. */
#include "kk_auto.h"

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* move.w #frames,-(a7) ; jsr $a86.w: end of the segment, the task goes on at resume */
static int yield(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

/* move.l #entry,-(a7) ; move.w #type,-(a7) ; jsr $c56.w ; addq.l #6,a7: start a task */
static int spawn(const f3mem_t *m, f3regs_t *r, uint32_t entry, uint16_t type, uint32_t ret)
{
    push_long(m, r, entry);
    push_word(m, r, type);
    if (call(m, r, ret, Kk_000C56) < 0) return -1;
    r->a[7] += 6u;
    return 0;
}

/* ROM 0x087514: start the animation script A0 (a list of {frame, time}) in the player state A2: the pointer one entry back, time 0. */
static int sKk_087514(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] -= 4u;                                                  /* 0x087514 subq.l #$4, a0 */
    wr32(m, r->a[2], r->a[0]);                                      /* 0x087516 move.l a0, (a2) */
    wr16(m, r->a[2] + 4u, 0u);                                      /* 0x087518 clr.w $4(a2) */
    r->a[7] += 4u; return 0;                                        /* 0x08751C rts */
}

int Kk_087604(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x087514u: { if (sKk_087514(m, r) < 0) return -1; r->pc = rd32(m, r->a[7] - 4u); return 0; }   /* back at the address that its rts took */
    case 0x087604u: goto L_087604;
    case 0x08761Au: goto L_08761A;
    case 0x087628u: goto L_087628;
    case 0x087634u: goto L_087634;
    case 0x08766Au: goto L_08766A;
    case 0x0876BEu: goto L_0876BE;
    case 0x087700u: goto L_087700;
    case 0x0874A0u:                                                 /* back in 0x087492, which returns to 0x087628 */
        if (Kk_087492(m, r) < 0) return -1;
        if (r->pc != 0x00087628u) return 0;                         /* yielded, or 0x087492 called from another place */
        goto L_087628;
    default: return -1;
    }

L_087604:
    push_long(m, r, r->a[6]); r->a[6] = r->a[7];                    /* 0x087604 link.w a6, #$ffe0 */
    r->a[7] -= 0x20u;
    wr8(m, a5 + 0x760Cu, 0u);                                       /* 0x087608 clr.b $760c(a5) */
    wr16(m, a5 + 0x45ACu, 0x0010u);                                 /* 0x08760C move.w #$10, $45ac(a5) */
    r->d[2] = set_word(r->d[2], 0u);                                /* 0x087612 clr.w d2 */
    r->d[3] = set_word(r->d[3], 0u);                                /* 0x087614 clr.w d3 */
    r->pc = 0x00087578u;
    return call(m, r, 0x0008761Au, Kk_087578);                      /* 0x087616 jsr $87578(pc): yields inside, comes back at 0x08761A */
L_08761A:
    r->d[0] = 0x1360001Fu;                                          /* 0x08761A move.l #$1360001f, d0 */
    r->a[0] = 0x000875C4u;                                          /* 0x087620 lea.l $875c4(pc), a0 */
    if (call(m, r, 0x00087628u, Kk_087492) < 0) return -1;          /* 0x087624 jsr $87492(pc) */
    if (r->pc == 0x00000A86u) return 0;                             /* queue full: yielded inside the callee */
L_087628:
    r->d[0] = set_word(r->d[0], 0x0000u);                           /* 0x087628 move.w #$0, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                 /* 0x08762C move.w d0, d1 */
    r->pc = 0x00043434u;
    return call(m, r, 0x00087634u, Kk_043434);                      /* 0x08762E jsr $43434.l: yields inside, comes back at 0x087634 */
L_087634:
    if (spawn(m, r, 0x00087756u, 0x000Au, 0x00087642u) < 0) return -1; /* 0x087634..0x087642 move.l #$87756, -(a7) ; move.w #$a, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
L_087644:
    r->d[0] = 0x00000000u;                                          /* 0x087644 moveq #$0, d0 */
    r->a[0] = 0x00087728u;                                          /* 0x087646 lea.l $87728(pc), a0 */
    if (call(m, r, 0x0008764Eu, Kk_08751E) < 0) return -1;          /* 0x08764A jsr $8751e(pc) */
    r->d[0] = 0x00000000u;                                          /* 0x08764E moveq #$0, d0 */
    r->a[0] = 0x00087704u;                                          /* 0x087650 lea.l $87704(pc), a0 */
    if (call(m, r, 0x00087658u, Kk_08751E) < 0) return -1;          /* 0x087654 jsr $8751e(pc) */
    r->d[0] = 0x00000000u;                                          /* 0x087658 moveq #$0, d0 */
    r->a[0] = 0x00087716u;                                          /* 0x08765A lea.l $87716(pc), a0 */
    if (call(m, r, 0x00087662u, Kk_08751E) < 0) return -1;          /* 0x08765E jsr $8751e(pc) */
    return yield(m, r, 0x0001u, 0x0008766Au);                       /* 0x087662..0x087666 move.w #$1, -(a7) ; jsr $a86.w */
L_08766A:
    r->a[7] += 2u;                                                  /* 0x08766A addq.l #$2, a7 */
    if (rd8(m, a5 + 0x760Cu) == 0u) goto L_087644;                  /* 0x08766C..0x087670 tst.b $760c(a5) ; beq.b $87644 */
    r->a[0] = 0x0008773Au;                                          /* 0x087672 lea.l $8773a(pc), a0 */
    r->a[2] = r->a[6] - 0x0006u;                                    /* 0x087676 lea.l -$6(a6), a2 */
    if (call(m, r, 0x0008767Eu, sKk_087514) < 0) return -1;         /* 0x08767A jsr $87514(pc) */
    r->d[7] = 0x00000000u;                                          /* 0x08767E moveq #$0, d7 */
L_087680:
    r->a[2] = r->a[6] - 0x0006u;                                    /* 0x087680 lea.l -$6(a6), a2 */
    if (call(m, r, 0x00087688u, Kk_0874BA) < 0) return -1;          /* 0x087684 jsr $874ba(pc) */
    r->a[0] = 0x00087728u;                                          /* 0x087688 lea.l $87728(pc), a0 */
    if (call(m, r, 0x00087690u, Kk_08751E) < 0) return -1;          /* 0x08768C jsr $8751e(pc) */
    r->d[0] = 0x00000000u;                                          /* 0x087690 moveq #$0, d0 */
    if ((uint16_t)r->d[7] < 0x0010u) goto L_08769A;                 /* 0x087692..0x087696 cmpi.w #$10, d7 ; bcs.b $8769a */
    r->d[0] = 0x00000001u;                                          /* 0x087698 moveq #$1, d0 */
L_08769A:
    r->a[0] = 0x00087716u;                                          /* 0x08769A lea.l $87716(pc), a0 */
    if (call(m, r, 0x000876A2u, Kk_08751E) < 0) return -1;          /* 0x08769E jsr $8751e(pc) */
    r->d[0] = 0x00000000u;                                          /* 0x0876A2 moveq #$0, d0 */
    if ((uint16_t)r->d[7] < 0x0016u) goto L_0876AC;                 /* 0x0876A4..0x0876A8 cmpi.w #$16, d7 ; bcs.b $876ac */
    r->d[0] = 0x00000001u;                                          /* 0x0876AA moveq #$1, d0 */
L_0876AC:
    r->a[0] = 0x00087704u;                                          /* 0x0876AC lea.l $87704(pc), a0 */
    if (call(m, r, 0x000876B4u, Kk_08751E) < 0) return -1;          /* 0x0876B0 jsr $8751e(pc) */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x0876B4 addq.w #$1, d7 */
    return yield(m, r, 0x0001u, 0x000876BEu);                       /* 0x0876B6..0x0876BA move.w #$1, -(a7) ; jsr $a86.w */
L_0876BE:
    r->a[7] += 2u;                                                  /* 0x0876BE addq.l #$2, a7 */
    if (rd8(m, a5 + 0x760Cu) != 0x20u) goto L_087680;               /* 0x0876C0..0x0876C6 cmpi.b #$20, $760c(a5) ; bne.b $87680 */
    r->a[0] = 0x00087748u;                                          /* 0x0876C8 lea.l $87748(pc), a0 */
    r->a[2] = r->a[6] - 0x0006u;                                    /* 0x0876CC lea.l -$6(a6), a2 */
    if (call(m, r, 0x000876D4u, sKk_087514) < 0) return -1;         /* 0x0876D0 jsr $87514(pc) */
L_0876D4:
    r->a[2] = r->a[6] - 0x0006u;                                    /* 0x0876D4 lea.l -$6(a6), a2 */
    if (call(m, r, 0x000876DCu, Kk_0874BA) < 0) return -1;          /* 0x0876D8 jsr $874ba(pc) */
    r->a[0] = 0x00087728u;                                          /* 0x0876DC lea.l $87728(pc), a0 */
    if (call(m, r, 0x000876E4u, Kk_08751E) < 0) return -1;          /* 0x0876E0 jsr $8751e(pc) */
    r->d[0] = 0x00000001u;                                          /* 0x0876E4 moveq #$1, d0 */
    r->a[0] = 0x00087716u;                                          /* 0x0876E6 lea.l $87716(pc), a0 */
    if (call(m, r, 0x000876EEu, Kk_08751E) < 0) return -1;          /* 0x0876EA jsr $8751e(pc) */
    r->d[0] = 0x00000001u;                                          /* 0x0876EE moveq #$1, d0 */
    r->a[0] = 0x00087704u;                                          /* 0x0876F0 lea.l $87704(pc), a0 */
    if (call(m, r, 0x000876F8u, Kk_08751E) < 0) return -1;          /* 0x0876F4 jsr $8751e(pc) */
    return yield(m, r, 0x0001u, 0x00087700u);                       /* 0x0876F8..0x0876FC move.w #$1, -(a7) ; jsr $a86.w */
L_087700:
    r->a[7] += 2u; goto L_0876D4;                                   /* 0x087700 addq.l #$2, a7 ; 0x087702 bra.b $876d4 */
}
