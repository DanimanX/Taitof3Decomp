/* ROM 0x0683E8: task: start the five letter tasks (0x06848A, numbered by A5+0x6A48), one per frame, and end. */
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

/* ROM 0x000CFE: free the current task slot and leave to the scheduler. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                 /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                      /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                            /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_0683E8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0683E8u: goto L_0683E8;
    case 0x068408u: goto L_068408;
    case 0x068422u: goto L_068422;
    case 0x06843Cu: goto L_06843C;
    case 0x068456u: goto L_068456;
    case 0x068470u: goto L_068470;
    default: return -1;
    }

L_0683E8:
    wr32(m, a5 + 0x6A48u, 0x00000000u);                             /* 0x0683E8 move.l #$0, $6a48(a5) */
    if (spawn(m, r, 0x0006848Au, 0x002Bu, 0x000683FEu) < 0) return -1; /* 0x0683F0..0x0683FE move.l #$6848a, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x00068408u);                       /* 0x068400..0x068404 move.w #$1, -(a7) ; jsr $a86.w */
L_068408:
    r->a[7] += 2u;                                                  /* 0x068408 addq.l #$2, a7 */
    if (spawn(m, r, 0x0006848Au, 0x002Bu, 0x00068418u) < 0) return -1; /* 0x06840A..0x068418 move.l #$6848a, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x00068422u);                       /* 0x06841A..0x06841E move.w #$1, -(a7) ; jsr $a86.w */
L_068422:
    r->a[7] += 2u;                                                  /* 0x068422 addq.l #$2, a7 */
    if (spawn(m, r, 0x0006848Au, 0x002Bu, 0x00068432u) < 0) return -1; /* 0x068424..0x068432 move.l #$6848a, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x0006843Cu);                       /* 0x068434..0x068438 move.w #$1, -(a7) ; jsr $a86.w */
L_06843C:
    r->a[7] += 2u;                                                  /* 0x06843C addq.l #$2, a7 */
    if (spawn(m, r, 0x0006848Au, 0x002Bu, 0x0006844Cu) < 0) return -1; /* 0x06843E..0x06844C move.l #$6848a, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x00068456u);                       /* 0x06844E..0x068452 move.w #$1, -(a7) ; jsr $a86.w */
L_068456:
    r->a[7] += 2u;                                                  /* 0x068456 addq.l #$2, a7 */
    if (spawn(m, r, 0x0006848Au, 0x002Bu, 0x00068466u) < 0) return -1; /* 0x068458..0x068466 move.l #$6848a, -(a7) ; move.w #$2b, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x00068470u);                       /* 0x068468..0x06846C move.w #$1, -(a7) ; jsr $a86.w */
L_068470:
    r->a[7] += 2u;                                                  /* 0x068470 addq.l #$2, a7 */
    return call(m, r, 0x00068476u, sKk_000CFE);                     /* 0x068472 jsr $cfe.w */
}
