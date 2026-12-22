/* ROM 0x065806: scripted effect stepper/starter (D0 bit31 = start script, else step channel D0>>16). The pointer
 * table at 0x065920 overlaps code, so the four channel pointers are 2D810C, 000016, ED0003 and 163F3C: ROM constants or
 * unmapped, for which 0x06583A never branches. 0x065846..0x0658BA is verified by injecting there with synthetic A0/A1. */
#include "kk_auto.h"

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

int Kk_065806(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x065846u: goto L_065846;
    default: goto L_065806;
    }

L_065806:
    push_long(m, r, r->a[2]);                                       /* 0x065806 movem.l d1-d3/a0-a2, -(a7) */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[3]);
    push_long(m, r, r->d[2]);
    push_long(m, r, r->d[1]);
    if ((int32_t)r->d[0] < 0) goto L_0658BE; else goto L_06581A;    /* 0x06580A..0x065810 tst.l d0 ; bmi.w $658be ; bra.w $6581a */
L_065814:
    pop_long(m, r, &r->d[1]);                                       /* 0x065814 movem.l (a7)+, d1-d3/a0-a2 */
    pop_long(m, r, &r->d[2]);
    pop_long(m, r, &r->d[3]);
    pop_long(m, r, &r->a[0]);
    pop_long(m, r, &r->a[1]);
    pop_long(m, r, &r->a[2]);
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x065818 rts */
L_06581A:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x06581A swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x06581C andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x065820 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x065822 add.w d0, d0 */
    r->a[0] = 0x00065920u;                                          /* 0x065824 lea.l $65920(pc), a0 */
    r->a[0] = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x065828 movea.l (a0, d0.w), a0 */
    if ((int32_t)rd32(m, r->a[0]) < 0) goto L_065814;               /* 0x06582C..0x06582E tst.l (a0) ; bmi.b $65814 */
    r->a[1] = rd32(m, r->a[0] + 0x0004u);                           /* 0x065830 movea.l $4(a0), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                  /* 0x065834 move.w (a1), d0 */
    if ((uint8_t)r->d[0] == rd8(m, r->a[0] + 0x0008u)) goto L_065846; /* 0x065836..0x06583A cmp.b $8(a0), d0 ; beq.w $65846 */
    wr8(m, r->a[0] + 0x0008u, (uint8_t)(rd8(m, r->a[0] + 0x0008u) + 0x01u)); goto L_065814; /* 0x06583E addq.b #$1, $8(a0) ; 0x065842 bra.w $65814 */
L_065846:
    if (rd8(m, r->a[1] + 0x0002u) != 0xFFu) goto L_065874;          /* 0x065846..0x065850 cmpi.b #$ff, $2(a1) ; beq.w $65854 ; bra.w $65874 */
    if (rd8(m, r->a[1] + 0x0003u) == 0u) goto L_06586A;             /* 0x065854..0x06585C tst.b $3(a1) ; bne.w $65860 ; bra.w $6586a */
    if (call(m, r, 0x00065866u, sKk_0024FE) < 0) return -1; else goto L_06587E; /* 0x065860 jsr $24fe.l ; 0x065866 bra.w $6587e */
L_06586A:
    if (call(m, r, 0x00065870u, sKk_0024D6) < 0) return -1; else goto L_06587E; /* 0x06586A jsr $24d6.l ; 0x065870 bra.w $6587e */
L_065874:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + 0x0002u));        /* 0x065874 move.w $2(a1), d0 */
    if (call(m, r, 0x0006587Eu, Kk_065640) < 0) return -1;          /* 0x065878 jsr $65640.l */
L_06587E:
    wr8(m, r->a[0] + 0x0008u, 0x00u);                               /* 0x06587E move.b #$0, $8(a0) */
    wr32(m, r->a[0] + 0x0004u, rd32(m, r->a[0] + 0x0004u) + 0x00000004u); /* 0x065884 addq.l #$4, $4(a0) */
    r->a[1] = rd32(m, r->a[0] + 0x0004u);                           /* 0x065888 movea.l $4(a0), a1 */
    if ((int16_t)rd16(m, r->a[1]) >= 0) goto L_0658B8;              /* 0x06588C..0x06588E tst.w (a1) ; bpl.w $658b8 */
    if ((int8_t)rd8(m, r->a[0] + 0x0009u) < 0) goto L_0658AC;       /* 0x065892..0x06589A tst.b $9(a0) ; bpl.w $6589e ; bra.w $658ac */
    wr32(m, r->a[0], 0xFFFFFFFFu);                                  /* 0x06589E move.l #$ffffffff, (a0) */
    r->d[0] = set_word(r->d[0], 0xFFF7u); goto L_065814;            /* 0x0658A4 move.w #$fff7, d0 ; 0x0658A8 bra.w $65814 */
L_0658AC:
    wr32(m, r->a[0] + 0x0004u, rd32(m, r->a[0]));                   /* 0x0658AC move.l (a0), $4(a0) */
    r->d[0] = set_word(r->d[0], 0xFFFFu); goto L_065814;            /* 0x0658B0 move.w #$ffff, d0 ; 0x0658B4 bra.w $65814 */
L_0658B8:
    r->d[0] = 0x00000000u; goto L_065814;                           /* 0x0658B8 moveq #$0, d0 ; 0x0658BA bra.w $65814 */
L_0658BE:
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x0658BE swap d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x0003u)); /* 0x0658C0 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0658C4 add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0658C6 add.w d0, d0 */
    r->a[1] = rd32(m, 0x00065920u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0658C8 movea.l $65920(pc, d0.w), a1 */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                    /* 0x0658CC swap d0 */
    if ((int16_t)(uint16_t)r->d[0] >= 0) goto L_0658E0;             /* 0x0658CE..0x0658D4 tst.w d0 ; bmi.w $658d6 ; bra.b $658e0 */
    wr8(m, r->a[1] + 0x0009u, 0xFFu); goto L_0658EA;                /* 0x0658D6 move.b #$ff, $9(a1) ; 0x0658DC bra.w $658ea */
L_0658E0:
    wr8(m, r->a[1] + 0x0009u, 0x00u); goto L_0658EA;                /* 0x0658E0 move.b #$0, $9(a1) ; 0x0658E6 bra.w $658ea */
L_0658EA:
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x00FFu)); /* 0x0658EA andi.w #$ff, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0658EE add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[0])); /* 0x0658F0 add.w d0, d0 */
    r->a[2] = rd32(m, 0x00065906u + (uint32_t)(int32_t)(int16_t)r->d[0]); /* 0x0658F2 movea.l $65906(pc, d0.w), a2 */
    wr32(m, r->a[0], r->a[2]);                                      /* 0x0658F6 move.l a2, (a0) */
    wr32(m, r->a[0] + 0x0004u, r->a[2]);                            /* 0x0658F8 move.l a2, $4(a0) */
    wr8(m, r->a[0] + 0x0008u, 0x00u); goto L_065814;                /* 0x0658FC move.b #$0, $8(a0) ; 0x065902 bra.w $65814 */
}
