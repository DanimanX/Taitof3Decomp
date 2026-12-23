/* ROM 0x087274: ending screen task: clears the layers, starts the picture and text tasks, then fades two palettes out and back in
 * (level D7 0..0x100, step 6, buffers in a 0x80-byte frame at A6) and sets the done flag A5+0x7615. */
#include "kk_auto.h"

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
}

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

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

/* ROM 0x0024D6: clear the tile page at 0x610000 and its line table at 0x62A000. */
static int sKk_0024D6(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00610000u;                                          /* 0x0024D6 lea.l $610000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x0024DC move.l #$1000, d1 */
    push_long(m, r, 0x000024E8u);                                   /* 0x0024E2 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A000u;                                          /* 0x0024E8 lea.l $62a000.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x0024EE move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x0024F4 move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x0024F8 jmp $1fc6.l */
}

/* ROM 0x0024FE: clear the tile page at 0x611000 and its line table at 0x62A200. */
static int sKk_0024FE(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611000u;                                          /* 0x0024FE lea.l $611000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x002504 move.l #$1000, d1 */
    push_long(m, r, 0x00002510u);                                   /* 0x00250A jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A200u;                                          /* 0x002510 lea.l $62a200.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x002516 move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x00251C move.w #$3f, d0 */
    return Kk_001FC6(m, r);                                         /* 0x002520 jmp $1fc6.l */
}

/* ROM 0x002526: clear the tile page at 0x612000, its line table, and the line attributes. */
static int sKk_002526(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00612000u;                                          /* 0x002526 lea.l $612000.l, a0 */
    r->d[1] = 0x00001000u;                                          /* 0x00252C move.l #$1000, d1 */
    push_long(m, r, 0x00002538u);                                   /* 0x002532 jsr $1fc4.l */
    if (Kk_001FC4(m, r) < 0) return -1;
    r->a[0] = 0x0062A400u;                                          /* 0x002538 lea.l $62a400.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x00253E move.l #$200, d1 */
    r->d[0] = set_word(r->d[0], 0x003Fu);                           /* 0x002544 move.w #$3f, d0 */
    push_long(m, r, 0x0000254Eu);                                   /* 0x002548 jsr $1fc6.l */
    if (Kk_001FC6(m, r) < 0) return -1;
    r->a[0] = 0x00624400u;                                          /* 0x00254E lea.l $624400.l, a0 */
    r->d[1] = 0x00000200u;                                          /* 0x002554 move.l #$200, d1 */
    push_long(m, r, 0x0000255Eu);                                   /* 0x00255A jsr $25ca(pc) */
    r->d[0] = set_word(r->d[0], 0xFE00u);                           /* 0x0025CA move.w #$fe00, d0 */
    r->d[1] = set_word(r->d[1] >> 1, (uint16_t)((r->d[1] >> 1) - 1u)); /* 0x0025CE..0x0025D0 lsr.l #$1, d1 ; subq.w #$1, d1 */
    do {
        wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) & r->d[0]));   /* 0x0025D2 and.w d0, (a0)+ */
        r->a[0] += 2u;
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));      /* 0x0025D4 dbra d1, $25d2 */
    } while ((uint16_t)r->d[1] != 0xFFFFu);
    r->a[7] += 4u;                                                  /* 0x0025D8 rts */
    r->a[0] = 0x00628400u + (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x00255E..0x002564 */
    r->d[0] = set_word(r->d[0], 0x0080u);                           /* 0x002568 move.w #$80, d0 */
    r->d[1] = 0x000001C0u;                                          /* 0x00256C move.l #$1c0, d1 */
    return Kk_001FC6(m, r);                                         /* 0x002572 jmp $1fc6.l */
}

/* ROM 0x00262A: clear the four tile layers and the line RAM tables. */
static int sKk_00262A(const f3mem_t *m, f3regs_t *r)
{
    if (call(m, r, 0x0000262Eu, sKk_0024D6) < 0) return -1;         /* 0x00262A jsr $24d6(pc) */
    if (call(m, r, 0x00002632u, sKk_0024FE) < 0) return -1;         /* 0x00262E jsr $24fe(pc) */
    if (call(m, r, 0x00002636u, sKk_002526) < 0) return -1;         /* 0x002632 jsr $2526(pc) */
    if (call(m, r, 0x0000263Au, Kk_002578) < 0) return -1;          /* 0x002636 jsr $2578(pc) */
    if (call(m, r, 0x0000263Eu, Kk_0025DA) < 0) return -1;          /* 0x00263A jsr $25da(pc) */
    r->a[7] += 4u; return 0;                                        /* 0x00263E bra.b $265c ; 0x00265C rts */
}

