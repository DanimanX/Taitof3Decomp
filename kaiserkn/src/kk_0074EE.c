/* ROM 0x0074EE: air command check of the fighter A2: characters 9 and 11 can start their air special (action 0x42 / 0x41 + strength, or 0x3B + strength). */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x007408: punch buttons (bits 4-6) that changed between the two last frames */
static int sub_007408(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[2] + 0x66u))); /* 0x007408 move.b $66(a2), d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)(rd8(m, r->a[2] + 0x67u))); /* 0x00740C move.b $67(a2), d1 */
    r->d[0] = set_byte(r->d[0], (uint8_t)((uint8_t)r->d[0] >> 4));   /* 0x007410 lsr.b #$4, d0 */
    r->d[1] = set_byte(r->d[1], (uint8_t)((uint8_t)r->d[1] >> 4));   /* 0x007412 lsr.b #$4, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 7u));           /* 0x007414 andi.w #$7, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 7u));           /* 0x007418 andi.w #$7, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] ^ r->d[1]));      /* 0x00741C eor.w d1, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00741E rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x007434: strength 1-3 of the button mask D7 (table 0x007440) */
static int sub_007434(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + r->d[7]));      /* 0x007434 add.w d7, d7 */
    r->d[7] = set_word(r->d[7], rd16(m, 0x007440u + (uint32_t)(int32_t)(int16_t)r->d[7])); /* 0x007436 move.w $7440(pc, d7.w), d7 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] & 0xFFu));        /* 0x00743A andi.w #$ff, d7 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00743E rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_0074EE(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_00752A;              /* 0x0074EE tst.b $139a(a5) ; 0x0074F2 bne.b $752a */
    if ((int16_t)rd16(m, r->a[2] + 0x64u) >= 0xC) goto L_00752A;     /* 0x0074F4 cmpi.w #$c, $64(a2) ; 0x0074FA bge.b $752a */
    if ((rd8(m, r->a[2]) & 0x80u) == 0u) goto L_00752A;              /* 0x0074FC btst.b #$7, $0(a2) ; 0x007502 beq.b $752a */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x56u));           /* 0x007504 move.w $56(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x007508 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x007512u + (uint32_t)(int32_t)(int16_t)r->d[0])); /* 0x00750A move.w $7512(pc, d0.w), d0 */
    r->pc = 0x007512u + (uint32_t)(int32_t)(int16_t)r->d[0];         /* 0x00750E jmp ($7512(pc, d0.w)); DATA 0x007512-0x007529: 12 offsets, one per character */
    if (r->pc == 0x00752Au) goto L_00752A;
    if (r->pc == 0x00753Eu) goto L_00753E;
    if (r->pc == 0x007564u) goto L_007564;
    return -1; /* not counted: impossible, the table holds only the handlers above */
L_00752A:
    r->pc = rd32(m, r->a[7]);                                        /* 0x00752A rts */
    r->a[7] += 4u;
    return 0;
L_00753E:
    CALL(sub_007408, 0x007408u, 0x007542u);                           /* 0x00753E jsr $7408(pc) */
    if ((uint16_t)r->d[0] == 0u) goto L_00752A;                      /* 0x007542 beq.b $752a */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                  /* 0x007544 move.w d0, d7 */
    r->a[0] = 0x007534u;                                             /* 0x007546 lea.l $7534(pc), a0 */
    r->a[1] = 0x007539u;                                             /* 0x00754A lea.l $7539(pc), a1 */
    CALL(Kk_007802, 0x007802u, 0x007552u);                           /* 0x00754E jsr $7802(pc) */
    if ((int16_t)r->d[0] < 0) goto L_00752A;                         /* 0x007552 tst.w d0 ; 0x007554 bmi.b $752a */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x20u);              /* 0x007556 bset.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0x42u);                                 /* 0x00755C move.w #$42, $58(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007562 rts */
    r->a[7] += 4u;
    return 0;
L_007564:
    CALL(sub_007408, 0x007408u, 0x007568u);                           /* 0x007564 jsr $7408(pc) */
    if ((uint16_t)r->d[0] == 0u) goto L_00759C;                      /* 0x007568 beq.b $759c */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                  /* 0x00756A move.w d0, d7 */
    if ((int8_t)rd8(m, rd32(m, r->a[2] + 0x2Cu) + 1u) < 0) goto L_00759C; /* 0x00756C tst.b ([$2c, a2], $1) ; 0x007574 bmi.b $759c */
    r->a[0] = 0x00752Cu;                                             /* 0x007576 lea.l $752c(pc), a0 */
    r->a[1] = 0x007530u;                                             /* 0x00757A lea.l $7530(pc), a1 */
    CALL(Kk_007802, 0x007802u, 0x007582u);                           /* 0x00757E jsr $7802(pc) */
    if ((int16_t)r->d[0] < 0) goto L_00759C;                         /* 0x007582 tst.w d0 ; 0x007584 bmi.b $759c */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x20u);              /* 0x007586 bset.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0x41u);                                 /* 0x00758C move.w #$41, $58(a2) */
    CALL(sub_007434, 0x007434u, 0x007596u);                           /* 0x007592 jsr $7434(pc) */
    wr16(m, r->a[2] + 0x58u, rd16(m, r->a[2] + 0x58u) + (uint16_t)r->d[7]); /* 0x007596 add.w d7, $58(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00759A rts */
    r->a[7] += 4u;
    return 0;
L_00759C:
    CALL(Kk_007420, 0x007420u, 0x0075A0u);                           /* 0x00759C jsr $7420(pc) */
    if ((uint16_t)r->d[0] == 0u) goto L_00752A;                      /* 0x0075A0 beq.b $752a */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);                  /* 0x0075A2 move.w d0, d7 */
    r->a[0] = 0x006AD3u;                                             /* 0x0075A4 lea.l $6ad3(pc), a0 */
    r->a[1] = 0x006ACFu;                                             /* 0x0075A8 lea.l $6acf(pc), a1 */
    CALL(Kk_007802, 0x007802u, 0x0075B0u);                           /* 0x0075AC jsr $7802(pc) */
    if ((int16_t)r->d[0] < 0) goto L_00752A;                         /* 0x0075B0 tst.w d0 ; 0x0075B2 bmi.w $752a */
    wr8(m, r->a[2] + 1u, rd8(m, r->a[2] + 1u) | 0x20u);              /* 0x0075B6 bset.b #$5, $1(a2) */
    wr16(m, r->a[2] + 0x58u, 0x3Bu);                                 /* 0x0075BC move.w #$3b, $58(a2) */
    CALL(sub_007434, 0x007434u, 0x0075C6u);                           /* 0x0075C2 jsr $7434(pc) */
    wr16(m, r->a[2] + 0x58u, rd16(m, r->a[2] + 0x58u) + (uint16_t)r->d[7]); /* 0x0075C6 add.w d7, $58(a2) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0075CA rts */
    r->a[7] += 4u;
    return 0;
}
