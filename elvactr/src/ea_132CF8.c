/* ROM 0x132CF8: per-frame "spawned twice" latch - if the word at A5-0x842 is
 * neither 0 nor the 0x1FF01 sentinel, spawn one object from the record staged
 * there and give it +0x5C = 1 (0x16ABC8); then do the same for the record at
 * A5+0x9A, giving +0x5C = 2 (0x16ABEE). */
#include "ea_auto.h"

/* Set when a callee reached from a helper could not finish: the entry then reports the bail. */
static int ea_callee_bailed;

/* 0x16AC14: type 0x179 initialiser - point the script field +0x1C at 0x16AC58
 * and run the shared object-init tail at 0x3A4A (four step handlers, work
 * area A4+0x34 in +0x20, A6 and +0 re-armed at 0x3A7A). The 0x3A4A rts returns
 * to 0x0039B2 inside 0x393C, so this is not a call: it uses no stack. */
static void s_init_179(const f3mem_t *m, f3regs_t *r, uint32_t obj)
{
    wr32(m, obj + 0x001Cu, 0x0016AC58u);          /* 0x16AC14 */
    wr32(m, obj + 0x000Cu, 0x00003A9Au);          /* 0x003A4A jmp $3a4a.w */
    wr32(m, obj + 0x0010u, 0x00003AA0u);          /* 0x003A52 */
    wr32(m, obj + 0x0014u, 0x00003AA6u);          /* 0x003A5A */
    wr32(m, obj + 0x0018u, 0x00003AACu);          /* 0x003A62 */
    wr32(m, obj + 0x0020u, obj + 0x0034u);        /* 0x003A6A / 0x003A6E */
    r->a[6] = 0x00003A7Au;                        /* 0x003A72 lea.l $3a7a(pc),a6 */
    wr32(m, obj + 0x0000u, r->a[6]);              /* 0x003A76 move.l a6,(a4) */
}

/* 0x16ABC8: stage the record at A5-0x842 (x = 0, y = 0, id = 0x179), create
 * the object with 0x393C, run the type-0x179 initialiser 0x16AC14 on it and
 * tag it with +0x5C = 1. */
static void s_16abc8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], d0;

    wr16(m, a5 - 0x60C6u, 0u);                    /* 0x16ABC8 */
    wr16(m, a5 - 0x60C4u, 0u);                    /* 0x16ABCE */
    wr16(m, a5 - 0x60C2u, 0x0179u);               /* 0x16ABD4 */
    push_long(m, r, 0x16ABE0u);                   /* 0x16ABDA jsr $393c.l */
    if (Ea_00393C(m, r) != 0) ea_callee_bailed = 1;
    d0 = r->d[0];                                 /* 0x16ABE0 tst.l d0 */
    if (d0 != 0u) {
        s_init_179(m, r, d0);                     /* 0x0039B0 jsr (a1) -> 0x16AC14 */
        r->a[0] = d0;                             /* 0x16ABE4 movea.l d0,a0 */
        wr16(m, r->a[0] + 0x005Cu, 1u);           /* 0x16ABE6 move.w #$1,$5c(a0) */
    }
    r->a[7] += 4u;                                /* 0x16ABEC rts */
}

/* 0x16ABEE: same staging for the record at A5+0x9A, tag +0x5C = 2. */
static void s_16abee(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], d0;

    wr16(m, a5 - 0x60C6u, 0u);                    /* 0x16ABEE */
    wr16(m, a5 - 0x60C4u, 0u);                    /* 0x16ABF4 */
    wr16(m, a5 - 0x60C2u, 0x0179u);               /* 0x16ABFA */
    push_long(m, r, 0x16AC06u);                   /* 0x16AC00 jsr $393c.l */
    if (Ea_00393C(m, r) != 0) ea_callee_bailed = 1;
    d0 = r->d[0];                                 /* 0x16AC06 tst.l d0 */
    if (d0 != 0u) {
        s_init_179(m, r, d0);                     /* 0x0039B0 jsr (a1) -> 0x16AC14 */
        r->a[0] = d0;                             /* 0x16AC0A movea.l d0,a0 */
        wr16(m, r->a[0] + 0x005Cu, 2u);           /* 0x16AC0C move.w #$2,$5c(a0) */
    }
    r->a[7] += 4u;                                /* 0x16AC12 rts */
}

int Ea_132CF8(const f3mem_t *m, f3regs_t *r)
{
    ea_callee_bailed = 0;
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    if (rd16(m, a5 - 0x0842u) != 0u &&          /* 0x132CF8 tst.w -$842(a5) */
        rd32(m, a5 - 0x0842u) != 0x0001FF01u) { /* 0x132D00 cmpi.l #$1ff01 */
        push_long(m, r, 0x132D12u);             /* 0x132D0C jsr $16abc8.l */
        s_16abc8(m, r);
    }

    if (rd16(m, a5 + 0x009Au) != 0u &&          /* 0x132D12 tst.w $9a(a5) */
        rd32(m, a5 + 0x009Au) != 0x0001FF01u) { /* 0x132D1A cmpi.l #$1ff01 */
        push_long(m, r, 0x132D2Cu);             /* 0x132D26 jsr $16abee.l */
        s_16abee(m, r);
    }

    r->a[7] = sp + 4u;                          /* 0x132D2C rts */
    return ea_callee_bailed ? -1 : 0;
}
