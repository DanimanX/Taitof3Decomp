/* ROM 0x040004: stage-start task body segment: yields one frame, then clears
 * 0x45B4(A5), kills task 0x15 and resets fighter round fields (0x03F374),
 * and runs 0x050682 (scroll/palette setup) up to its yield. The rest
 * (jsr 0x03F3B0, move.w #1,$13a4(a5), fall-through into 0x040026) runs
 * after 0x050682 resumes and returns to 0x04001C. */
#include "kk_auto.h"

/* ROM 0x03F374: kill task 0x15 (0x000B56) and clear per-round fighter state */
static int sKk_03F374(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_word(m, r, 0x0015u);                      /* 0x03F374 move.w #$15, -(a7) */
    push_long(m, r, 0x0003F37Cu);                  /* 0x03F378 jsr $b56.w */
    r->pc = 0x000B56u;
    if (Kk_000B56(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    r->a[7] += 2u;                                 /* 0x03F37C addq.l #$2, a7 */
    wr8(m, a5 + 0x139Au, 0u);                      /* 0x03F37E sf.b $139a(a5) */
    wr8(m, a5 + 0x13A2u, 0u);                      /* 0x03F382 sf.b $13a2(a5) */
    r->a[0] = a5 + 0x31CCu;                        /* 0x03F386 lea.l $31cc(a5), a0 */
    r->a[1] = a5 + 0x33CCu;                        /* 0x03F38A lea.l $33cc(a5), a1 */
    wr16(m, r->a[0] + 0xE4u, 0u);                  /* 0x03F38E */
    wr16(m, r->a[1] + 0xE4u, 0u);                  /* 0x03F392 */
    wr16(m, r->a[0] + 0xEAu, 0u);                  /* 0x03F396 */
    wr16(m, r->a[1] + 0xEAu, 0u);                  /* 0x03F39A */
    wr16(m, r->a[0] + 0xECu, 0u);                  /* 0x03F39E */
    wr16(m, r->a[1] + 0xECu, 0u);                  /* 0x03F3A2 */
    wr16(m, a5 - 0x1E96u, 0u);                     /* 0x03F3A6 clr.w -$1e96(a5) */
    wr16(m, a5 - 0x1E90u, 0u);                     /* 0x03F3AA clr.w -$1e90(a5) */
    r->a[7] += 4u;                                 /* 0x03F3AE rts */
    return 0;
}

int Kk_040004(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x040004u: goto L_040004;
    case 0x04000Cu: goto L_04000C;
    case 0x04001Cu: goto L_04001C;                                 /* return of 0x050682 after its yields */
    case 0x040020u: goto L_040020;                                 /* return of 0x03F3B0 after its yield */
    default: return -1;
    }

L_040004:
    push_word(m, r, 0x0001u);                      /* 0x040004 move.w #$1, -(a7) */
    push_long(m, r, 0x0004000Cu);                  /* 0x040008 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_04000C:
    r->a[7] += 2u;                                 /* 0x04000C addq.l #$2, a7 */
    wr8(m, r->a[5] + 0x45B4u, 0u);                 /* 0x04000E sf.b $45b4(a5) */
    push_long(m, r, 0x00040016u);                  /* 0x040012 jsr $3f374(pc) */
    if (sKk_03F374(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                          /* this task stopped its own group */
    push_long(m, r, 0x0004001Cu);                  /* 0x040016 jsr $50682.l */
    r->pc = 0x050682u;
    if (Kk_050682(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;              /* 0x050682 yields (via 0x04CCD6) */
    return -1; /* not counted: impossible, 050682 always yields */

L_04001C:
    push_long(m, r, 0x00040020u);                                  /* 0x04001C jsr $3f3b0(pc) */
    r->pc = 0x0003F3B0u;
    return Kk_03F3B0(m, r);                                        /* always yields */

L_040020:
    wr16(m, r->a[5] + 0x13A4u, 0x0001u);                           /* 0x040020 move.w #$1,$13a4(a5) */
    r->pc = 0x00040026u;
    return Kk_040026(m, r);                                        /* falls into 0x040026 */
}