/* ROM 0x000CFE: free the current task slot and leave to the scheduler. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                 /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                      /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                            /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_087274(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x087328u: goto L_087328;
    case 0x087274u: goto L_087274;
    case 0x0872CAu: goto L_0872CA;
    case 0x0872E8u: goto L_0872E8;
    case 0x08730Cu: goto L_08730C;
    case 0x087330u: goto L_087330;
    case 0x08738Eu: goto L_08738E;
    case 0x0873C2u: goto L_0873C2;
    case 0x08741Au: goto L_08741A;
    default: return -1;
    }

L_087274:
    if (call(m, r, 0x00087278u, Kk_0026BA) < 0) return -1;          /* 0x087274 jsr $26ba.w */
    wr8(m, a5 - 0x7EA0u, 0x00u);                                    /* 0x087278 sf.b -$7ea0(a5) */
    if (call(m, r, 0x00087280u, sKk_00262A) < 0) return -1;         /* 0x08727C jsr $262a.w */
    if (call(m, r, 0x00087284u, Kk_00268E) < 0) return -1;          /* 0x087280 jsr $268e.w */
    if (call(m, r, 0x00087288u, Kk_0003D2) < 0) return -1;          /* 0x087284 jsr $3d2.w */
    r->d[0] = 0x00F000F0u;                                          /* 0x087288 move.l #$f000f0, d0 */
    r->d[1] = set_word(r->d[1], 0x006Fu);                           /* 0x08728E move.w #$6f, d1 */
    r->a[0] = 0x00626200u;                                          /* 0x087292 lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x087298 adda.w -$7ef8(a5), a0 */
L_08729C:
    wr32(m, r->a[0], r->d[0]);                                      /* 0x08729C move.l d0, (a0)+ */
    r->a[0] += 4u;
    if (dbra(&r->d[1])) goto L_08729C;                              /* 0x08729E dbra d1, $8729c */
    r->a[0] = 0x00620400u;                                          /* 0x0872A2 lea.l $620400.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x0872A8 move.w #$2, d0 */
    if (call(m, r, 0x000872B2u, Kk_029DA8) < 0) return -1;          /* 0x0872AC jsr $29da8.l */
    push_long(m, r, 0x00086ACEu);                                   /* 0x0872B2 move.l #$86ace, -(a7) */
    push_word(m, r, 0x0014u);                                       /* 0x0872B8 move.w #$14, -(a7) */
    if (call(m, r, 0x000872C0u, Kk_000C4C) < 0) return -1;          /* 0x0872BC jsr $c4c.w */
    r->a[7] += 6u;                                                  /* 0x0872C0 addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x000872CAu);                       /* 0x0872C2..0x0872C6 move.w #$1, -(a7) ; jsr $a86.w */
L_0872CA:
    r->a[7] += 2u;                                                  /* 0x0872CA addq.l #$2, a7 */
    push_word(m, r, 0x0009u);                                       /* 0x0872CC move.w #$9, -(a7) */
    if (call(m, r, 0x000872D4u, Kk_000CD2) < 0) return -1;          /* 0x0872D0 jsr $cd2.w */
    r->a[7] += 2u;                                                  /* 0x0872D4 addq.l #$2, a7 */
    push_word(m, r, 0x0005u);                                       /* 0x0872D6 move.w #$5, -(a7) */
    if (call(m, r, 0x000872DEu, Kk_000CD2) < 0) return -1;          /* 0x0872DA jsr $cd2.w */
    r->a[7] += 2u;                                                  /* 0x0872DE addq.l #$2, a7 */
    return yield(m, r, 0x0001u, 0x000872E8u);                       /* 0x0872E0..0x0872E4 move.w #$1, -(a7) ; jsr $a86.w */
L_0872E8:
    r->a[7] += 2u;                                                  /* 0x0872E8 addq.l #$2, a7 */
    wr16(m, a5 + 0x40DCu, 0x00F0u);                                 /* 0x0872EA move.w #$f0, $40dc(a5) */
    wr8(m, a5 + 0x760Eu, (uint8_t)(rd8(m, a5 + 0x760Eu) + 0x02u));  /* 0x0872F0 addq.b #$2, $760e(a5) */
    if (spawn(m, r, 0x0008A758u, 0x000Au, 0x00087302u) < 0) return -1; /* 0x0872F4..0x087302 move.l #$8a758, -(a7) ; move.w #$a, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    return yield(m, r, 0x00D2u, 0x0008730Cu);                       /* 0x087304..0x087308 move.w #$d2, -(a7) ; jsr $a86.w */
