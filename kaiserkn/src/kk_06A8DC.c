/* ROM 0x06A8DC: task: build the palette list of the scene (0x06A8EC) and fade it (0x06A7D0).
 * ROM 0x06A8EC: list at A5+0x6A52 from the 8 nibbles of scene A5+0x6A50, step A5+0x6A51 (0x06A840), looked up in 0x06A826; 15 = none.
 * ROM 0x06A946: clear the list. */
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

/* jsr to a routine that can yield inside: r->pc is 0xA86 afterwards when it did */
static int enter(const f3mem_t *m, f3regs_t *r, uint32_t ret, uint32_t entry, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    r->pc = entry;
    return fn(m, r);
}

/* ROM 0x000CFE: free the current task slot and leave to the scheduler. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                 /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                      /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                            /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_06A8DC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06A8DCu: goto L_06A8DC;
    case 0x06A8E8u: goto L_06A8E8;
    case 0x06A8ECu: goto L_06A8EC;
    case 0x06A946u: goto L_06A946;
    default: return -1;
    }

L_06A8DC:
    push_long(m, r, 0x0006A8E0u); goto L_06A946;                    /* 0x06A8DC jsr $6a946(pc) */
L_06A8E0:
    push_long(m, r, 0x0006A8E4u); goto L_06A8EC;                    /* 0x06A8E0 jsr $6a8ec(pc) */
L_06A8E4:
    if (enter(m, r, 0x0006A8E8u, 0x0006A7D0u, Kk_06A7D0) < 0) return -1; /* 0x06A8E4 jsr $6a7d0(pc) */
    if (r->pc == 0x00000A86u) return 0;
L_06A8E8:
    return call(m, r, 0x0006A8ECu, sKk_000CFE);                     /* 0x06A8E8 jsr $cfe.w */
L_06A8EC:
    r->d[0] = 0x00000000u;                                          /* 0x06A8EC moveq #$0, d0 */
    r->d[1] = 0x00000000u;                                          /* 0x06A8EE moveq #$0, d1 */
    r->d[0] = set_byte(r->d[0], rd8(m, a5 + 0x6A50u));              /* 0x06A8F0 move.b $6a50(a5), d0 */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[0] * (int32_t)(int16_t)0x000Cu); /* 0x06A8F4 muls.w #$c, d0 */
    r->d[1] = set_byte(r->d[1], rd8(m, a5 + 0x6A51u));              /* 0x06A8F8 move.b $6a51(a5), d1 */
    r->d[1] = (uint32_t)((int32_t)(int16_t)r->d[1] * (int32_t)(int16_t)0x0004u); /* 0x06A8FC muls.w #$4, d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[1])); /* 0x06A900 add.w d1, d0 */
    r->a[0] = 0x0006A840u + (uint32_t)(int32_t)(int16_t)r->d[0];    /* 0x06A902 lea.l $ff3c(a16, d0.w), a0 */
    r->a[1] = a5 + 0x6A52u;                                         /* 0x06A908 lea.l $6a52(a5), a1 */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x06A90C move.w #$3, d0 */
L_06A910:
    r->d[1] = 0x00000000u;                                          /* 0x06A910 moveq #$0, d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, r->a[0]));                   /* 0x06A912 move.b (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x00F0u)); /* 0x06A914 andi.w #$f0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(((uint16_t)r->d[1] >> 4) | ((uint16_t)r->d[1] << 12))); /* 0x06A918 ror.w #$4, d1 */
    if ((uint8_t)r->d[1] == 0x0Fu) goto L_06A928;                   /* 0x06A91A..0x06A91E cmpi.b #$f, d1 ; beq.b $6a928 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x06A920 add.w d1, d1 */
    wr16(m, r->a[1], rd16(m, 0x0006A826u + (uint32_t)(int32_t)(int16_t)r->d[1])); /* 0x06A922 move.w $ff02(a16, d1.w), (a1)+ */
    r->a[1] += 2u;
L_06A928:
    r->d[1] = 0x00000000u;                                          /* 0x06A928 moveq #$0, d1 */
    r->d[1] = set_byte(r->d[1], rd8(m, r->a[0]));                   /* 0x06A92A move.b (a0), d1 */
    r->d[1] = set_byte(r->d[1], (uint8_t)((uint8_t)r->d[1] & 0x0Fu)); /* 0x06A92C andi.b #$f, d1 */
    if ((uint8_t)r->d[1] == 0x0Fu) goto L_06A93E;                   /* 0x06A930..0x06A934 cmpi.b #$f, d1 ; beq.b $6a93e */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x06A936 add.w d1, d1 */
    wr16(m, r->a[1], rd16(m, 0x0006A826u + (uint32_t)(int32_t)(int16_t)r->d[1])); /* 0x06A938 move.w $feec(a16, d1.w), (a1)+ */
    r->a[1] += 2u;
L_06A93E:
    r->a[0] += 1u;                                                  /* 0x06A93E addq.w #$1, a0 */
    if (dbra(&r->d[0])) goto L_06A910;                              /* 0x06A940 dbra d0, $6a910 */
    goto RTS;                                                       /* 0x06A944 rts */
L_06A946:
    r->a[1] = a5 + 0x6A52u;                                         /* 0x06A946 lea.l $6a52(a5), a1 */
    r->d[0] = set_word(r->d[0], 0x0003u);                           /* 0x06A94A move.w #$3, d0 */
L_06A94E:
    wr32(m, r->a[1], 0u); r->a[1] += 4u;                            /* 0x06A94E clr.l (a1)+ */
    if (dbra(&r->d[0])) goto L_06A94E;                              /* 0x06A950 dbra d0, $6a94e */
    goto RTS;                                                       /* 0x06A954 rts */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this file */
    case 0x06A8E0u: goto L_06A8E0;
    case 0x06A8E4u: goto L_06A8E4;
    default: return 0;
    }
}
