/* ROM 0x087190: ending screen task: clears the layers, starts the picture and text tasks of the winner (A5+0x7610 table),
 * waits 0x349 frames, fades out and sets the done flag A5+0x7615. */
#include "kk_auto.h"

static uint32_t set_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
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

int Kk_087190(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x087190u: goto L_087190;
    case 0x0871E6u: goto L_0871E6;
    case 0x087204u: goto L_087204;
    case 0x087258u: goto L_087258;
    case 0x087266u: goto L_087266;
    case 0x08725Eu: goto L_08725E;
    case 0x08726Cu: goto L_08726C;
    default: return -1;
    }

L_087190:
    if (call(m, r, 0x00087194u, Kk_0026BA) < 0) return -1;          /* 0x087190 jsr $26ba.w */
    wr8(m, a5 - 0x7EA0u, 0x00u);                                    /* 0x087194 sf.b -$7ea0(a5) */
    if (call(m, r, 0x0008719Cu, sKk_00262A) < 0) return -1;         /* 0x087198 jsr $262a.w */
    if (call(m, r, 0x000871A0u, Kk_00268E) < 0) return -1;          /* 0x08719C jsr $268e.w */
    if (call(m, r, 0x000871A4u, Kk_0003D2) < 0) return -1;          /* 0x0871A0 jsr $3d2.w */
    r->d[0] = 0x00F000F0u;                                          /* 0x0871A4 move.l #$f000f0, d0 */
    r->d[1] = set_word(r->d[1], 0x006Fu);                           /* 0x0871AA move.w #$6f, d1 */
    r->a[0] = 0x00626200u;                                          /* 0x0871AE lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x0871B4 adda.w -$7ef8(a5), a0 */
L_0871B8:
    wr32(m, r->a[0], r->d[0]);                                      /* 0x0871B8 move.l d0, (a0)+ */
    r->a[0] += 4u;
    if (dbra(&r->d[1])) goto L_0871B8;                              /* 0x0871BA dbra d1, $871b8 */
    r->a[0] = 0x00620400u;                                          /* 0x0871BE lea.l $620400.l, a0 */
    r->d[0] = set_word(r->d[0], 0x0002u);                           /* 0x0871C4 move.w #$2, d0 */
    if (call(m, r, 0x000871CEu, Kk_029DA8) < 0) return -1;          /* 0x0871C8 jsr $29da8.l */
    push_long(m, r, 0x00086ACEu);                                   /* 0x0871CE move.l #$86ace, -(a7) */
    push_word(m, r, 0x0014u);                                       /* 0x0871D4 move.w #$14, -(a7) */
    if (call(m, r, 0x000871DCu, Kk_000C4C) < 0) return -1;          /* 0x0871D8 jsr $c4c.w */
    r->a[7] += 6u;                                                  /* 0x0871DC addq.l #$6, a7 */
    return yield(m, r, 0x0001u, 0x000871E6u);                       /* 0x0871DE..0x0871E2 move.w #$1, -(a7) ; jsr $a86.w */
L_0871E6:
    r->a[7] += 2u;                                                  /* 0x0871E6 addq.l #$2, a7 */
    push_word(m, r, 0x0009u);                                       /* 0x0871E8 move.w #$9, -(a7) */
    if (call(m, r, 0x000871F0u, Kk_000CD2) < 0) return -1;          /* 0x0871EC jsr $cd2.w */
    r->a[7] += 2u;                                                  /* 0x0871F0 addq.l #$2, a7 */
    push_word(m, r, 0x0005u);                                       /* 0x0871F2 move.w #$5, -(a7) */
    if (call(m, r, 0x000871FAu, Kk_000CD2) < 0) return -1;          /* 0x0871F6 jsr $cd2.w */
    r->a[7] += 2u;                                                  /* 0x0871FA addq.l #$2, a7 */
    return yield(m, r, 0x0001u, 0x00087204u);                       /* 0x0871FC..0x087200 move.w #$1, -(a7) ; jsr $a86.w */
L_087204:
    r->a[7] += 2u;                                                  /* 0x087204 addq.l #$2, a7 */
    r->d[7] = 0x00000000u;                                          /* 0x087206 moveq #$0, d7 */
    r->d[7] = set_byte(r->d[7], rd8(m, a5 + 0x7614u));              /* 0x087208 move.b $7614(a5), d7 */
    r->d[7] = set_byte(r->d[7], rd8(m, a5 + 0x7610u + (uint32_t)(int32_t)(int16_t)r->d[7])); /* 0x08720C move.b $7610(a5, d7.w), d7 */
    wr8(m, a5 + 0x760Du, (uint8_t)r->d[7]);                         /* 0x087212 move.b d7, $760d(a5) */
    if (spawn(m, r, 0x0008A758u, 0x000Au, 0x00087224u) < 0) return -1; /* 0x087216..0x087224 move.l #$8a758, -(a7) ; move.w #$a, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    push_long(m, r, 0x0008A6DAu);                                   /* 0x087226 move.l #$8a6da, -(a7) */
    push_word(m, r, 0x000Au);                                       /* 0x08722C move.w #$a, -(a7) */
    if (call(m, r, 0x00087234u, Kk_000CDC) < 0) return -1;          /* 0x087230 jsr $cdc.w */
    r->a[7] += 6u;                                                  /* 0x087234 addq.l #$6, a7 */
    r->a[0] = 0x00086B86u + (uint32_t)(int32_t)(int16_t)r->d[7] * 2u; /* 0x087236 lea.l ($86b86,pc,d7.w*2), a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0]);        /* 0x08723C adda.w (a0), a0 */
    if (spawn(m, r, r->a[0], 0x000Au, 0x00087248u) < 0) return -1;  /* 0x08723E..0x087248 move.l a0, -(a7) ; move.w #$a, -(a7) ; jsr $c56.w ; addq.l #$6, a7 */
    wr16(m, a5 + 0x40DCu, 0x0FFFu);                                 /* 0x08724A move.w #$fff, $40dc(a5) */
    return yield(m, r, 0x000Eu, 0x00087258u);                       /* 0x087250..0x087254 move.w #$e, -(a7) ; jsr $a86.w */
L_087258:
    r->a[7] += 2u;                                                  /* 0x087258 addq.l #$2, a7 */
    r->pc = 0x00087450u;
    return call(m, r, 0x0008725Eu, Kk_087450);                      /* 0x08725A jsr $87450(pc): yields inside, comes back at 0x08725E */
L_08725E:
    return yield(m, r, 0x0349u, 0x00087266u);                       /* 0x08725E..0x087262 move.w #$349, -(a7) ; jsr $a86.w */
L_087266:
    r->a[7] += 2u;                                                  /* 0x087266 addq.l #$2, a7 */
    r->pc = 0x0008746Eu;
    return call(m, r, 0x0008726Cu, Kk_08746E);                      /* 0x087268 jsr $8746e(pc): yields inside, comes back at 0x08726C */
L_08726C:
    wr8(m, a5 + 0x7615u, 0xFFu);                                    /* 0x08726C st.b $7615(a5) */
    return call(m, r, 0x00087274u, sKk_000CFE);                     /* 0x087270 jsr $cfe.w */
}