L_08730C:
    r->a[7] += 2u;                                                  /* 0x08730C addq.l #$2, a7 */
    wr32(m, a5 - 0x7ED4u, 0x00080000u);                             /* 0x08730E move.l #$80000, -$7ed4(a5) */
    wr32(m, a5 - 0x7ED0u, 0x00080000u);                             /* 0x087316 move.l #$80000, -$7ed0(a5) */
    r->d[0] = 0x0E00000Fu;                                          /* 0x08731E move.l #$e00000f, d0 */
    if (call(m, r, 0x00087328u, Kk_0874A6) < 0) return -1;          /* 0x087324 jsr $874a6(pc) */
    if (r->pc == 0x00000A86u) return 0;                             /* queue full: yielded inside the callee */
L_087328:
    return yield(m, r, 0x0001u, 0x00087330u);                       /* 0x087328..0x08732C move.w #$1, -(a7) ; jsr $a86.w */
L_087330:
    r->a[7] += 2u;                                                  /* 0x087330 addq.l #$2, a7 */
    push_word(m, r, 0xC4E0u);                                       /* 0x087332 move.w #$c4e0, -(a7) */
    push_long(m, r, 0x00611438u);                                   /* 0x087336 pea.l $611438.l */
    push_long(m, r, 0x0010D382u);                                   /* 0x08733C pea.l $10d382.l */
    if (call(m, r, 0x00087346u, Kk_003FBE) < 0) return -1;          /* 0x087342 jsr $3fbe.w */
    r->a[7] += 10u;                                                 /* 0x087346 adda.l #$a, a7 */
    push_long(m, r, r->a[6]); r->a[6] = r->a[7];                    /* 0x08734C link.w a6, #$ff80 */
    r->a[7] -= 0x80u;
    r->d[7] = 0x00000000u;                                          /* 0x087350 moveq #$0, d7 */
L_087352:
    if (call(m, r, 0x00087356u, Kk_087432) < 0) return -1;          /* 0x087352 jsr $87432(pc) */
    r->d[0] = set_word(r->d[0], 0x3804u);                           /* 0x087356 move.w #$3804, d0 */
    r->a[0] = 0x00086A90u;                                          /* 0x08735A lea.l $86a90(pc), a0 */
    r->d[1] = 0x00000004u;                                          /* 0x08735E moveq #$4, d1 */
    r->a[1] = r->a[6] - 0x0028u;                                    /* 0x087360 lea.l -$28(a6), a1 */
    if (call(m, r, 0x0008736Au, Kk_02A060) < 0) return -1;          /* 0x087364 jsr $2a060.l */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 1)); /* 0x08736A lsr.w #$1, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                 /* 0x08736C move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 3)); /* 0x08736E lsr.w #$3, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x087370 add.w d0, d2 */
    r->d[0] = set_word(r->d[0], 0x3818u);                           /* 0x087372 move.w #$3818, d0 */
    r->a[0] = 0x00086A9Au;                                          /* 0x087376 lea.l $86a9a(pc), a0 */
    r->d[1] = 0x00000004u;                                          /* 0x08737A moveq #$4, d1 */
    r->a[1] = r->a[6] - 0x0014u;                                    /* 0x08737C lea.l -$14(a6), a1 */
    if (call(m, r, 0x00087386u, Kk_02A060) < 0) return -1;          /* 0x087380 jsr $2a060.l */
    return yield(m, r, 0x0001u, 0x0008738Eu);                       /* 0x087386..0x08738A move.w #$1, -(a7) ; jsr $a86.w */
L_08738E:
    r->a[7] += 2u;                                                  /* 0x08738E addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], 0x0100u);                           /* 0x087390 move.w #$100, d0 */
    if ((uint16_t)r->d[7] == (uint16_t)r->d[0]) goto L_0873A2;      /* 0x087394..0x087396 cmp.w d0, d7 ; beq.b $873a2 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0006u)); /* 0x087398 addq.w #$6, d7 */
    if ((uint16_t)r->d[7] <= (uint16_t)r->d[0]) goto L_087352;      /* 0x08739A..0x08739C cmp.w d0, d7 ; bls.b $87352 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]); goto L_087352;  /* 0x08739E move.w d0, d7 ; 0x0873A0 bra.b $87352 */
L_0873A2:
    push_word(m, r, 0x0000u);                                       /* 0x0873A2 move.w #$0, -(a7) */
    push_word(m, r, 0x0068u);                                       /* 0x0873A6 move.w #$68, -(a7) */
    push_word(m, r, 0x003Au);                                       /* 0x0873AA move.w #$3a, -(a7) */
    push_word(m, r, 0x0211u);                                       /* 0x0873AE move.w #$211, -(a7) */
    if (call(m, r, 0x000873B8u, Kk_097068) < 0) return -1;          /* 0x0873B2 jsr $97068.l */
    r->a[7] += 8u;                                                  /* 0x0873B8 addq.l #$8, a7 */
    return yield(m, r, 0x0078u, 0x000873C2u);                       /* 0x0873BA..0x0873BE move.w #$78, -(a7) ; jsr $a86.w */
L_0873C2:
    r->a[7] += 2u;                                                  /* 0x0873C2 addq.l #$2, a7 */
    r->d[7] = set_word(r->d[7], 0x0100u);                           /* 0x0873C4 move.w #$100, d7 */
L_0873C8:
    if (call(m, r, 0x000873CCu, Kk_087432) < 0) return -1;          /* 0x0873C8 jsr $87432(pc) */
    r->d[0] = set_word(r->d[0], 0x0480u);                           /* 0x0873CC move.w #$480, d0 */
    r->a[0] = 0x000A2080u;                                          /* 0x0873D0 lea.l $a2080.l, a0 */
    r->d[1] = 0x0000000Fu;                                          /* 0x0873D6 moveq #$f, d1 */
    r->a[1] = r->a[6] - 0x0080u;                                    /* 0x0873D8 lea.l -$80(a6), a1 */
    if (call(m, r, 0x000873E2u, Kk_02A060) < 0) return -1;          /* 0x0873DC jsr $2a060.l */
    r->d[0] = set_word(r->d[0], 0x3804u);                           /* 0x0873E2 move.w #$3804, d0 */
    r->a[0] = 0x00086A90u;                                          /* 0x0873E6 lea.l $86a90(pc), a0 */
    r->d[1] = 0x00000004u;                                          /* 0x0873EA moveq #$4, d1 */
    r->a[1] = r->a[6] - 0x0028u;                                    /* 0x0873EC lea.l -$28(a6), a1 */
    if (call(m, r, 0x000873F6u, Kk_02A060) < 0) return -1;          /* 0x0873F0 jsr $2a060.l */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 1)); /* 0x0873F6 lsr.w #$1, d2 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[2]);                 /* 0x0873F8 move.w d2, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] >> 3)); /* 0x0873FA lsr.w #$3, d0 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x0873FC add.w d0, d2 */
    r->d[0] = set_word(r->d[0], 0x3818u);                           /* 0x0873FE move.w #$3818, d0 */
    r->a[0] = 0x00086A9Au;                                          /* 0x087402 lea.l $86a9a(pc), a0 */
    r->d[1] = 0x00000004u;                                          /* 0x087406 moveq #$4, d1 */
    r->a[1] = r->a[6] - 0x0014u;                                    /* 0x087408 lea.l -$14(a6), a1 */
    if (call(m, r, 0x00087412u, Kk_02A060) < 0) return -1;          /* 0x08740C jsr $2a060.l */
    return yield(m, r, 0x0001u, 0x0008741Au);                       /* 0x087412..0x087416 move.w #$1, -(a7) ; jsr $a86.w */
L_08741A:
    r->a[7] += 2u;                                                  /* 0x08741A addq.l #$2, a7 */
    if ((uint16_t)r->d[7] == 0u) goto L_087428;                     /* 0x08741C..0x08741E tst.w d7 ; beq.b $87428 */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0006u)); /* 0x087420 subq.w #$6, d7 */
    if ((int16_t)(uint16_t)r->d[7] >= 0) goto L_0873C8;             /* 0x087422 bpl.b $873c8 */
    r->d[7] = 0x00000000u; goto L_0873C8;                           /* 0x087424 moveq #$0, d7 ; 0x087426 bra.b $873c8 */
L_087428:
    r->a[7] = r->a[6]; pop_long(m, r, &r->a[6]);                    /* 0x087428 unlk a6 */
    wr8(m, a5 + 0x7615u, 0xFFu);                                    /* 0x08742A st.b $7615(a5) */
    return call(m, r, 0x00087432u, sKk_000CFE);                     /* 0x08742E jsr $cfe.w */
}
